#include "Controller.hpp"

Controller::Controller(char pb) : pause_button(pb) {}

Keyboard::Keyboard() : Controller('X') {}

void Keyboard::update() {
    // check serial input
    // alternatively: function caller provides serial input?
    return;
}

Keyboard::DIR Keyboard::get_direction() {
    return UP;
}

bool Keyboard::pause_button_pressed() {
    return false;
}
