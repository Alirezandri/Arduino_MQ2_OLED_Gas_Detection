#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_MOSI 11
#define OLED_CLK  13
#define OLED_DC   9
#define OLED_CS   10
#define OLED_RST  8

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  OLED_MOSI,
  OLED_CLK,
  OLED_DC,
  OLED_RST,
  OLED_CS
);

const int mq2Pin = A0;
const int redLED = 2;
const int warningLevel = 30;
const int dangerLevel = 70;

void setup() {
  pinMode(redLED, OUTPUT);
  digitalWrite(redLED, LOW);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC)) {
    while (true);
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  int gasValue = analogRead(mq2Pin);
  int gasPercent = map(gasValue, 0, 1023, 0, 100);
  gasPercent = constrain(gasPercent, 0, 100);
  String status;
  if (gasPercent < warningLevel) {
    status = "SAFE";
    digitalWrite(redLED, LOW);
  }
  else if (gasPercent < dangerLevel) {
    status = "WARNING";
    digitalWrite(redLED, LOW);
  }
  else {
    status = "DANGER";
    digitalWrite(redLED, HIGH);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(12, 0);
  display.println("MQ2 GAS SENSOR");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 18);
  display.print("ADC : ");
  display.println(gasValue);
  display.setCursor(0, 34);
  display.print("Gas : ");
  display.print(gasPercent);
  display.println("%");
  display.setCursor(0, 50);
  display.print("Status: ");
  display.println(status);
  display.display();

  //Serial Monitor
  Serial.print("ADC: ");
  Serial.print(gasValue);
  Serial.print("   Gas: ");
  Serial.print(gasPercent);
  Serial.print("%   ");
  Serial.println(status);

  delay(200);
}
