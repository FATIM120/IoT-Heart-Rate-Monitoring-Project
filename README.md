# IoT Heart Rate Monitoring Project

## Overview
This project is an advanced IoT-based heart rate monitoring system designed for real-time physiological data acquisition, analysis, alerting, and visualization. It leverages an Arduino-compatible microcontroller, the MAX30102 heart rate sensor, a 16x2 I2C LCD display, a buzzer, and includes a custom dashboard for data visualization and analysis. The system is suitable for educational, prototyping, or health technology demonstration purposes.

## Objectives
- Measure heart rate (BPM) in real time and provide immediate feedback
- Alert the user to abnormal heart rates (tachycardia or bradycardia)
- Offer data for further analysis, including machine learning and business intelligence
- Demonstrate a complete IoT pipeline from sensor to user interface, dashboard visualization, and data analysis
- Create an interactive dashboard to visualize and analyze collected heart rate data

## Features
- **Live heart rate monitoring**: Uses the MAX30102 sensor to detect heartbeats and calculate BPM
- **User interface**: LCD displays heart rate and risk status (HIGH, LOW, NORMAL)
- **Audio alert**: Buzzer sounds for abnormal BPM values (above 120 or below 60)
- **Serial data streaming**: Sends raw sensor data to Arduino Serial Plotter for visualization
- **Dashboard**: A custom dashboard is created to visualize, monitor, and analyze heart rate data trends, risk events, and summaries
- **Error handling**: Detects sensor connection issues and absence of finger on sensor
- **Data smoothing**: Averages multiple BPM readings to reduce noise
- **Expandability**: Includes resources for machine learning and BI integration

## Hardware Requirements
- Arduino-compatible board (Uno, Mega, Nano, etc.)
- MAX30102 heart rate sensor module
- 16x2 LCD display with I2C interface (address 0x27)
- Buzzer (digital output, default pin 3)
- Breadboard and jumper wires
- USB cable for programming

## Wiring Diagram
See `Materiel.jpg` for a detailed wiring diagram. Typical connections:
- MAX30102: SDA → A4, SCL → A5, VCC → 3.3V/5V, GND → GND
- LCD: SDA → A4, SCL → A5, VCC → 5V, GND → GND
- Buzzer: Positive lead → pin 3, Negative lead → GND

## File Structure
- `projetIOT.ino`: Main Arduino sketch implementing the monitoring logic
- `Materiel.jpg`: Hardware schematic/wiring diagram
- `PresentationIOT.pdf`: Project presentation (objectives, methodology, results, screenshots)
- `Application_machine_learning.zip`: Scripts, datasets, or notebooks for advanced analytics/ML
- `BI.zip`: Business intelligence resources (dashboards, data exports, reports)
- `dashboard/` or `dashboard.zip`: Folder or archive containing the dashboard code (e.g., Python, Jupyter, or web dashboard for heart rate data visualization)
- `Video.mp4`: Demonstration video of the working prototype

## Software Details
### Arduino Sketch (`projetIOT.ino`)
- **Libraries Used:**
  - `LiquidCrystal_I2C`: LCD control via I2C
  - `Wire`: I2C communication
  - `MAX30105` and `heartRate.h`: Sensor drivers and heart rate algorithms
- **Key Functions:**
  - `setup()`: Initializes hardware, checks sensor, displays instructions
  - `loop()`: Reads IR values, detects beats, calculates/averages BPM, updates LCD, triggers buzzer, streams data
  - **Risk Logic:**
    - BPM > 120: High risk (buzzer ON, "HIGH!")
    - BPM < 60: Low risk (buzzer intermittent, "LOW!")
    - 60 ≤ BPM ≤ 120: Normal (buzzer OFF, "Normal")
  - **Error Handling:**
    - Displays "No finger detected" if IR value is low
    - Freezes if sensor is not connected

### Dashboard
- The project includes a dashboard for visualizing and analyzing heart rate data. This dashboard allows users to:
  - Upload or stream collected heart rate data
  - View real-time and historical BPM trends
  - Identify risk events (high/low heart rate)
  - Generate summary statistics and visual reports
- The dashboard may be implemented using Python (e.g., Dash, Streamlit), Jupyter Notebook, or web technologies. See the `dashboard/` or `dashboard.zip` for source code and usage instructions.

### Machine Learning & BI
- `Application_machine_learning.zip`: May contain Python notebooks, scripts, or sample data for predictive analytics (e.g., classifying heart rate patterns)
- `BI.zip`: May include Excel files, dashboards, or SQL queries for analyzing collected heart rate data

## Getting Started
### 1. Hardware Setup
- Assemble components as per `Materiel.jpg`
- Double-check I2C addresses and wiring

### 2. Software Setup
- Open `projetIOT.ino` in Arduino IDE
- Install libraries: `LiquidCrystal_I2C`, `MAX30105`, `Wire`, `heartRate.h`
- Select correct board and port, upload sketch

### 3. Operation
- Power on the device
- Place your finger on the MAX30102 sensor
- Watch LCD for BPM and risk status
- Listen for buzzer alerts
- Open Serial Plotter (baud 115200) for live waveform

### 4. Data Analysis (Optional)
- Unzip and explore `Application_machine_learning.zip` and `BI.zip` for advanced analytics

## Troubleshooting
- **No display or sensor error:** Check wiring, power, and I2C addresses
- **No BPM detected:** Ensure finger is placed firmly on sensor
- **Frequent buzzer:** Check sensor placement or try another finger

## Additional Resources
- **Presentation:** `PresentationIOT.pdf` (project summary, screenshots)
- **Machine Learning:** `Application_machine_learning.zip` (advanced analytics)
- **Business Intelligence:** `BI.zip` (data analysis tools)
- **Video Demo:** `Video.mp4` (system in action)

## Authors & Contact
- Project developed by Fatima Zohra KAJJOUT
- Contact: Fatima Zohra KAJJOUT — fatimazohrakajjout@gmail.com


