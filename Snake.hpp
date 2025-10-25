#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <Adafruit_SSD1306.h>

#include "Controller.hpp"

#define SNAKE_MAX_LENGTH    50
#define SNAKE_AUTO_LENGTH  25

#define SNAKE_DIR_BIT        7
#define SNAKE_PAUSE_BIT      6
#define SNAKE_AUTO_BIT       5
#define SNAKE_GROW_BIT       4
#define SNAKE_DRAW_BIT       3

class Snake {
    Controller* CTRL = NULL;

    byte posX[SNAKE_MAX_LENGTH], posY[SNAKE_MAX_LENGTH], dotX, dotY;
    byte length = 1, speed = 1, state = 0;

    void check_input();
    void auto_dir();
    void check_dot();
    void random_pos();
    void random_dot();
    void random_dir();
    void draw_text(Adafruit_SSD1306&, String);

    byte set_bit(byte, byte, byte);
    byte get_bit(byte, byte);

public:
    Snake(Controller*, bool = false);
    void start();
    void screensaver();
    void update();
    void draw(Adafruit_SSD1306&);

    void set_direction(byte);
    void set_paused(bool);
    void set_auto(bool);
    void set_grow(bool);
    void set_draw(bool);
    void set_length(byte);
    void set_speed(byte);

    byte get_direction();
    bool get_paused();
    bool get_auto();
    bool get_grow();
    bool get_draw();
    byte get_length();
    byte get_speed();
};

#endif
