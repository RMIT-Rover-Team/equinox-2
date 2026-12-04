export type ArmMode = 'IK' | 'Manual';

export type ReceiveArm = {
  Mode: ArmMode   // string
}

export type SendArm = {
  ToggleMode: ArmMode   // string
}
