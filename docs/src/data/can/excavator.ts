import type { Board } from "../../types/can";

export const excavator = {
  id: "excavator",
  title: "Excavator",
  devices: [
    {
      id: "boom-tilt",
      name: "Boom tilt",
      summary: "Tilts the excavator by stepping the boom tilt actuator.",
      commands: [{ groupId: "0x2", deviceId: "0x0", commandId: "TxInt16", payload: "Steps (Int16)" }],
    },
    {
      id: "rock-bucket-tilt",
      name: "Rock bucket tilt",
      summary: "Tilts the rock bucket by stepping the rock bucket actuator.",
      commands: [{ groupId: "0x2", deviceId: "0x1", commandId: "TxInt16", payload: "Steps (Int16)" }],
    },
    {
      id: "sand-bucket-tilt",
      name: "Sand bucket tilt",
      summary: "Tilts the sand bucket by stepping the sand bucket actuator.",
      commands: [{ groupId: "0x2", deviceId: "0x2", commandId: "TxInt16", payload: "Steps (Int16)" }],
    },
    {
      id: "electromagnet",
      name: "Electromagnet",
      summary: "Turns the electromagnet on or off.",
      commands: [{ groupId: "0x2", deviceId: "0x3", commandId: "TxInt8", payload: "On/off (Int8)" }],
    },
  ],
} satisfies Board;
