#include "Controller.hpp"
#include "OLED.hpp"
#include "Snake.hpp"

Adafruit_SSD1306 display(OLED_SW, OLED_SH, &Wire, -1);
Keyboard ctrl;
Snake snake(&ctrl);

void setup() {
    Serial.begin(115200);
    Wire.setPins(OLED_SDA, OLED_SCL);
    delay(10);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;) delay(5000);
    }

    display.cp437(true);
    //snake.start();
}

void loop() {
    display.clearDisplay();

    snake.update();
    snake.draw(display);

    display.display();
    delay(OLED_FRAME);
}
