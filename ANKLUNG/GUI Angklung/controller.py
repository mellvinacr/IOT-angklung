import pyfirmata
import time
import os

# Function to get the COM port from file or prompt if needed
def get_comport():
    if os.path.exists("com_port.txt"):
        with open("com_port.txt", "r") as file:
            comport = file.read().strip()
            if comport:
                return comport
            else:
                print("COM port file is empty.")
    return comport

# Initialize the board
comport = get_comport()
print("Port used :", comport)
board = pyfirmata.ArduinoMega(comport)

# Define motor pins in a dictionary for easier management
motors = {
    "do": {
        "pwm": board.get_pin('d:4:p'),
        "d1": board.get_pin('d:36:o'),
        "d2": board.get_pin('d:37:o'),
    },
    "re": {
        "pwm": board.get_pin('d:5:p'),
        "d1": board.get_pin('d:34:o'),
        "d2": board.get_pin('d:35:o'),
    },
    "mi": {
        "pwm": board.get_pin('d:6:p'),
        "d1": board.get_pin('d:30:o'),
        "d2": board.get_pin('d:31:o'),
    },
    "fa": {
        "pwm": board.get_pin('d:7:p'),
        "d1": board.get_pin('d:32:o'),
        "d2": board.get_pin('d:33:o'),
    },
    "sol": {
        "pwm": board.get_pin('d:8:p'),
        "d1": board.get_pin('d:26:o'),
        "d2": board.get_pin('d:27:o'),
    },
    "la": {
        "pwm": board.get_pin('d:9:p'),
        "d1": board.get_pin('d:28:o'),
        "d2": board.get_pin('d:29:o'),
    },
    "si": {
        "pwm": board.get_pin('d:10:p'),
        "d1": board.get_pin('d:22:o'),
        "d2": board.get_pin('d:23:o'),
    },
    "do_": {
        "pwm": board.get_pin('d:11:p'),
        "d1": board.get_pin('d:24:o'),
        "d2": board.get_pin('d:25:o'),
    },
}

def setup_motors():
    print("Setup pin Arduino")
    for motor in motors.values():
        print(motor['pwm'])
        motor['pwm'].write(1)
        motor['d1'].write(1)
        motor['d2'].write(0)
        time.sleep(1)  # 1 second for setup
        motor['pwm'].write(0)

def activate_motor(motor_name, duration):
    motor = motors[motor_name]
    print("activate")
    print(motor['pwm'])
    motor['pwm'].write(1.0)
    motor['d1'].write(1)
    motor['d2'].write(0)
    # time.sleep(duration)

def deactivate_motor(motor_name):
    motor = motors[motor_name]
    motor['pwm'].write(0)
    # motor['d1'].write(0)
    # motor['d2'].write(0)

def nada(msg):
    if msg in motors:
        print(msg)
        deactivate_motor("do")
        deactivate_motor("re")
        deactivate_motor("mi")
        deactivate_motor("fa")
        deactivate_motor("sol")
        deactivate_motor("la")
        deactivate_motor("si")
        deactivate_motor("do_")
        activate_motor(msg, 1)  # Activate the specified motor for 1000 ms

    elif msg == "none":
        for motor in motors.keys():
            deactivate_motor(motor)
