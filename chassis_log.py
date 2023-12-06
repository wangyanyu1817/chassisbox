#!/usr/bin/python3.8

import can
import os
import time

try:
    os.system(
        "sudo ip link set can0 down; sudo ip link set can0 up type can bitrate 500000")
    time.sleep(1)
    bus = can.interface.Bus(bustype='socketcan',
                            channel='can0', bitrate=5000000)
    while True:
        data = bus.recv()
        print(str(data.data.decode('utf-8')), end="")

except Exception as e:
    print(e)
    bus.shutdown()  # !/usr/bin/sh
