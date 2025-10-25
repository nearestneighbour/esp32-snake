#ifndef CTRL_HPP
#define CTRL_HPP

struct Controller {
    const char pause_button;
    enum DIR { UP, DOWN, LEFT, RIGHT };

    Controller(char);
    virtual void update() = 0;
    virtual DIR get_direction();
    virtual bool pause_button_pressed();
};

struct Keyboard : public Controller {
    Keyboard();

    void update() override;
    DIR get_direction() override;
    bool pause_button_pressed() override;
};

#endif
