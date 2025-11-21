#include "Arduino.h"

#include "Controller.hpp"

Controller::Controller(char pb) : pause_button(pb) {}

Controller::Direction Controller::get_direction() {
    return DIR;
}

bool Controller::pause_button_pressed() {
    return pb_pressed ? (pb_pressed = false, true) : false;
}

Keyboard::Keyboard() : Controller('X') {}

void Keyboard::update() {
    // alternatively: function caller provides serial input?
    int rcv = Serial.read();
    if (rcv < 0) return;
    if (rcv < 4) { DIR = static_cast<Direction>(rcv); return; }
    pb_pressed = (rcv == 5);
}
