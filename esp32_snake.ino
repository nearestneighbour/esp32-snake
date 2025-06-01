#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SW      128        // Screen width
#define SH      64         // Screen height
#define SDA     5          // GPIO pin used for SDA
#define SCL     4          // GPIO pin used for SCL
#define ADDR    0x3C       // Memory address for OLED screen
Adafruit_SSD1306 display(SW, SH, &Wire, -1);

#define FRAME   200
#define SPEED   1
#define LENGTH  25
#define DIRLEN  4

short int posX[LENGTH], posY[LENGTH];
byte dir, newdir, dirtime = 0;

void setup() {
    Serial.begin(9600);
    Wire.setPins(SDA, SCL);
    delay(10);

    if (!display.begin(SSD1306_SWITCHCAPVCC, ADDR)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;) delay(500);
    }

    for (int i = 0; i < LENGTH; i++) {
        posX[i] = -1;
        posY[i] = -1;
    }

    // random
    posX[0] = 50;
    posY[0] = 30;
    dir = 0;
}

void loop() {
    display.clearDisplay();

    // if serial available, get_move() else randdir()
    // get_move();
    randdir();
    move();
    draw();

    display.display();
    delay(FRAME);
}

void randdir() {
    if (dirtime > DIRLEN) {
        dirtime = 0;
        newdir = random(4);
        while ((newdir != dir) && ((newdir % 2) == (dir % 2))) newdir = random(4);
        dir = newdir;
    } else {
        dirtime++;
    }
}

void move() {
    for (int i = LENGTH-1; i > 0; i--) {
        posX[i] = posX[i-1];
        posY[i] = posY[i-1];
    }

    if (dir == 0 || dir == 2) {
        if (dir == 0) posX[0] = (posX[0] + SPEED + SW) % SW; // right
        else          posX[0] = (posX[0] - SPEED + SW) % SW; // left
    } else if (dir == 1 || dir == 3) {
        if (dir == 1) posY[0] = (posY[0] - SPEED + SH) % SH; // up
        else          posY[0] = (posY[0] + SPEED + SH) % SH; // down
    }
}

void draw() {
    for (int i = 0; i < LENGTH; i++) {
        if (posX[i] != -1 && posY[i] != -1) {
            display.drawPixel(posX[i], posY[i], SSD1306_WHITE);
        }
    }
}
