from ModularWebServer import Pages
from DEFCOM import ChannelLossyCast

class controlPage(Pages.webpage):
    # Add additional variables to the init function
    def __init__(self,Options=None):
        super().__init__(Options)

        self.publisher = ChannelLossyCast.LossyCastPublisher("COMFILES/Drive.defcom")

    def connect(self,Request: Pages.Connection):
        path = Request.getRequestHeader().getResource()

        if path == '/setspeed':
            Request.sendCode(200)
            Request.sendType("text/html")
    
            Request.print("OK")

            # Send the speeds
            # Get Left Speed
            Left = float(Request.getRequestHeader().getVariable("lh")) * -1
            Right = float(Request.getRequestHeader().getVariable("rh")) * -1

            print("Speed",Left, Right)

            message= self.publisher.getNewMessageObject()
            message.setFloat("LeftSpeed", Left)
            message.setFloat("RightSpeed", Right)
            message.setChar("Enable", b'\x01')

            message.setChar("DriveMode", b'\x00')

            # Zero the rest
            message.setChar("Calibrate", b'\x00')



            #print("Sending controller state: left_stick={}, right_stick={}, right_bumper={}, dpad_up={}, dpad_down={}, dpad_left={}, dpad_right={}".format(left_stick, right_stick, right_bumper, dpad_up, dpad_down, dpad_left, dpad_right))
            self.publisher.publish(message)
            Request.close()

        else:
            f = open("MainPage.html","r")
            D = f.read()
            f.close()

            Request.sendCode(200)
            Request.sendLength(len(D))
            Request.sendType("text/html\n")
            Request.getConnectionObject().sendstdat(D)
            #Request.close()


        