#include <Wire.h>
#include "RTClib.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

RTC_DS3231 rtc;

// LED Pins
#define GREEN_LED 15
#define YELLOW_LED 2
#define RED_LED 4
#define BUZZER 5

// Set deadline (Example: 20 Feb 2026 10:00 AM)
int deadlineYear = 2026;
int deadlineMonth = 2;
int deadlineDay = 20;
int deadlineHour = 10;
int deadlineMinute = 0;

void setup() {
  Serial.begin(115200);
  
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Wire.begin(21, 22);

  if (!rtc.begin()) {
    Serial.println("RTC not found");
    while (1);
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (1);
  }

  display.clearDisplay();
}

void loop() {

  DateTime now = rtc.now();

  // Display Current Time
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  display.setCursor(0, 0);
  display.print("Time: ");
  display.print(now.hour());
  display.print(":");
  display.print(now.minute());

  display.setCursor(0, 20);
  display.print("Date: ");
  display.print(now.day());
  display.print("/");
  display.print(now.month());
  display.print("/");
  display.print(now.year());

  display.display();

  // Deadline logic
  DateTime deadline(deadlineYear, deadlineMonth, deadlineDay, deadlineHour, deadlineMinute, 0);

  long timeRemaining = deadline.unixtime() - now.unixtime();
  long hoursRemaining = timeRemaining / 3600;

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  if (timeRemaining <= 0) {
    // Deadline reached
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }
  else if (hoursRemaining <= 24) {
    // Less than 1 day
    digitalWrite(RED_LED, HIGH);
  }
  else if (hoursRemaining <= 72) {
    // Less than 3 days
    digitalWrite(YELLOW_LED, HIGH);
  }
  else {
    digitalWrite(GREEN_LED, HIGH);
  }

  delay(1000);
}
