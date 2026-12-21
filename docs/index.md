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

A core part of this project was designing a custom PCB in Autodesk Fusion. This led to the creation of a four-layer PCB, manufactured by JLCPCB. This was the final design we created for our power distribution section of the board. 

![Schematic Sheet 2]({{ '/assets/ME5305_lab5_Sheet2.png' | relative_url }})

### Power Distribution
To power our robot, we used a 2S LiPo battery with a nominal voltage of 7.4 V, connected through an XT30 connector. Since our components required either 5 V or 3.3 V, we implemented two stages of voltage regulation. A TPS566242 buck converter stepped the battery voltage down to 5 V, which supplied our motor driver, encoders, and LiDAR. An LD1117 low-dropout regulator (LDO) further reduced the voltage to 3.3 V for our MCU and IMU.
We added a P-channel MOSFET for reverse-polarity protection, along with input and output capacitors to reduce voltage fluctuations. We also included a power LED to indicate when our 3.3 V rail was powered visually.

### Microcontroller
For our MCU, we selected the STM32G431RBT6 due to its available timers, communication peripherals, and GPIO pins. We added 100 nF bypass capacitors near the supply pins to reduce high-frequency noise, along with larger capacitors to handle changes in current demand.
We also included reset and boot buttons, an ST-Link header for programming and debugging, and a Micro-USB connector for serial communication. We also included an ESD protection IC to protect the USB data lines from electrostatic discharge.

### Motor Driver and Encoders
To independently control both DC motors, we selected the DRV8411 dual H-bridge motor driver. This allowed us to control each motor's direction and speed through PWM signals supplied by the MCU.
We included 100 nF and 10 µF bypass capacitors to reduce voltage fluctuations caused by motor switching.
Each motor's quadrature encoder was supplied with 5 V and connected to an MCU timer to determine wheel velocity and direction for closed-loop control.
### LiDAR
Our RPLIDAR C1 required a 5 V supply and communicated with the MCU through UART. We included a five-pin connector to accommodate the supplied LiDAR cable, utilizing four of the five pins for power, ground, transmit, and receive. To provide the LiDAR with an unobstructed 360-degree line of sight, we added a second story to our Romi chassis.
IMU
For orientation feedback, we selected the BNO055 IMU, which combines an accelerometer, gyroscope, and magnetometer. The IMU was supplied with 3.3 V and communicated with the MCU through I²C. We included 4.7 kΩ pull-up resistors on both communication lines, along with the recommended bypass capacitors. We utilized the internal oscillator, eliminating the need for an external crystal.

With those requirements outlined, here is what the rest of the board looked like both schematically and in the PCB layout. 

![Schematic Sheet 1]({{ '/assets/ME5305_lab5_Sheet1.png' | relative_url }})

### PCB Layout
![PCB Layout]({{ '/assets/ME5305_PCB.png' | relative_url }})

### Test Points
To simplify PCB bring-up and troubleshooting, we added four test points for the battery input, 5 V, 3.3 V, and ground. This let us independently verify each voltage rail with a multimeter before testing individual subsystems.

### Design Challenges and Improvements
During PCB bring-up, we encountered a mix-up with our LDO, which caused the 3.3 V rail to output approximately 4 V. To continue testing, we isolated the voltage rails and supplied them independently using benchtop power supplies.
Additionally, we initially oriented our XT30 connector backward due to an incorrect online library download. This required us to desolder the four pins and mount it on the underside of the board, highlighting the importance of verifying connector footprints and polarity before manufacturing.
One of our biggest oversights was not including enough accessible ground, 3.3 V, and 5 V headers. This made connecting additional components and troubleshooting significantly more difficult. In a future revision, we would include additional power headers and removable jumpers between voltage regulation stages to simplify testing and subsystem isolation.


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

For improved control, we allowed for independent velocity control of each motor. Small differences in motor performance and mechanical resistance can cause the robot to drift, even when identical PWM signals are supplied to both motors. To compensate for these differences, we implemented closed-loop proportional-integral velocity controllers using feedback from the quadrature encoders. The control effort equation is as follows:
$$
u(t) = K_p e(t) + K_i \int_{0}^{t} e(\tau)\, d\tau
$$
Where t is time, tau is the closed-loop time constant, Kp is the proportional gain, and Ki is the integral gain. Kp and Ki are the only two variables we manually set within our main file. 

To determine suitable values for Kp and Ki, we created a Python script, motor_step_response_tau.py. While connected to the board, we used VS Code to run the Python script and send a start command to the STM32 via USB serial communication. This caused one motor to run at a commanded velocity of 500 mm/s while the script recorded the reference velocity, measured velocity, and PWM duty cycle. The collected data was then exported as a CSV file and automatically plotted. This produced a visualization of the motor step response and provided an estimate of the closed-loop time constant using the 63.2% response method. 
 
Before refining the values, we tested Kp = 0.1 and Kp = 0.2. The following graph was produced:

![First Closed Loop Motor Step Response]({{ '/assets/Kp 0.1 KI 0.2.png' | relative_url }})

As shown above, the motor initially responded to the step input but was relatively slow to approach the commanded velocity. After about two seconds of operation, the motor had reached only 420 mm/s, approximately 84% of the reference velocity. After several iterations of trial and error, we settled on Kp=0.4 and Ki=0.8 to improve responsiveness while minimizing overshoot. 

![Final Motor Step Response]({{ '/assets/0.4 0.8.png' | relative_url }})

Although minor fluctuations remained in the measured velocity and PWM duty cycle, the improved response allowed the robot to react more quickly to changes in commanded velocity.

** FOR BRIAN **
other stuff
## Reflection and Future Improvement

It is essential to keep in mind how humans may interact with the board to troubleshoot and monitor components. Too often, we couldn't easily tap into our board to figure out what had gone wrong. Adding the test points helped us diagnose the problems with the power distribution circuit, but adding test points for the motor or encoder channels would have made it much easier to develop our firmware and troubleshoot hardware issues. Also, the layout of our board could have been optimized to better fit with the hardware around it. We should have taken more care to place the pin headers to allow for easier access and prevent any interference with the mechanical systems. 

Although there were many things we wish we would have added, there are just as many that we were thankful that we spent the time to add. For example, the reverse polarity protection saved us when the XT30 library we added had the polarity reversed accidentally making us switch the ground and power inputs from the battery into our circuit. Thankfully, when nothing worked we were able to diagnose what had gone wrong and resolder our XT30 plug on the other side of the board to fix the polarity. Another thing we added that was helpful was the extra GPIO pin headers that we allocated in case we needed extra peripheral devices. This let us add a start and stop button to run our code, which is something that we overlooked in our board design. However, we did not have the foresight to add extra ground and power pins along with the GPIO.


