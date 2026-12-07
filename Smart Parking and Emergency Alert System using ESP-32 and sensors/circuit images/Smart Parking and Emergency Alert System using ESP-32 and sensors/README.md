# Smart Parking and Emergency Alert System Using ESP32 and Sensors

An IoT-based smart parking and emergency alert system developed as a
Mobile and Wireless Communications Sessional project at **International
Islamic University Chittagong (IIUC)**.

## Project Overview

The system uses an ESP32 microcontroller and multiple sensors to monitor
parking-space occupancy, detect carbon monoxide (CO), and allow a user
to request emergency assistance. Parking and sensor status are shown on
an OLED display and can be monitored remotely through the Blynk IoT
application. For an emergency request, the SIM800L GSM module is used to
send an SMS alert and place a phone call to a predefined number.

## Objectives

-   Develop an IoT-based smart parking monitoring system.
-   Detect whether a parking space is occupied or vacant using a Hall
    Effect sensor.
-   Monitor gas levels using a gas sensor.
-   Provide an emergency help-request function using a touch sensor.
-   Display real-time parking and emergency status on an OLED display.
-   Send SMS notifications to a predefined phone number using the
    SIM800L GSM module.
-   Monitor parking and emergency conditions remotely through the Blynk
    IoT application.
-   Improve parking management and provide a basic emergency-alert
    solution.

## Hardware and Software Requirements

  ------------------------------------------------------------------------
                           No. Component / Tool      Purpose
  ---------------------------- --------------------- ---------------------
                             1 ESP32 Development     Main controller;
                               Board                 reads sensors and
                                                     manages system
                                                     functions

                             2 OLED Display          Displays system
                               (SSD1306, 128×64)     status

                             3 MQ-7 Gas Sensor       Detects carbon
                               Module                monoxide (CO)

                             4 Hall Effect Sensor    Detects parking-space
                                                     occupancy

                             5 Touch Sensor (TTP223) Allows an emergency
                                                     help request

                             6 SIM800L GSM Module    Sends SMS alerts and
                                                     makes phone calls

                             7 Breadboard and jumper Hardware prototyping
                               wires                 and connections

                             8 Power supply          Powers the circuit

                             9 GSM antenna and SIM   Supports GSM
                               card                  communication

                            10 Wi-Fi connection      Connects the ESP32 to
                                                     the Blynk service

                            11 Arduino IDE           Development
                                                     environment

                            12 Blynk IoT application Remote monitoring and
                                                     notifications
  ------------------------------------------------------------------------

## System Operation

1.  The ESP32 continuously reads the connected sensor inputs.
2.  The Hall Effect sensor detects the parking-space condition. The
    status is updated on the OLED display and in the Blynk application.
3.  The MQ-7 sensor monitors carbon monoxide levels. When the configured
    threshold is reached, the system triggers an alert.
4.  A user can activate the TTP223 touch sensor to request emergency
    assistance.
5.  When an emergency request is activated, the system displays an SOS
    message and uses the SIM800L module to send an SMS and make a phone
    call.
6.  The Blynk application provides remote monitoring and notifications.

## Circuit Diagram

The project report includes the ESP32 pin-connection diagram on page 3.

![ESP32 circuit and pin connection
diagram](Circuit-Images/circuit-diagram.png)

## Hardware Implementation

The prototype was assembled using an ESP32 development board, OLED
display, sensors, SIM800L GSM module, breadboard, and jumper wires. The
real-time hardware implementation is shown on page 4 of the project
report.

![Real-time hardware
implementation](Circuit-Images/hardware-implementation.jpg)

## Project Demonstration

Add your demonstration video link here:

**Video:** \[Add YouTube or Google Drive link\]

## Project Report

The complete project report is included in this repository:

[View the project
report](Project-Report/FINAL_ASSIGNMENT_SUBMISSION.pdf)

## Estimated Project Cost

The following costs are taken from the project report (BDT).

    No. Component                         Quantity   Estimated Price (BDT)
  ----- ------------------------------- ---------- -----------------------
      1 ESP32 Development Board                  1                     520
      2 OLED Display (SSD1306 128×64)            1                     290
      3 MQ-7 Gas Sensor Module                   1                     178
      4 Hall Effect Sensor                       1                      28
      5 Touch Sensor (TTP223)                    1                      45
      6 SIM800L GSM Module                       1                     395
      7 Breadboard                               1                     150
      8 Jumper Wires                         1 set                     100
      9 SIM800L Power Supply                     1                     150
     10 GSM Antenna                              1                      80
     11 SIM Card                                 1                     100
        **Total**                                            **2,136 BDT**

*These are the estimated prices recorded in the project report and may
vary by supplier.*

## Conclusion

The Smart Parking and Emergency Alert System combines IoT-based parking
monitoring with basic emergency monitoring. The ESP32 processes sensor
data, the OLED displays system status, and Blynk provides remote
monitoring. The MQ-7 sensor monitors carbon monoxide, while the touch
sensor allows emergency requests. The SIM800L module sends SMS alerts
and makes phone calls. The project demonstrates an affordable and
expandable approach to improving parking management and safety in
residential buildings, offices, and shopping malls.

## Project Information

-   **Institution:** International Islamic University Chittagong (IIUC)
-   **Department:** Electrical and Telecommunication Engineering (ETE)
-   **Course Code:** ETE-3644
-   **Course Title:** Mobile and Wireless Communications Sessional
-   **Project:** Smart Parking and Emergency Alert System Using ESP32
    and Sensors

## Notes

-   The report's objectives section refers to an MQ-2 gas sensor in one
    item, while its components list, working principle, and cost table
    identify the sensor as MQ-7. This README follows the MQ-7
    specification used in those latter sections. Verify the actual
    module used in your hardware before publishing.
-   The image paths above are expected repository paths. Add your own
    circuit and hardware photos using those filenames, or update the
    paths to match your uploaded images.
-   Add the actual demonstration video URL before publishing.
-   The report does not include source code. Add your Arduino IDE source
    files to a `Source-Code/` folder if you want to share them.

------------------------------------------------------------------------
