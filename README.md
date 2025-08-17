AutoSafeOps – Alcohol Detection Based Access Control with Cloud Logging

Overview

AutoSafeOps is a prototype system designed to enhance workplace safety by integrating alcohol detection with access control. Built on Arduino + MQ3 sensor, the system prevents unauthorized access by intoxicated individuals and ensures reliable logging of safety checks through cloud-based data recording.

This project demonstrates how low-cost hardware + intelligent software can address real-world industrial safety challenges, with potential scalability into AI-driven safety compliance platforms.

Features

✅ Alcohol Detection – Uses MQ3 sensor to measure Breath Alcohol Concentration (BAC).

✅ Access Control – Relay control for gate/attendance machine based on BAC status.

✅ User Feedback – LCD display, buzzer, and LEDs for instant decision feedback.

✅ Cloud Logging – Python script pushes employee ID, BAC, status, decision, and timestamp to Google Sheets.

✅ Low-Cost & Scalable – Uses easily available hardware components.

✅ Future Ready – Can be extended with AI dashboards and predictive analytics for workforce safety compliance.

Hardware Requirements

1. Arduino Uno

2. MQ3 Alcohol Sensor

3. 16x2 LCD Display

4. Relay Module

5. Buzzer & LEDs

6. USB Cable + PC

Software Requirements

1. Arduino IDE

2. Python 3.x

3. Google Sheets API (for cloud logging)

4. Required Python libraries:  pip install gspread oauth2client

| Employee ID | BAC (mg/L) | Status | Access Decision | Timestamp           |
| ----------- | ---------- | ------ | --------------- | ------------------- |
| EMP001      | 0.000      | Safe   | Access Granted  | 2025-08-17 10:15:22 |
| EMP002      | 0.095      | Unsafe | Access Denied   | 2025-08-17 10:18:05 |


Future Extensions

AI-powered dashboard for predictive safety analytics.

Edge-based IoT module for real-time monitoring.

Integration with attendance/HRMS systems.

Advanced anomaly detection for false positives.


License

This project is released under the MIT License – free to use, modify, and distribute with attribution.
