#!/usr/bin/env python3

import asyncio
import websockets
import sys

if len(sys.argv) < 2:
    print("Usage: python3 wsDump.py URL")
    exit(1)
    
URI = sys.argv[1]

async def listen():
    async with websockets.connect(URI) as ws:
        print(f"Connected to {URI}")

        while True:
            msg = await ws.recv()
            print(msg)

asyncio.run(listen())