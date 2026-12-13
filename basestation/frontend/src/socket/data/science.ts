export type ReceiveScienceStatus = {
  DrillRPM: number | null;
  Temperature: number | null;
  Heater: 0 | 1;
  TOF: number;
};

type Action = "ExtractionRPM" | "ExtractionHeight" | "ExtractionHeater" | "DetectionHeight" | "DetectionLateral";

export type SendScienceStatus = {
  Action: Action;
  Value: number;
}
