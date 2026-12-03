#include <Stepper.h>

namespace {

// True only if the switch reads pressed (HIGH) on 3 reads in a row, to reject
// noise and bounce. Returns immediately when the switch isn't pressed.
bool limit_pressed(uint8_t pin) {
  for (uint8_t i = 0; i < 3; i++) {
    if (digitalRead(pin) == LOW) return false;
    delayMicroseconds(200);
  }
  return true;
}

}  // namespace

Stepper::Stepper(const AxisPins &pins, const StepperConfig &config)
    : pins_(pins), config_(config) {}

void Stepper::begin() {
  pinMode(pins_.stepper.step, OUTPUT);
  pinMode(pins_.stepper.dir, OUTPUT);

  // MS1/MS2 are driven by the ATmega on this board. Both LOW = 1/8 microstepping.
  pinMode(pins_.stepper.ms1, OUTPUT);
  pinMode(pins_.stepper.ms2, OUTPUT);
  digitalWrite(pins_.stepper.ms1, LOW);
  digitalWrite(pins_.stepper.ms2, LOW);

  // Plain inputs: INPUT also leaves the internal pull-up off (the board has
  // external 10k pull-ups).
  pinMode(pins_.limits.a, INPUT);
  pinMode(pins_.limits.b, INPUT);
}

void Stepper::set_steps(int16_t target) { target_ = target; }

void Stepper::stop() { target_ = position_; }

bool Stepper::at_limit_a() const { return limit_pressed(pins_.limits.a); }
bool Stepper::at_limit_b() const { return limit_pressed(pins_.limits.b); }

void Stepper::tick() {
  const uint32_t now = micros();
  if (now - last_edge_us_ < config_.step_half_period_us) return;

  if (step_high_) {                      // finish the pulse: falling edge
    digitalWrite(pins_.stepper.step, LOW);
    step_high_ = false;
    position_ += direction_;             // count the step once it's complete
    last_edge_us_ = now;
    return;
  }

  if (position_ == target_) return;      // nothing to do

  const int8_t wanted = (target_ > position_) ? 1 : -1;
  if (wanted != direction_) {            // change DIR only while STEP is LOW
    direction_ = wanted;
    digitalWrite(pins_.stepper.dir,
                 wanted > 0 ? config_.dir_toward_b : config_.dir_toward_a);
    last_edge_us_ = now;                 // gives DIR a full half period to settle
    return;
  }

  // Never step into a pressed switch. Only the switch in the direction of
  // travel matters, so the axis can still move away from the one it's on.
  if (wanted > 0 ? at_limit_b() : at_limit_a()) {
    stop();
    return;
  }

  digitalWrite(pins_.stepper.step, HIGH);  // rising edge: the driver takes a microstep
  step_high_ = true;
  last_edge_us_ = now;
}
