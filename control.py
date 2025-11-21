import serial
from pynput import keyboard

ser = serial.Serial('/dev/ttyUSB0', 115200)

keys = {
    keyboard.Key.up:    0,
    keyboard.Key.down:  1,
    keyboard.Key.left:  2,
    keyboard.Key.right: 3,
    keyboard.KeyCode.from_char('x'): 4,
}

pressed = {k: False for k in keys}

def loop():
    with keyboard.Events() as events:
        for ev in events:
            if ev.key == keyboard.Key.esc:
                return

            if type(ev) == keyboard.Events.Release and ev.key in keys:
                pressed[ev.key] = False
            if type(ev) != keyboard.Events.Press:
                continue

            for k in keys:
                if (ev.key == k):
                    if (pressed[k]):
                        break
                    pressed[k] = True

                    ser.write(keys[k].to_bytes(1, 'big'))
                    break

if __name__ == "__main__":
    # check ser status
    while loop():
        pass
