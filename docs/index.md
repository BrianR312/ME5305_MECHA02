---
layout: default
title: CHDBot
subtitle: A differential-drive robot with person following capability using 2D LiDAR and cascaded PI control.
repository_url: "https://github.com/BrianR312/ME5305_MECHA02"
---

## Project Overview

CHDBot is a differential-drive mobile robot designed to follow a person using onboard sensing and control. Built on a Pololu ROMI chassis, the robot combines a custom STM32-based control board with a 2D LiDAR, wheel encoders, and a BNO055 inertial measurement unit. The robot features working state estimation using a custom observer based on chassis kinematics and odometry as well as cascade proportional-integral (PI) control for motor commands. The project combines custom electronics, embedded firmware, sensor integration, and closed-loop motor control in a single mobile platform.

For information on how to use our code, see the GitHub repository linked above.

## Person Following Demo

** FOR BEN **
add your vid

## Hardware and Electronics

Our robot was built around a Pololu ROMI chassis with two independently controlled DC gearmotors. This differential-drive configuration allows the robot to move forward, backward, and turn by varying the relative speeds of its wheels. A custom PCB integrates an STM32G431 microcontroller, DRV8411 motor driver, BNO055 inertial measurement unit (IMU), and power distribution circuitry supplied by a 2S LiPo battery.

** FOR HOBBS AND BEN ** 
Discuss:
custom hardware (LiPo battery holder, XT-30 extension cable, etc.)
LiDAR line of sight (reason for 2nd story on ROMI)
overvolting DC motors (spec'd for 4.5V, we gave 5V. Can mention how it was still pretty slow and we should have fed them direct from 2S)
wiring diagram

### PCB Design and Challenges

** FOR HOBBS AND BEN **
Discuss:
each subsystem and their requirements (motor driver, lidar, IMU, etc.)
mention bypass capacitors, shunt resistors, and any other special components
test points
LDO mix up
backwards xt-30
Not enough GND/3v3/5V headers

Talk about board bringup and how we overcame the LDO mix up - testing each component for resistance to validate it and then running off 2 PSUs when LDO removed

** FOR BRIAN **
Power distribution
Include hand calcs

## Software and Control

** FOR BRIAN **
Everything

## Testing

** FOR BRIAN **

## Reflection and Future Improvement

** FOR BEN AND HOBBS **
add whatever insight you want, I'll add mine at the end too

