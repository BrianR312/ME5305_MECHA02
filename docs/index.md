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

<video controls width="100%">
  <source src="{{ '/assets/videos/person_follow_demo.mp4' | relative_url }}" type="video/quicktime">
  Your browser does not support video playback.
</video>

## Hardware and Electronics

Our robot was built around a Pololu ROMI chassis with two independently controlled DC gearmotors. This differential-drive configuration allows the robot to move forward, backward, and turn by varying the relative speeds of its wheels. A custom PCB integrates an STM32G431 microcontroller, DRV8411 motor driver, BNO055 inertial measurement unit (IMU), and power distribution circuitry supplied by a 2S LiPo battery.

Our following system is possible because of the RPLIDAR C1. To provide space and a proper line of sight, we purchased a Romi extension plate, which allowed us to mount an elevated platform above the board via standoffs. Behind the PCB, at the end of the lower plate, we had our power source: the 2S LiPo battery, housed in its own 3D-printed enclosure. Unfortunately, we placed the board's XT30 port on the opposite end of the PCB, so we had to use extra XT30 headers and wires to create an extended cable to power the board. 

The Romi chassis utilizes two 120:1 geared DC motors with a nominal operating voltage of 4.5 V. We chose to supply the motor driver with 5 V to increase available speed and torque while simplifying power distribution. In the future, we may overvolt the motors higher to 7V since Pololu specifies this is an allowed rating and it gives us greater speed. In hindsight, we would have considered supplying the motor driver directly from the 2S LiPo battery, bypassing the 5 V regulator and allowing greater control over the available motor voltage through PWM. However, direct connection would require appropriate duty-cycle limits and thermal validation. 

Our following system is possible because of the RPLIDAR C1. To provide space and a proper line of sight, we purchased a Romi extension plate, which allowed us to mount an elevated platform above the board via standoffs. Behind the PCB, at the end of the lower plate, we had our power source: the 2S LiPo battery, housed in its own 3D-printed enclosure. Unfortunately, we placed the board's XT30 port on the opposite end of the PCB, so we had to create an XT30 extender cable to safely house the battery in the holder. 

The Romi chassis utilizes two 120:1 geared DC motors with a nominal operating voltage of 4.5V. We chose to supply the motor driver with 5 V to increase available speed and torque while simplifying power distribution. In the future, we may even allow 6V, since Pololu specifies this is an allowed rating and it gives us greater speed. In hindsight, we would have considered supplying the motor driver directly from the 2S LiPo battery, bypassing the 5 V regulator and allowing greater control over the available motor voltage through PWM. However, direct connection would require appropriate duty-cycle limits and thermal validation. 

To summarize our systems, here is a high level circuit diagram outlining how our systems connect. 
![Custom PCB Circuit Diagram]({{ '/assets/circuit (1).png' | relative_url }})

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

### Software Architecture

The robot’s software is organized into hardware drivers and higher-level behaviors. The hardware drivers provide interfaces to components such as the motors, encoders, IMU, and LiDAR. By placing hardware-specific operations in separate modules, the higher-level code can request actions or sensor measurements without needing to manage the details of each peripheral directly. This modular structure also makes individual components easier to test and modify.

Our main file uses a cooperative multitasking approach where functions are called from the main program loop and return control when their work is complete. Each task is responsible for checking when it needs to run rather than relying on an operating system to schedule it. This significantly simplified our scope of software development, but it also required special consideration when assigning task frequencies. For instance, our motor control function uses the system tick to update roughly every 5 ms. Many of our other functions, especially those related to navigation, operated under the assumption that the motors had ample time to respond to requests for a change in wheel velocity. This creates a hierarchy of update rates where tasks that decide high-level behavior are intentionally slowed down to allow low-level tasks to achieve the requested motion. 

To communicate changes between tasks, shared structures are defined in shares_and_queues.h. The Shares structure contains values such as the left and right wheel speed references, controller gains, motor outputs, and encoder positions. The Flags structure contains status indicators that can be used to signal events or coordinate operations between functions. These structures are passed to functions by pointer, allowing multiple parts of the program to access the same data. 

### Cascade Control

1. **Distance control:** The measured LiDAR distance is used to calculate the distance error between the robot and the target. A proportional controller uses this error to adjust the robot’s forward velocity command, `ctrl_speed`. As the target moves farther away, the commanded forward speed increases.

2. **Steering control:** The target angle is used as the steering error where 0 degrees is directly in front of the robot. A proportional-integral (PI) controller calculates a steering correction based on this error and its accumulated value. The correction is added to the left wheel’s velocity reference and subtracted from the right wheel’s reference, allowing the robot to turn toward the target. If the target is at a large angle, the robot stops its forward motion and turns in place to face it before moving forward again.

3. **Motor control:** The left and right velocity references are calculated based on the distance and steering control changes, then passed to the motor control task. A PI controller compares each requested velocity with the velocity measured by its encoder. The controller then adjusts the motor duty cycle to reduce the error. The motor controllers update more frequently than the person-following logic, giving them multiple iterations to respond to each new command.

![Person-following cascade control diagram]({{ '/assets/cascade_control.png' | relative_url }})

### Person-Following

The person-following behavior uses LiDAR measurements to determine the distance and direction of a person relative to the robot. The task_lidar function processes scan points within a selected field of view - in our case 90 degrees - in front of the robot. Limiting the FOV focuses the behavior on objects in the robot’s forward path and reduces interference from measurements to the sides or behind it. The task then provides a distance and angle that describe the target’s position relative to the robot.

The distance and angle are used to control the robot’s motion. The distance determines whether the robot should move forward to follow the person or stop when it is close enough. The angle indicates whether the person is to the left or right of the robot’s forward direction and is used to determine our heading error. The robot can then adjust the left and right wheel velocity references to turn toward the person while moving. As new LiDAR measurements are received, these references can be updated so the robot continues to follow changes in the person’s position.

![Person-following cascade control diagram]({{ '/assets/lidar_fov_90_transparent.png' | relative_url }})

### LiDAR Interface

Because the LiDAR runs continuously and independently of the MCU, we could not interact with it using cooperative multitasking. Instead, we used UART and circular direct memory access (DMA) to receive scan data continuously. DMA writes incoming bytes into a 4096-byte buffer and wraps back to the beginning when it reaches the end, allowing data collection to continue without the MCU handling every byte individually. The LiDAR driver tracks its own read position and processes new bytes as they become available. These bytes are placed into a smaller rolling buffer, where the driver checks for valid five-byte scan points and extracts each point’s distance, angle, quality, and new-scan indicator. The program must read the data quickly enough to prevent unread bytes from being overwritten when the DMA buffer wraps around, but requires less complexity than reading each byte as it comes in.

## Testing

** FOR HOBBS **
Write abt motor parameterization 
Include plots

** FOR BRIAN **
other stuff
## Reflection and Future Improvement

** FOR BEN AND HOBBS **
add whatever insight you want, I'll add mine at the end too

