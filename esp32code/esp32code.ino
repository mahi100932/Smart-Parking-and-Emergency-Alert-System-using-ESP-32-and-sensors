

 

// ESP32 + Blynk + OLED + MQ7 + Touch + Hall + SIM800L
// SSD1306 OLED 128x64
#define BLYNK_TEMPLATE_ID   "TMPL6GOlJDk_4"
#define BLYNK_TEMPLATE_NAME "ESP 32 LCD"
#define BLYNK_AUTH_TOKEN    "Yi82mgSxuwc-uB2VeQrx0kSRu-2dJ4aR"
 
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
 
// OLED CONFIGURATION
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
 
Adafruit_SSD1306 display(
 SCREEN_WIDTH,
 SCREEN_HEIGHT,
 &Wire,
 OLED_RESET
);
 
// WIFI CONFIGURATION
char ssid[] = "your wifi name";
char pass[] = "your wifi password";
 
// SENSOR PINS
#define HALL_PIN  19
#define TOUCH_PIN 13
#define MQ7_PIN   26
 
// SIM800L UART
#define RXD2 16
#define TXD2 17
 
HardwareSerial sim800(2);
 
// PHONE NUMBER
String phoneNumber = "+8801868735777";
 
// VARIABLES
int hallState;
int touchState;
int gasState;
 
String statusMessage = "";
 
// ALERT FLAGS
bool gasAlertSent = false;
bool helpAlertSent = false;
 
 
void showMessage(String line1, String line2)
{
 display.clearDisplay();
 
 display.setTextColor(SSD1306_WHITE);
 display.setTextSize(2);
 
 int16_t x1, y1;
 uint16_t w, h;
 
 display.getTextBounds(line1, 0, 0, &x1, &y1, &w, &h);
 display.setCursor((128 - w) / 2, 8);
 display.println(line1);
 
 display.getTextBounds(line2, 0, 0, &x1, &y1, &w, &h);
 display.setCursor((128 - w) / 2, 36);
 display.println(line2);
 
 display.display();
}
 
 
void showVacant()
{
 display.clearDisplay();
 
 display.drawRect(25, 20, 50, 20, WHITE);
 display.fillCircle(35, 42, 4, WHITE);
 display.fillCircle(65, 42, 4, WHITE);
 
 display.setTextSize(2);
 display.setCursor(10, 50);
 display.print("VACANT");
 
 display.display();
}
 
void showOccupied()
{
 display.clearDisplay();
 
 display.fillRect(25, 20, 50, 20, WHITE);
 display.fillCircle(35, 42, 4, WHITE);
 display.fillCircle(65, 42, 4, WHITE);
 
 display.setTextSize(2);
 display.setCursor(0, 50);
 display.print("OCCUPIED");
 
 display.display();
}
 
 
 
void showGasLeak()
{
 display.clearDisplay();
 
 display.fillTriangle(50, 45, 65, 10, 80, 45, WHITE);
 
 display.setTextSize(1);
 display.setCursor(20, 0);
 display.print("GAS LEAKAGE");
 
 display.display();
}
 
void showHelp()
{
 display.clearDisplay();
 
 display.setTextSize(3);
 display.setCursor(15, 10);
 display.print("SOS");
 
 display.setTextSize(1);
 display.setCursor(10, 50);
 display.print("HELP REQUESTED");
 
 display.display();
}
 
 
void sendSMS(String msg)
{
 sim800.println("AT+CMGF=1");
 delay(1000);
 
 sim800.print("AT+CMGS=\"");
 sim800.print(phoneNumber);
 sim800.println("\"");
 
 delay(1000);
 
 sim800.print(msg);
 delay(500);
 
 sim800.write(26);
 delay(5000);
 
 Serial.println("Message Sent");
}
 
 
void makeCall()
{
 Serial.println("Calling...");
 
 sim800.print("ATD");
 sim800.print(phoneNumber);
 sim800.println(";");
 
 delay(15000);
 
 sim800.println("ATH");
 
 Serial.println("Call Ended");
}
 
 
void setup()
{
 Serial.begin(115200);
 
 pinMode(HALL_PIN, INPUT);
 pinMode(TOUCH_PIN, INPUT);
 pinMode(MQ7_PIN, INPUT);
 
 Wire.begin(21, 22);
 
 if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
 {
   Serial.println("OLED Failed");
 
   while (true);
   {
   }
 }
 
 showMessage("WIFI", "CONNECT");
 
 // SIM800L
 sim800.begin(9600, SERIAL_8N1, RXD2, TXD2);
 
 delay(3000);
 
 sim800.println("AT");
 delay(1000);
 
 // BLYNK
 Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
 
 showMessage("SYSTEM", "READY");
 
 delay(2000);
}
 
 
void loop()
{
 Blynk.run();
 
 hallState = digitalRead(HALL_PIN);
 touchState = digitalRead(TOUCH_PIN);
 gasState = digitalRead(MQ7_PIN);
 
 // GAS DETECTED
 if (gasState == LOW)
 {
   showGasLeak();
 
   statusMessage = "GAS DETECTED!";
 
   Blynk.virtualWrite(V3, statusMessage);
 
   Blynk.virtualWrite(V0, 1);
   Blynk.virtualWrite(V1, 0);
   Blynk.virtualWrite(V2, 0);
 
   if (!gasAlertSent)
   {
     Blynk.logEvent(
       "gas_alert",
       "Gas Leakage Detected!"
     );
 
     sendSMS("ALERT! Gas Leakage Detected!");
 
     gasAlertSent = true;
   }
 }
 
 // HELP REQUEST
 else if (touchState == HIGH)
 {
   showHelp();
 
   statusMessage = "HELP REQUESTED!";
 
   Blynk.virtualWrite(V3, statusMessage);
 
   Blynk.virtualWrite(V1, 1);
 
   Blynk.virtualWrite(V0, 0);
   Blynk.virtualWrite(V2, 0);
 
   if (!helpAlertSent)
   {
     Blynk.logEvent(
       "help_alert",
       "Emergency Help Requested!"
     );
 
     sendSMS("EMERGENCY! Help Requested!");
 
     makeCall();
 
     helpAlertSent = true;
   }
 }
 
 // PARKING OCCUPIED
 else if (hallState == LOW)
 {
   showOccupied();
 
   statusMessage = "PARKING OCCUPIED";
 
   Blynk.virtualWrite(V3, statusMessage);
 
   Blynk.virtualWrite(V2, 1);
 
   Blynk.virtualWrite(V0, 0);
   Blynk.virtualWrite(V1, 0);
 
   gasAlertSent = false;
   helpAlertSent = false;
 }
 
 // PARKING VACANT
 else
 {
   showVacant();
 
   statusMessage = "PARKING VACANT";
 
   Blynk.virtualWrite(V3, statusMessage);
 
   Blynk.virtualWrite(V0, 0);
   Blynk.virtualWrite(V1, 0);
   Blynk.virtualWrite(V2, 0);
 
   gasAlertSent = false;
   helpAlertSent = false;
 }
 
 delay(500);
}