# Automatic Street Light Control System Using LPC2148 ARM7

## 📌 Project Overview

The **Automatic Street Light Control System** is an embedded system developed using the LPC2148 ARM7 microcontroller. It automatically controls street lights based on ambient light intensity detected by an LDR sensor.
The system uses an ADC to convert the LDR's analog output into a digital value. The RTC manages time and date, while a 4×4 matrix keypad allows the user to configure time and street light schedules. A 16×2 LCD displays real-time information, including time, date, ADC value, and street light status.

## ✨ Features

- Automatic street light control based on ambient light intensity.
- LDR sensor interfaced with the ADC.
- RTC-based time and date management.
- User-configurable time and street light schedules.
- 4×4 matrix keypad for user input.
- 16×2 LCD for displaying system information.
- LED indicators to represent street light operation.
- Buzzer alarm indication.

## 🛠️ Hardware Components

- LPC2148 ARM7 Microcontroller
- <img width="720" height="1600" alt="WhatsApp Image 2026-12-08 at 11 56 00 PM" src="https://github.com/user-attachments/assets/956fb95f-7c73-43df-a395-4b84ac615bbf" />
-- LDR Sensor
- ADC
- RTC
- 4×4 Matrix Keypad
<img width="554" height="554" alt="keypad" src="https://github.com/user-attachments/assets/3c356c89-a0ec-4bdb-b42d-699f48748b39" />

- 16×2 LCD Display
  
- <img width="447" height="447" alt="lcd image" src="https://github.com/user-attachments/assets/fd4f8fb3-668a-4ab3-8df0-1e16922ef53e" />

- LEDs
- Buzzer
- Power Supply

## 💻 Software Requirements

- Embedded C
- Keil µVision IDE
- Flash Magic

- <img width="1536" height="1024" alt="LPC2148 Microcontroller System Diagram" src="https://github.com/user-attachments/assets/1ee4bafb-46fc-4132-9758-2c91b1f94b53" />

## ⚙️ Working Principle

The main objective of this project is to automatically control street lights depending on the surrounding light intensity and a predefined time schedule. It also allows the user to configure the time and operating schedule manually through a keypad.

STEP 1: Detecting the surrounding light using LDR

1.The LDR (Light Dependent Resistor) is used to detect the intensity of light in the surrounding environment.
2.Its resistance changes depending on the amount of light falling on its surface.
3.During daytime, when sunlight is high, the resistance of the LDR decreases.
4.During nighttime, when the surrounding light intensity decreases, its resistance increases.
5.The LDR is connected in a voltage divider circuit to generate a corresponding analog voltage.

Example:
- Bright sunlight → Lower LDR resistance.
- Darkness → Higher LDR resistance.
This analog voltage is provided to the ADC input of the LPC2148.

STEP 2: Converting analog signals into digital values using ADC

1.The LDR generates an analog voltage, but the microcontroller cannot directly perform numerical comparisons on that analog voltage.
2.Therefore, the ADC (Analog-to-Digital Converter) converts the analog voltage into a digital value.
3.The LPC2148 contains a 10-bit ADC.
4.A 10-bit ADC produces digital values ranging from 0 to 1023.
For example, assuming a 3.3 V ADC reference:
Analog voltage	ADC value
0 V            	0
0.8 V         	248
1.65 V        	512
2.5 V         	775
3.3 V         	1023

The microcontroller continuously reads the ADC value to understand the surrounding light conditions.

STEP 3: Comparing the ADC value with a predefined threshold

1.The LPC2148 receives the digital value from the ADC.
2.It compares the ADC value with a predefined threshold value stored in the program.
3.Depending on the comparison result, the microcontroller determines whether the environment is bright or dark.
For example, assume:
-->Threshold value = 400.
-->ADC value = 250 → Environment is bright.
-->ADC value = 700 → Environment is dark.

<img width="1600" height="582" alt="leds off" src="https://github.com/user-attachments/assets/60d8daf0-472c-422d-a791-751c0ded5097" />

**NOTE:** This comparison assumes your voltage-divider arrangement produces a higher ADC value in darkness. 
The actual direction depends on how the LDR and fixed resistor are connected.

STEP 4: Automatic street light control

1.After identifying the surrounding light conditions, the LPC2148 controls the street lights.
2.During daytime, when sufficient sunlight is available, the microcontroller switches OFF the street lights.
3.During nighttime, when the light intensity falls below the configured level, the microcontroller switches ON the street lights.
4.The microcontroller uses GPIO output pins to control a relay or transistor driver circuit.
5.The relay or driver circuit switches the actual street lights.

STEP 5: Maintaining time and date using RTC

1.The RTC (Real-Time Clock) is used to maintain the current time and date.
2.The RTC continuously maintains hours, minutes, seconds, day, month, and year.
3.It uses a backup battery to preserve time even when the main power supply is disconnected.
4.The LPC2148 communicates with the RTC to read the current time and date.
5.The microcontroller uses this information to determine whether the current time falls within the configured street light operating schedule.
For example:
-->ON time: 6:00 PM.
-->OFF time: 6:00 AM.
The RTC helps the controller follow this schedule.

STEP 6: Configuring the RTC and schedule using a keypad

The keypad provides an interface between the user and the microcontroller.
The user can perform operations such as:
1. Set the current time.
2. Set the current date.
3. Configure the street light ON time.
4. Configure the street light OFF time.
5. Change the light intensity threshold.
6.When the user presses a keypad button, the LPC2148 scans the keypad and identifies the pressed key.

7.Based on the selected option, the microcontroller updates the RTC or the corresponding schedule and threshold variables.

<img width="1871" height="4160" alt="WhatsApp Image 2026-12-09 at 12 00 52 AM" src="https://github.com/user-attachments/assets/5e4cb31a-3dc9-4ebf-bacd-2ecbb5fc700a" />


STEP 7: Displaying information using LCD

The LCD acts as the monitoring interface of your project.
It displays important information such as:
-->Current time.
-->Current date.
-->ADC value received from the LDR.
-->Street light status (ON/OFF).
-->Configured threshold value.
-->Scheduled ON and OFF times.
PROTEUS 

<img width="873" height="614" alt="protues image" src="https://github.com/user-attachments/assets/2f9a704d-1599-489d-b6b3-e7f3b85e9db0" />

## 📂 Project Structure

```text
Automatic-Street-Light-Control-System/
│
├── header_files/
│   ├── types.h
│   ├── defines.h
│   ├── delay.h
│   ├── LCD.h
│   ├── LCD_defines.h
│   ├── kpm.h
│   └── kpm_defines.h
│
├── source_files/
│   ├── main.c
│   ├── adc.c
│   ├── rtc.c
│   ├── LCD.c
│   ├── kpm.c
│   ├── delay.c
│   └── ext_proj.c
│
└── README.md
```

*Note: Update the folder and file names according to your actual project structure.*

## 🚀 Applications

- Automatic street lighting systems
- Smart city lighting
- Energy-efficient outdoor lighting
- Automatic lighting in public areas

## 🎯 Project Objective

To develop an intelligent street light control system that reduces unnecessary power consumption by automatically controlling street lights according to ambient light intensity and predefined time schedules.

## 👨‍💻 Development

Developed using **Embedded C** on the **LPC2148 ARM7 microcontroller**.
