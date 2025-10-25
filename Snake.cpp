#include <Adafruit_SSD1306.h>

#include "Controller.hpp"
#include "OLED.hpp"
#include "Snake.hpp"

Snake::Snake(Controller* ctrl, bool play) : CTRL(ctrl) {
    play ? start() : screensaver();
}

void Snake::start() {
    set_paused(false);
    set_auto(false);
    set_grow(true);
    set_length(1);
    random_pos();
    random_dot();
}

void Snake::screensaver() {
    set_paused(false);
    set_auto(true);
    set_grow(false);
    set_length(SNAKE_AUTO_LENGTH);
    random_pos();
    random_dot();
}

void Snake::update() {
    check_input();
    if (get_paused()) return;
    if (get_auto()) auto_dir();

    for (int i = length-1; i > 0; i--) {
        posX[i] = posX[i-1];
        posY[i] = posY[i-1];
    }

    byte dir = get_direction();
    switch (dir) {
        case 0: posX[0] += (OLED_SW + speed); posX[0] %= OLED_SW; break; // right
        case 1: posY[0] += (OLED_SH + speed); posY[0] %= OLED_SH; break; // up
        case 2: posX[0] += (OLED_SW - speed); posX[0] %= OLED_SW; break; // left
        case 3: posY[0] += (OLED_SH - speed); posY[0] %= OLED_SH; break; // down
    }

    check_dot();
}

void Snake::draw(Adafruit_SSD1306& display) {
    if (get_paused()) return;

    for (int i = 0; i < length; i++)
        display.drawPixel(posX[i], posY[i], SSD1306_WHITE);
    display.drawPixel(dotX, dotY, SSD1306_WHITE);

    if ((get_paused() || get_auto()) && CTRL)
        draw_text(display, String("Press ") + String(CTRL->pause_button) + String(" to start"));
}

void Snake::check_input() {
    if (!CTRL) return;
    CTRL->update();

    if (CTRL->pause_button_pressed())
        set_paused(!get_paused());

    if (!(get_paused() || get_auto()))
        set_direction(CTRL->get_direction());
}

//////////////////////////
// SNAKE PRIVATE FUNCTIONS
//////////////////////////

void Snake::auto_dir() {
    byte dir = get_direction();
    if (dir % 2 == 0 && (dotX == posX[0] || dir != 2 * (dotX < posX[0]))) {
        if (dotY == posY[0]) {
            dir = 1 + 2 * random(2);
        } else {
            dir = 1 + 2 * (dotY <= posY[0]);
        }
    } else if (dir % 2 == 1 && (dotY == posY[0] || dir != 1 + 2 * (dotY < posY[0]))) {
        if (dotX == posX[0]) {
            dir = 2 * random(2);
        } else {
            dir = 2 * (dotX <= posX[0]);
        }
    }
    set_direction(dir);
}

void Snake::check_dot() {
    if (posX[0] == dotX && posY[0] == dotY) {
        if (get_grow() && length < SNAKE_MAX_LENGTH) length++;
        random_dot();
    }
}

void Snake::random_pos() {
    posX[0] = random(OLED_SW);
    posY[0] = random(OLED_SH);
    set_direction(random(4));
}

void Snake::random_dot() {
    do {
        dotX = random(OLED_SW);
        dotY = random(OLED_SH);
    } while (dotX == posX[0] && dotY == posY[0]);
}

void Snake::random_dir() {
    byte dir = get_direction(), newdir = random(4);
    while ((newdir != dir) && ((newdir % 2) == (dir % 2))) newdir = random(4);
    set_direction(newdir);
}

void Snake::draw_text(Adafruit_SSD1306& display, String s) {
    int16_t cx, cy;
    uint16_t bw, bh;

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.getTextBounds(s, 0, 0, &cx, &cy, &bw, &bh);
    cx = (OLED_SW - bw) / 2;
    cy = (OLED_SH - bh) / 2;
    display.setCursor(cx, cy);
    display.println(s);

}

byte Snake::set_bit(byte n, byte pos, byte val) {
    if (val)
        return n | (1 << (pos-1));
    return n & ~(1 << (pos-1));
}

byte Snake::get_bit(byte n, byte pos) {
    return (n & (1 << (pos-1))) > 0;
}

/////////////////////////////////
// SNAKE PUBLIC GET/SET FUNCTIONS
/////////////////////////////////

void Snake::set_direction(byte d) {
    d = d % 4; // just to be sure
    state = set_bit(state, SNAKE_DIR_BIT + 1, d / 2);
    state = set_bit(state, SNAKE_DIR_BIT, d % 2);
}
void Snake::set_paused(bool p)   { state = set_bit(state, SNAKE_PAUSE_BIT, p); }
void Snake::set_auto(bool a)     { state = set_bit(state, SNAKE_AUTO_BIT,  a); }
void Snake::set_grow(bool g)     { state = set_bit(state, SNAKE_GROW_BIT,  g); }
void Snake::set_draw(bool d)     { state = set_bit(state, SNAKE_DRAW_BIT,  d); }
void Snake::set_length(byte len) { length = len;                               }
void Snake::set_speed(byte sp)   { speed  = sp;                                }

byte Snake::get_direction()      { return (state >> (SNAKE_DIR_BIT - 1)) % 4;  }
bool Snake::get_paused()         { return get_bit(state, SNAKE_PAUSE_BIT);     }
bool Snake::get_auto()           { return get_bit(state, SNAKE_AUTO_BIT );     }
bool Snake::get_grow()           { return get_bit(state, SNAKE_GROW_BIT );     }
bool Snake::get_draw()           { return get_bit(state, SNAKE_DRAW_BIT );     }
byte Snake::get_length()         { return length;                              }
byte Snake::get_speed()          { return speed;                               }
