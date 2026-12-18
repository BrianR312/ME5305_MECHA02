# ME5305_MECHA02 
# CHDBot: LiDAR Navigation Robot

## Contributors
* Brian Ribbe
* Ben Backlin
* Hobbs Hegedus
  
**Portfolio project page:** [Open the project page](docs/index.html)

## Project Overview
CHDBot is a differential-drive mobile robot designed to follow a person using onboard sensing and control. Built on a Pololu ROMI chassis, the robot combines a custom STM32-based control board with a 2D LiDAR, wheel encoders, and a BNO055 inertial measurement unit. The robot features working state estimation using a custom observer based on chassis kinematics and odometry as well as cascade proportional-integral (PI) control for motor commands. The project combines custom electronics, embedded firmware, sensor integration, and closed-loop motor control in a single mobile platform.

Further details, including videos of our demo and reflection on the project, can be found in the link above in the portfolio project page.

## Repository Contents



## Hardware

The project uses the following major components:

- STM32G431C6 microcontroller
- RPLIDAR C1 LiDAR
- BNO055 IMU
- DRV8411 motor driver
- Two DC gearmotors with wheel encoders
- Differential-drive robot chassis
- Custom PCB with integrated power distribution

## Firmware Build and Flash



1. Add the complete firmware used for the demonstration.
2. Add the final schematic, PCB design, and relevant fabrication files.
3. Confirm the PCB revision and document the tested build, flash, and startup procedures.
4. Add photos, measurements, and demonstration videos to the portfolio.
5. Replace the portfolio link at the top of this README with the published project-page URL.
6. Confirm that the portfolio links back to this repository.
