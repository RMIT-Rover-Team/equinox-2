export type HostHealth = {
  Ping: number;
  CPU: number;
  Memory: number;
  Temperature: number;
  LastSeen: number;
};

export type HealthReceive = Record<string, HostHealth>;
