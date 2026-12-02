# An example process
from AbstractProcess import AbstractProcess
from DEFCOM import ChannelLossyCast
import time
import WSPageStub
import json
import threading
from Processes.common import togglerButton
import math

"""
Equinox 2 Monothread application V1.0

Authors:
- Kaelan Grainger (MegaKG)

"""

WHEEL_RADIUS_M = 0.300/2
WHEEL_TRACK_WIDTH_M = 0.730


class IMUProcess(AbstractProcess):
    def __init__(self) -> None:
        print("Starting IMU Aggregator")


        # Start the websocket stub for this process
        self.globalProcessDict['webserver'].newHandler("/ws/IMUStatus", self._wshandler)

        # The exposed variables
        self.pitch = 0
        self.roll = 0
        self.yaw = 0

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

            # Send a message
            try:
                Connection.send(json.dumps(
                    {
                        "pitch":math.degrees(self.pitch),
                        "roll":math.degrees(self.roll),
                        "yaw":math.degrees(self.yaw),
                        "speed":0
                    }
                ))
            except Exception as E:
                print("Drive WS Handler Error",E)
                break
        Connection.close()


    def run(self) -> None:
        while True:
            # Get the Left and Right pos from the Drive Process
            leftDeg = self.globalProcessDict['Drive'].leftPosition
            rightDeg = self.globalProcessDict['Drive'].rightPosition

            leftDist = (leftDeg / 360) * 2 * math.pi * WHEEL_RADIUS_M
            rightDist = (rightDeg / 360) * 2 * math.pi * WHEEL_RADIUS_M

            self.yaw = (rightDist - leftDist) / WHEEL_TRACK_WIDTH_M

            # Update the condition and let connected devices know
            with self.waitCondition:
                self.latestID += 1
                self.waitCondition.notify_all()

            time.sleep(0.1)
            
            





        
