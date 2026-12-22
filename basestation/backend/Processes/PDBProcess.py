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



class PDBProcess(AbstractProcess):
    def __init__(self) -> None:
        print("Starting PDB")

        # Start the listener for drive
        self.telemChannel = ChannelLossyCast.LossyCastSubscriber("COMFILES/PDBState.defcom")
        self.controlChannel = ChannelLossyCast.LossyCastPublisher("COMFILES/PDBControl.defcom")
        print("Established PDB Channel")

        # Start the websocket stub for this process
        self.globalProcessDict['webserver'].newHandler("/ws/pdbStatus", self._wshandler)
        self.globalProcessDict['webserver'].newHandler("/ws/pdbControl", self._wsControlhandler)

        # Returned Telem Values
        self.PDBState = {
            "Switch":{
                "Current":[0,0,0,0,0,0],
                "Voltage":[0,0,0,0,0,0],
                "Power":[0,0,0,0,0,0],
                "Temp":[0,0,0,0,0,0],
                "State":[0,0,0,0,0,0]
            },
            "Buck":{
                "Current":[0,0,0,0],
                "Voltage":[0,0,0,0],
                "Power":[0,0,0,0],
                "Temp":[0,0,0,0],
                "State":[0,0,0,0]
            }
        }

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
            #print(self.PDBState)
            try:
                Connection.send(json.dumps(
                    self.PDBState
                ))
            except Exception as E:
                print("PDB Status WS Handler Error",E)
                break
        Connection.close()

    def _wsControlhandler(self, Connection: WSPageStub.WSConnection):
        while True:
            # Get a WS message {"target":"Switch" | "Buck", "channel":0-6, "value":0|1}
            command = json.loads(Connection.recv())


            # Extract the Target Device, Channel, and Value
            if command["target"].lower() == "switch":
                target = b'S'
            elif command["target"].lower() == "buck":
                target = b'B'
            else:
                print("Invalid Target")
                continue

            channel = int(command["channel"])
            value = int(command["value"])

            # Construct a DEFCOM Message
            message = self.controlChannel.getNewMessageObject()
            message.setChar("Target", target)
            message.setChar("Channel", channel.to_bytes(1))
            message.setChar("SetValue", value.to_bytes(1))

            self.controlChannel.sendMessage(message)



    # The Telem Channel Listener
    def _telemListener(self):
        while True:
            msg = self.telemChannel.subscribe()

            # Copy the switch data
            for i in range(6):
                self.PDBState["Switch"]["Current"][i] = msg.getFloat("Switch.Current",i)
                self.PDBState["Switch"]["Voltage"][i] = msg.getFloat("Switch.Voltage",i)
                self.PDBState["Switch"]["Power"][i] = msg.getFloat("Switch.Power",i)
                self.PDBState["Switch"]["Temp"][i] = msg.getFloat("Switch.Temp",i)
                self.PDBState["Switch"]["State"][i] = msg.getChar("Switch.State",i)[0]

            for i in range(4):
                self.PDBState["Buck"]["Current"][i] = msg.getFloat("Buck.Current",i)
                self.PDBState["Buck"]["Voltage"][i] = msg.getFloat("Buck.Voltage",i)
                self.PDBState["Buck"]["Power"][i] = msg.getFloat("Buck.Power",i)
                self.PDBState["Buck"]["Temp"][i] = msg.getFloat("Buck.Temp",i)
                self.PDBState["Buck"]["State"][i] = msg.getChar("Buck.State",i)[0]

            # Update the condition and let connected devices know
            with self.waitCondition:
                self.latestID += 1
                self.waitCondition.notify_all()


    def run(self) -> None:
        self._telemThread = threading.Thread(target=self._telemListener, daemon=True)
        self._telemThread.start()

        # Handle the XBox Control of the Drive Stack

        while True:
            #
            pass




        
