#!/usr/bin/env python
import serial
import time

print("Connecting to COM3...")
ser = serial.Serial('COM3', 115200, timeout=0.5)
time.sleep(2)

print("=" * 60)
print("Servo Motor SG90 - Serial Monitor")
print("=" * 60)
print()

try:
    count = 0
    while True:
        if ser.in_waiting > 0:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if line:
                print(f"[{count}] {line}")
                count += 1
        time.sleep(0.01)
except KeyboardInterrupt:
    print("\n\nStopped by user")
finally:
    ser.close()
    print("Port closed")


