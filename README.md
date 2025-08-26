Más información del proyecto [aquí](https://docs.google.com/document/d/1RhPwwrPR9fYNwpkePObZ0GE_ChwoT4FpPao_kGcwXvA/edit?usp=sharing).

# Robotic Face (Cara Robótica)

Animatronic robotic face capable of imitating emotions and tracking human faces with eyes and neck movements.  
Originally developed for the course “Taller de Introducción a la Computación” (2021) at Facultad de Ingeniería, Universidad de la República (Uruguay).  
Extended in 2024 with ROS Noetic integration, PID controllers, and automatic blinking.

## Features
- Eye movements: iris and eyelids
- Neck movements: horizontal and vertical
- Eyebrow control
- Coordinated facial expressions
- Face detection and tracking using [`face_recognition`](https://github.com/ageitgey/face_recognition)
- ROS nodes for camera input, face detection, and motor commands
- Automatic blinking

## Hardware
- Arduino Mega
- Servo MG996R ×3
- Micro servo SG90 ×6
- Micro servo MG90S ×2
- Protoshield
- 3D printed animatronic face (model by James Bruton)

## Software
- ROS Noetic
- `rosserial_arduino` for Arduino ↔ ROS communication
- Arduino code in `programa_ros_2024/`
- ROS workspace in `cara_workspace/`
