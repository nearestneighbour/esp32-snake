#ifndef SNAKE_HPP
#define SNAKE_HPP

#include <Adafruit_SSD1306.h>

#define SNAKE_MAX_LENGTH    50
#define SNAKE_SCRSV_LENGTH  25

#define SNAKE_DIR_BIT        7
#define SNAKE_PAUSE_BIT      6
#define SNAKE_AUTO_BIT       5
#define SNAKE_GROW_BIT       4
#define SNAKE_DRAW_BIT       3

class Snake {
    byte posX[SNAKE_MAX_LENGTH], posY[SNAKE_MAX_LENGTH], dotX, dotY;
    byte length = 1, speed = 1, state = 0;
    void auto_dir();
    void check_dot();
    void random_pos();
    void random_dot();
    void random_dir();

public:
    enum Mode { OFF, SCREENSAVER, GAME };

    void start(Mode);
    void move();
    void draw(Adafruit_SSD1306&);

    void set_direction(byte);
    byte get_direction();

    void set_paused(bool);
    bool get_paused();

    void set_auto(bool);
    bool get_auto();

    void set_grow(bool);
    bool get_grow();

    void set_draw(bool);
    bool get_draw();

    void set_length(byte);
    byte get_length();

    void set_speed(byte);
    byte get_speed();
};

#endif
