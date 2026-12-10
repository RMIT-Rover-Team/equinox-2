#!/usr/bin/env python3

# Import your channel type(s)
#from DEFCOM import ChannelTransactional
#from DEFCOM import ChannelMulticast            #check with Nick 

import time

import controlPage
from ModularWebServer import ModularWebServer

if __name__ == "__main__":
    #print("Hello World")s
    

    webserver = ModularWebServer.webServer('0.0.0.0',8080,CatchAll=controlPage.controlPage())
    webserver.run()
    