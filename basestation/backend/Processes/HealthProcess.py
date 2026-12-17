# An example process
from AbstractProcess import AbstractProcess
from DEFCOM import ChannelLossyCast
import time
import WSPageStub
import json
import threading
import math
import Config

"""
Equinox 2 Monothread application V1.0

Authors:
- Kaelan Grainger (MegaKG)

"""



class HealthProcess(AbstractProcess):
    def __init__(self) -> None:
        print("Starting Health Watcher")


        # Start the websocket stub for this process
        self.globalProcessDict['webserver'].newHandler("/ws/HealthStatus", self._wshandler)

        self.HostStats = {}

        # Websocket Handler Signalling to ensure that all clients get alerted when message arrives
        self.waitCondition = threading.Condition()
        self.latestID = 0



    # Will spawn asynchronously
    def _wshandler(self, Connection: WSPageStub.WSConnection):
        lastSeenID = 0
        while True:
            # Wait for the condition
            print("Handler Run")
            with self.waitCondition:
                self.waitCondition.wait_for(lambda: self.latestID > lastSeenID) # Threads wait here until the main thread tells us to
                lastSeenID = self.latestID
            print("Progress")

            OutgoingJSON = {}
            for host in self.HostStats:
                OutgoingJSON[host] = {
                    'Ping':self.HostStats[host][0],
                    'CPU':self.HostStats[host][1],
                    'Memory':self.HostStats[host][2],
                    'Temperature':self.HostStats[host][3],
                    'LastSeen':time.monotonic() - self.HostStats[host][4]
                }

            # Send a message
            try:
                Connection.send(json.dumps(
                    OutgoingJSON
                ))
            except Exception as E:
                print("Health WS Handler Error",E)
                break
        Connection.close()

    def _healthListener(self):
        channel = ChannelLossyCast.LossyCastSubscriber("COMFILES/HealthReply.defcom")
        while True:
            message = channel.subscribe(0)


            host = message.getString("Hostname")
            timestamp = message.getFloat("Timestamp")
            cpu = message.getFloat("CPUUsage")
            mem = message.getFloat("MemoryUsage")
            temp = message.getFloat("Temperature")

            self.HostStats[host] = [time.monotonic() - timestamp, cpu, mem, temp, time.monotonic()]




    def run(self) -> None:
        t = threading.Thread(target=self._healthListener)
        t.start()

        pingChannel = ChannelLossyCast.LossyCastPublisher("COMFILES/HealthPing.defcom")

        while True:
            time.sleep(1)

            # Trigger the ws push
            with self.waitCondition:
                self.latestID += 1
                self.waitCondition.notify_all()

            outgoing = pingChannel.getNewMessageObject()
            #print("Ping!")
            outgoing.setFloat("Timestamp", time.monotonic())
            pingChannel.publish(outgoing)
            
            





        
