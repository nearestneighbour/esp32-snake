#include "OLED.hpp"
#include "Snake.hpp"

Adafruit_SSD1306 display(SW, SH, &Wire, -1);
Snake snake;

void setup() {
    Serial.begin(115200);
    Wire.setPins(SDA, SCL);
    delay(10);

    if (!display.begin(SSD1306_SWITCHCAPVCC, ADDR)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;) delay(500);
    }

    snake.start(Snake::SCREENSAVER);
}

void loop() {
    display.clearDisplay();

    snake.move();
    snake.draw(display);

    display.display();
    delay(FRAME);
}
