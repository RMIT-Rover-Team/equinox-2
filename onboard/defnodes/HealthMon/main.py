#!/usr/bin/env python3

# Import your channel type(s)
#from DEFCOM import ChannelTransactional
#from DEFCOM import ChannelMulticast
from DEFCOM import ChannelLossyCast
import os
import time

class statusProcess:
    def __init__(self):
        # Get the input channel
        self.channel = ChannelLossyCast.LossyCastSubscriber("COMFILES/HealthPing.defcom")
        
        # The outbound channel
        self.outbound = ChannelLossyCast.LossyCastPublisher("COMFILES/HealthReply.defcom")

    def _getMemUsage(self):
        with open("/proc/meminfo") as f:
            meminfo = {}
            for line in f:
                key, value = line.split(":", 1)
                meminfo[key] = int(value.strip().split()[0])  # kB

        total = meminfo["MemTotal"]
        available = meminfo["MemAvailable"]
        used = total - available

        return (used / total) * 100

    def _getCPUUsage(self,interval=1.0):
        def read_cpu_times():
            with open("/proc/stat") as f:
                fields = f.readline().split()[1:]
                values = list(map(int, fields))
                idle = values[3] + values[4]  # idle + iowait
                total = sum(values)
                return idle, total

        idle1, total1 = read_cpu_times()
        time.sleep(interval)
        idle2, total2 = read_cpu_times()

        idle_delta = idle2 - idle1
        total_delta = total2 - total1

        return 100.0 * (1.0 - idle_delta / total_delta)

    def _getTemp(self):
        try:
            with open("/sys/class/thermal/thermal_zone0/temp") as f:
                temp = int(f.read()) / 1000.0
            return temp
        except:
            return 0

    def run(self):
        while True:
           

            # Prepare an outbound packet
            outgoing = self.outbound.getNewMessageObject()

           

            # Set the hostname
            outgoing.setString('Hostname', os.uname()[1][:16])

            # Set the CPU usage
            outgoing.setFloat('CPUUsage', self._getCPUUsage())

            # Set the memory usage
            outgoing.setFloat('MemoryUsage', self._getMemUsage())

            # Set the temperature
            outgoing.setFloat('Temperature', self._getTemp())

             # Get Ping Inbound
            message = self.channel.subscribe()
            timestamp = message.getFloat('Timestamp')

             # Set the timestamp
            outgoing.setFloat('Timestamp', timestamp)

            # Send
            self.outbound.publish(outgoing)




if __name__ == "__main__":
    app = statusProcess()
    app.run()