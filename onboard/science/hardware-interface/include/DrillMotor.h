#pragma once
#include <stdint.h>

#include <odrive_control.hpp>

class DrillMotor {
private:
  bool status_;
  int odriveID;

  ODriveController* mycontrol = nullptr;

public:
  DrillMotor(const char* interface, int odriveID=1);
  ~DrillMotor();

  void set_rpm(int16_t rpm);
  int16_t get_rpm() const;
};
