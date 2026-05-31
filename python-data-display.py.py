import serial
import csv
import os
from datetime import datetime

ser = serial.Serial('COM6', 9600, timeout=2)

filename = 'solar_data.csv'
file_exists = os.path.exists(filename)

last_save_time = None

with open(filename, 'a', newline='') as file:
    writer = csv.writer(file)
    if not file_exists:
        writer.writerow(['Date', 'Time', 'Voltage (V)', 'Current (A)', 'Power (W)'])

    print("Saving data to solar_data.csv every 1 minute ...")
    print("Press CTRL+C to stop")

    while True:
        try:
            line = ser.readline().decode('utf-8').strip()
            if line.startswith('Voltage:'):
                parts = line.split('|')
                voltage = parts[0].replace('Voltage:', '').replace('V', '').strip()
                current = parts[1].replace('Current:', '').replace('A', '').strip()
                power = str(round(float(voltage) * float(current), 3))

                now = datetime.now()

                # Save only every 1 minute
                if last_save_time is None or (now - last_save_time).seconds >= 60:
                    date = now.strftime('%Y-%m-%d')
                    time = now.strftime('%H:%M:%S')

                    writer.writerow([date, time, voltage, current, power])
                    file.flush()
                    last_save_time = now
                    print(f"SAVED: {date} {time} | V:{voltage} I:{current} P:{power}")
                else:
                    remaining = 60 - (now - last_save_time).seconds
                    print(f"Next save in {remaining} seconds...", end='\r')

        except KeyboardInterrupt:
            print("\nStopped!")
            break
        except Exception as e:
            pass

