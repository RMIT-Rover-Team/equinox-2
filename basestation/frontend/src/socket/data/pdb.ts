export type PDBSend = {
  Target: "Switch" | "Buck";
  Channel: Number;
  SetValue: 0 | 1;
};

export type PDBReceive = {
  Switch: ChannelGroup;
  Buck: ChannelGroup;
};

export type ChannelGroup = {
  Current: number[];
  Voltage: number[];
  Power: number[];
  Temp: number[];
  State: number[];
}
