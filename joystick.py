import pygame
import requests
import time

ESP32_IP = "http://192.168.100.41"

pygame.init()
pygame.joystick.init()

joystick = pygame.joystick.Joystick(0)
joystick.init()
print(f"Control detectado: {joystick.get_name()}")

DEAD_ZONE = 0.18
MAX_VELOCIDAD = 50

posicion1 = 0
posicion2 = 90
posicion3 = 90

while True:
    pygame.event.pump()

    # Gatillo derecho -> servo 1
    gatillo = joystick.get_axis(5)
    posicion1 = int((gatillo + 1) * 60)

    # Joystick derecho horizontal -> servo 2
    joystick_x = joystick.get_axis(2)
    if abs(joystick_x) > DEAD_ZONE:
        velocidad = (joystick_x ** 3) * MAX_VELOCIDAD
        posicion2 = int(posicion2 + velocidad)
        posicion2 = max(0, min(180, posicion2))

    # Joystick izquierdo vertical -> servo 3
    joystick_y = joystick.get_axis(1)
    if abs(joystick_y) > DEAD_ZONE:
        velocidad = (joystick_y ** 3) * MAX_VELOCIDAD
        posicion3 = int(posicion3 + velocidad)
        posicion3 = max(0, min(180, posicion3))

    # Un solo request con todo
    try:
        requests.get(f"{ESP32_IP}/all?v1={posicion1}&v2={posicion2}&v3={posicion3}", timeout=0.1)
    except:
        pass

    time.sleep(0.01)