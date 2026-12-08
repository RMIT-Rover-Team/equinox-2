export type ReceiveDriveStatus = {
	LeftSpeed: number; // float
	RightSpeed: number; // float
	LeftPosition: number; // float
	RightPosition: number; // float
	DriveMode: number; // 0 = unlocked, 2 = locked
	Enabled: number; // 0/1
	Slip: number; // 0/1
};
