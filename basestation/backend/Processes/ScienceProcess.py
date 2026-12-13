# An example process
from AbstractProcess import AbstractProcess
from DEFCOM import ChannelLossyCast
import time
import WSPageStub
import json
import threading
from Processes.common import togglerButton
import Config

"""
Equinox 2 Monothread application V1.0

Authors:
- Kaelan Grainger (MegaKG)

"""



class ScienceProcess(AbstractProcess):
    def __init__(self) -> None:
        print("Starting Science")

        # Start the listener for drive
        self.telemChannel = ChannelLossyCast.LossyCastSubscriber("COMFILES/ScienceStatus.defcom")
        self.scienceChannel = ChannelLossyCast.LossyCastPublisher("COMFILES/Science.defcom")
        print("Established Science Channel")

        # Start the websocket stub for this process
        self.globalProcessDict['webserver'].newHandler("/ws/scienceStatus", self._wsTelemHandler)
        self.globalProcessDict['webserver'].newHandler("/ws/scienceControl", self._wsControlHandler)

        # Returned Telem Values
        self.GotDrillRPM = 0
        self.SetDrillRPM = 0
        self.Temperature = 0
        self.Heater = 0
        self.TOF = 0

        self.DrillGantryVelocity = 0
        self.DetectionXGantryVelocity = 0
        self.DetectionYGantryVelocity = 0
        self.DetectionLightState = 0


        # Websocket Handler Signalling to ensure that all clients get alerted when message arrives
        self.waitCondition = threading.Condition()
        self.latestID = 0


    # Will spawn asynchronously
    def _wsTelemHandler(self, Connection: WSPageStub.WSConnection):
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
                        "DrillRPM":self.GotDrillRPM*-1,
                        "Temperature":self.Temperature,
                        "Heater":self.Heater,
                        "TOF":self.TOF
                    }
                ))
            except Exception as E:
                print("Science WS Handler Error",E)
                break
        Connection.close()

    # Will also spawn asynchronously
    def _wsControlHandler(self, Connection: WSPageStub.WSConnection):
        while True:
            # Get the control message
            try:
                command = json.loads(Connection.recv())
                Action = command["Action"]
                Value = command["Value"]

                print("Science Control Message: action=",Action,"Value=",Value)

                if Action == "ExtractionHeater":
                    self.Heater = (int(Value) == 1)
                if Action == "ExtractionRPM":
                    self.SetDrillRPM = int(Value)
                if Action == "ExtractionHeight":
                    self.DrillGantryVelocity = int(Value)
                if Action == "DetectionHeight":
                    self.DetectionYGantryVelocity = int(Value)
                if Action == "DetectionLateral":
                    self.DetectionXGantryVelocity = int(Value)

                # Now assert 
                outgoing = self.scienceChannel.getNewMessageObject()

                outgoing.setChar("Heater",self.Heater.to_bytes(1))
                outgoing.setInt("DrillSpeed",self.SetDrillRPM*-1)
                outgoing.setInt("DrillGantryMove",self.DrillGantryVelocity)
                outgoing.setInt("DetectionGantryXMove",self.DetectionXGantryVelocity)
                outgoing.setInt("DetectionGantryYMove",self.DetectionYGantryVelocity)
                outgoing.setChar("DetectionLightState",b'\x00')
                outgoing.setChar("EStop",b'\x00')

                self.scienceChannel.publish(outgoing)

            except Exception as E:
                print("Science WS Control Error",E)
                break
        Connection.close()

    # The Telem Channel Listener
    def _telemListener(self):
        while True:
            msg = self.telemChannel.subscribe()

            self.SetDrillRPM = msg.getInt("DrillRPM")
            self.Temperature = msg.getFloat("Temperature")

            print("MSG ID = ",self.latestID)

            # Update the condition and let connected devices know
            with self.waitCondition:
                self.latestID += 1
                self.waitCondition.notify_all()


    def run(self) -> None:
        self._telemListener()






        
