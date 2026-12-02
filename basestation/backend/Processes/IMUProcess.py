# An example process
from AbstractProcess import AbstractProcess
from DEFCOM import ChannelLossyCast
import time
import WSPageStub
import json
import threading
from Processes.common import togglerButton
import math
import Config

"""
Equinox 2 Monothread application V1.0

Authors:
- Kaelan Grainger (MegaKG)

"""

class FIRFilter:
    def __init__(self, length=3):
        self.values = [0] * length

    def update(self, value):
        self.values.pop(0)
        self.values.append(value)

    def getAverage(self):
        return sum(self.values) / len(self.values)


class IMUProcess(AbstractProcess):
    def __init__(self) -> None:
        print("Starting IMU Aggregator")


        # Start the websocket stub for this process
        self.globalProcessDict['webserver'].newHandler("/ws/IMUStatus", self._wshandler)

        # The exposed variables
        self.pitch = FIRFilter(10)
        self.roll = FIRFilter(10)
        self.yaw = FIRFilter(10)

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
                        "pitch":math.degrees(self.pitch.getAverage()),
                        "roll":math.degrees(self.roll.getAverage()),
                        "yaw":math.degrees(self.yaw.getAverage()),
                        "speed":0
                    }
                ))
            except Exception as E:
                print("Drive WS Handler Error",E)
                break
        Connection.close()

    def _imuListener(self):
        channel = ChannelLossyCast.LossyCastSubscriber("COMFILES/IMU.defcom")
        while True:
            message = channel.subscribe()

            # Extract the gravity vector from accelerometer
            x = message.getFloat("AccelX")
            y = message.getFloat("AccelY")
            z = message.getFloat("AccelZ")

            # Normalise
            norm = math.sqrt(x**2 + y**2 + z**2)
            x /= norm
            y /= norm
            z /= norm

            self.roll.update(-1*math.atan2(y, z))
            self.pitch.update(-1*math.atan2(-x, math.sqrt(y**2 + z**2)))



    def run(self) -> None:
        t = threading.Thread(target=self._imuListener)
        t.start()
        while True:
            # Get the Left and Right pos from the Drive Process
            leftDeg = self.globalProcessDict['Drive'].leftPosition
            rightDeg = self.globalProcessDict['Drive'].rightPosition

            leftDist = (leftDeg / 360) * 2 * math.pi * Config.WHEEL_RADIUS_M
            rightDist = (rightDeg / 360) * 2 * math.pi * Config.WHEEL_RADIUS_M

            self.yaw.update((rightDist - leftDist) / Config.WHEEL_TRACK_WIDTH_M)

            # Update the condition and let connected devices know
            with self.waitCondition:
                self.latestID += 1
                self.waitCondition.notify_all()

            time.sleep(0.1)
            
            





        
