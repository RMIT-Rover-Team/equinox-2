#include <Stepper.h>

#if STEPPER_DEBUG
#define DBG(...) do { log_prefix(); __VA_ARGS__; } while (0)
void Stepper::log_prefix() const {
  Serial.print(F("[S"));
  Serial.print(pins_.stepper.step);
  Serial.print(F("] "));
}
#else
#define DBG(...) do {} while (0)
#endif


// True only if the switch reads pressed (HIGH) on 3 reads in a row, to reject
// noise and bounce. Returns immediately when the switch isn't pressed.
bool Stepper::limit_pressed() const {
  for (uint8_t i = 0; i < 3; i++) {
    if (!pins_.limit_line_high()) return false;
    delayMicroseconds(200);
  }
  return true;
}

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

  // The limit line is read through pins_.limit_line_high(); whatever it reads
  // (a pin, a mux channel) is set up by the board before begin() is called.

  DBG(Serial.print(F("begin: step=")); Serial.print(pins_.stepper.step);
      Serial.print(F(" dir=")); Serial.print(pins_.stepper.dir);
      Serial.print(F(" limit pressed=")); Serial.println(at_limit()));
}

void Stepper::move_steps(int16_t steps) {
  // Relative to the current target, so a command that arrives mid-move adds
  // to that move. After a stop (estop or limit switch) the target equals the
  // position, so the next move starts from where the axis actually is.

  if (steps == 0){
    target_ = position_;
  }
  else {
    target_ += static_cast<int32_t>(steps) * config_.microsteps_per_unit;
    DBG(Serial.print(F("move_steps: ")); Serial.print(steps);
        Serial.print(F(" -> target ")); Serial.print(target_);
        Serial.print(F(" (position ")); Serial.print(position_);
        Serial.println(F(")")));
  }
}

void Stepper::stop() {
  DBG(Serial.print(F("stop at position ")); Serial.println(position_));
  target_ = position_;
}

bool Stepper::at_limit() const { return limit_pressed(); }

void Stepper::tick() {
  const uint32_t now = micros();
  if (now - last_edge_us_ < config_.step_half_period_us) return;

  if (step_high_) {                      // finish the pulse: falling edge
    digitalWrite(pins_.stepper.step, LOW);
    step_high_ = false;
    position_ += direction_;             // count the step once it's complete
    last_edge_us_ = now;
#if STEPPER_DEBUG
    if (position_ % 100 == 0) {
      DBG(Serial.print(F("position ")); Serial.print(position_);
          Serial.print(F(" / target ")); Serial.println(target_));
    }
#endif
    return;
  }

  if (position_ == target_) {            // nothing to do
#if STEPPER_DEBUG
    if (was_moving_) {
      was_moving_ = false;
      DBG(Serial.print(F("reached target ")); Serial.println(position_));
    }
#endif
    return;
  }

  const int8_t wanted = (target_ > position_) ? 1 : -1;
  if (wanted != direction_) {            // change DIR only while STEP is LOW
    direction_ = wanted;
    digitalWrite(pins_.stepper.dir,
                 wanted > 0 ? config_.dir_toward_b : config_.dir_toward_a);
    DBG(Serial.print(F("DIR -> ")); Serial.print(wanted > 0 ? F("towards B") : F("towards A"));
        Serial.print(F(" (pin ")); Serial.print(pins_.stepper.dir);
        Serial.print(F(" = ")); Serial.print(wanted > 0 ? config_.dir_toward_b : config_.dir_toward_a);
        Serial.println(F(")")));
    last_edge_us_ = now;                 // gives DIR a full half period to settle
    return;
  }

  // Never step into a pressed switch. Only the switch in the direction of
  // travel matters, so the axis can still move away from the one it's on.
  if (at_limit()) {
    if (blocked_direction_ == 0) {
      blocked_direction_ = wanted;
      DBG(Serial.print(F("limit pressed while moving ")); Serial.println(wanted > 0 ? F("towards B") : F("towards A")));
    }
    if(wanted == blocked_direction_) {
      DBG(Serial.println(F("blocked by limit switch")));
      stop();
      return;
    }
  } else {
    if (blocked_direction_ != 0) DBG(Serial.println(F("limit released")));
    blocked_direction_ = 0;
  }

#if STEPPER_DEBUG
  if (!was_moving_) {
    was_moving_ = true;
    DBG(Serial.print(F("start stepping from ")); Serial.print(position_);
        Serial.print(F(" to ")); Serial.println(target_));
  }
#endif

  digitalWrite(pins_.stepper.step, HIGH);  // rising edge: the driver takes a microstep
  step_high_ = true;
  last_edge_us_ = now;
}
