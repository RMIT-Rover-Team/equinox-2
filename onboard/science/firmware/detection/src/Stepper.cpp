
#include <Stepper.h>

bool Stepper::limit_pressed(uint8_t pin) {
  for (uint8_t i = 0; i < 3; i++) {
    if (digitalRead(pin) == LOW) return false;
    delayMicroseconds(200);
  }
  return true;
}

Stepper::Stepper(const AxisPins &pins, const StepperConfig &config)
    : pins_(pins), config_(config) {}

void Stepper::begin() {
  pinMode(pins_.stepper.step, OUTPUT);
  pinMode(pins_.stepper.dir, OUTPUT);

  pinMode(pins_.stepper.ms1, OUTPUT);
  pinMode(pins_.stepper.ms2, OUTPUT);
  digitalWrite(pins_.stepper.ms1, LOW);
  digitalWrite(pins_.stepper.ms2, LOW);

  pinMode(pins_.limit, INPUT);
}

void Stepper::move_steps(int16_t steps) {
  // Relative to the current target, so a command that arrives mid-move adds
  // to that move. After a stop (estop or limit switch) the target equals the
  // position, so the next move starts from where the axis actually is.

  // If target is zero, that is an immediate halt command
  if (steps == 0){
    target_ = position_;
  }
  else {
    target_ += steps;
  }
  
}

void Stepper::stop() {
  target_ = position_;
}

bool Stepper::at_limit() const { return limit_pressed(pins_.limit); }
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

  if (position_ == target_) {            // nothing to do
    return;
  }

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
  if (at_limit()) {
    if (blocked_direction_ == 0) {
      blocked_direction_ = wanted;
    }
    if(wanted == blocked_direction_) {
      stop();
      return;
    }
  } else {
    if (blocked_direction_ != 0) Serial.println(F("limit released"));
    blocked_direction_ = 0;
  }

  digitalWrite(pins_.stepper.step, HIGH);  // rising edge: the driver takes a microstep
  step_high_ = true;
  last_edge_us_ = now;
}
