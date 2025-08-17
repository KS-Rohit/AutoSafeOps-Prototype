import serial
import time
import gspread
from oauth2client.service_account import ServiceAccountCredentials
from datetime import datetime

# Google Sheets setup
scope = ["https://spreadsheets.google.com/feeds", "https://www.googleapis.com/auth/drive"]
creds = ServiceAccountCredentials.from_json_keyfile_name("client_secret.json", scope)
client = gspread.authorize(creds)

# Open the correct spreadsheet
sheet = client.open_by_url("https://docs.google.com/spreadsheets/d/15q9cVDRT88Tzs8rj2FdKrE3Gla4zUfnjGV3iGhBcpvQ/edit?usp=sharing").sheet1

# Connect to Arduino
arduino = serial.Serial('COM9', 9600, timeout=1)
time.sleep(2)  # wait for Arduino to reboot

print(" Alcohol Detection Logger started.")
print("Press Ctrl + C to stop.")

# Continuous loop
while True:
    emp_id = input("\nEnter Employee ID (e.g., EMP001): ").strip()
    if emp_id == "":
        print("Employee ID cannot be empty. Try again.")
        continue

    print(" Waiting for reading from Arduino... (Blow into the sensor)")
    
    while True:
        line = arduino.readline().decode().strip()
        if line:
            print(" Received:", line)
            try:
                bac, status, access = line.split(",")
                now = datetime.now().strftime("%d/%m/%Y %H:%M:%S")
                sheet.append_row([emp_id, bac, status, access, now])
                print(" Logged to Google Sheet!")
                break  # Move to next employee
            except Exception as e:
                print(" Error processing data:", e)
                break
