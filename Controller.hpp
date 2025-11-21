#ifndef CTRL_HPP
#define CTRL_HPP

struct Controller {
    const char pause_button;
    enum Direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };

    Controller(char);
    virtual void update() = 0;
    virtual Direction get_direction();
    virtual bool pause_button_pressed();

protected:
    Direction DIR;
    bool pb_pressed = false;
};

struct Keyboard : public Controller {
    Keyboard();
    void update() override;
};

#endif
