# ME5305_MECHA02 CHDBot: LiDAR Navigation Robot

## Contributors
* Brian Ribbe
* Ben Backlin
* Hobbs Hegedus
  
**Portfolio project page:** [Open the project page]([docs/index.html](https://brianr312.github.io/ME5305_MECHA02/))

## Project Overview
CHDBot is a differential-drive mobile robot designed to follow a person using onboard sensing and control. Built on a Pololu ROMI chassis, the robot combines a custom STM32-based control board with a 2D LiDAR, wheel encoders, and a BNO055 inertial measurement unit. The robot features working state estimation using a custom observer based on chassis kinematics and odometry as well as cascade proportional-integral (PI) control for motor commands. The project combines custom electronics, embedded firmware, sensor integration, and closed-loop motor control in a single mobile platform.

Further details, including videos of our demo and reflection on the project, can be found in the link above in the portfolio project page.

## Repository Contents

| File or Folder | Description |
| --- | --- |
| `Core/` | Application source code, header files, and microcontroller startup code. |
| `Drivers/` | STM32 HAL and CMSIS files used to interface with the microcontroller. |
| `Middlewares/` | Libraries supporting USB communication. |
| `Test Files/` | Files used to validate subsystems and paramaterize motors. |
| `USB_Device/` | USB device configuration and application code. |
| `CHDBOT.ioc` | STM32CubeMX pin and peripheral configuration. |
| `.project` | Project information used by STM32CubeIDE. |
| `.cproject` | Compiler settings, include paths, and build configurations. |
| `.mxproject` | STM32CubeMX project-generation information. |
| `STM32G431RBTX_FLASH.ld` | Linker script defining the microcontroller’s memory layout. |
| `CHDBOT Debug.launch` | Saved STM32CubeIDE debug configuration. |

## Hardware

The project uses the following major components:

- STM32G431C6 microcontroller
- RPLIDAR C1 LiDAR
- BNO055 IMU
- DRV8411 motor driver
- Two DC gearmotors with wheel encoders
- Differential-drive robot chassis
- Custom PCB with integrated power distribution
- 2S LiPo battery using an XT-30 connector

## Firmware Build and Flash

### Requirements

- STM32CubeIDE
- STM32CubeMX firmware package
- An ST-LINK programmer and USB cable
- Access to the board’s SWD programming connections
- A complete copy of this repository

The project is configured for an STM32G431RBT6 MCU.

### Build

1. Clone or download this repository and extract it if downloaded as a ZIP.
2. Open STM32CubeIDE.
3. Select File → Import → General → Existing Projects into Workspace.
4. Choose the folder containing `.project` and select the CHDBOT project.
5. Click Finish, then select the project in Project Explorer.
6. Select Project → Build Project.

### Flash

1. Connect the ST-LINK programmer to the board’s SWDIO, SWCLK, and GND connections. Connect the target-voltage reference if required by your programmer.
2. Power the robot’s control board using its intended power supply.
3. Connect the ST-LINK to your computer.
4. In STM32CubeIDE, select the CHDBOT project and click Run → Debug.
6. Click Resume to run the firmware.

For initial testing, support the robot so its wheels can spin freely. Wheels should vary speed based on LiDAR target location.
