#include <DrillMotor.h>
#include <odrive_constant.hpp>

DrillMotor::DrillMotor(const char* interface, int odriveID){
  this->odriveID = odriveID;
  this->mycontrol = new ODriveController(interface);

  // Clear any errors on the ODrive
  this->mycontrol->clearErrors(this->odriveID);

  // Set to velocity control
  this->mycontrol->setControlMode(this->odriveID, ODriveControlMode::VELOCITY_CONTROL, ODriveInputMode::VEL_RAMP);

  // Enable the closed loop control
  this->mycontrol->setAxisState(this->odriveID, ODriveAxisState::CLOSED_LOOP_CONTROL);
}

DrillMotor::~DrillMotor() {
  // Make odrive idle
  this->mycontrol->setAxisState(this->odriveID, ODriveAxisState::IDLE);

  delete mycontrol;
}

void DrillMotor::set_rpm(int16_t rpm) {
  this->mycontrol->setVelocity(this->odriveID, (float)rpm, 10.0); // Magic numbers!!!
  
}

int16_t DrillMotor::get_rpm() const {
  this->mycontrol->requestEncoder(this->odriveID); // Damn you George with your async bullshit                               
  ODriveState state = this->mycontrol->getState(this->odriveID); // get the cached data                                      
  return (int)state.Vel_Estimate;
}
