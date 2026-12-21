// host = message.getString("Hostname")
// timestamp = message.getFloat("Timestamp")
// cpu = message.getFloat("CPUUsage")
// mem = message.getFloat("MemoryUsage")
// temp = message.getFloat("Temperature")
export type HealthReceive = {
  host: String;
  timestamp: number;
  cpu: number;
  mem: number;
  temp: number;
}
