export type Command = {
  groupId: string;
  deviceId: string;
  commandId: string;
  payload: string;
};

export type Device = {
  id: string;        // anchor: #excavator-boom-tilt
  name: string;      // heading text
  summary: string;
  commands: Command[];
};

export type Board = {
  id: string;
  title: string;
  devices: Device[];
};
