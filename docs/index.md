---
layout: default
title: CHDBOT
subtitle: A differential-drive robot that demonstrated person following using 2D LiDAR and cascaded PI control.
repository_url: "https://github.com/BrianR312/ME5305_MECHA02"
---

## The Project: Bringing Sensing and Motion Together

The group demonstrated person following by combining 2D LiDAR data with cascaded PI control on a compact mobile robot. A custom STM32-based controller interfaces with the sensors and motor driver, while the chassis carries the battery, electronics, wheels, and LiDAR.

![Conceptual subsystem connections between the STM32 controller, battery, sensors, and motor drive](assets/system.svg)

## Design and Implementation

### Motion and Feedback

Two driven wheels allow differential motion. Encoder counts are converted to wheel travel; the supplied motor task uses a 70 mm wheel diameter and 1,437 counts per revolution as its configured assumptions. The task includes proportional–integral control and limits on its output.

### Following Control

The demonstrated robot used cascaded PI control with LiDAR data to follow a person. The inputs, outputs, rates, and tuning of each control loop still need to be confirmed against the demonstrated firmware.

### Sensor Interfaces

The source includes a BNO055 driver using I²C and an RPLIDAR driver using UART and DMA. An observer module is present for combining system information; its operation on the demonstrated system needs confirmation.

### Firmware Organization

Device drivers provide hardware operations, motor tasks implement control, and the application loop coordinates startup and calls. This separation makes individual subsystems easier to test.


## Testing and Demonstration

The group reports a successful person-following demonstration using 2D LiDAR and cascaded PI control. Add the test setup, conditions, observed behavior, and limitations here, along with a labeled video explaining what to watch for.


## Making the Work Reproducible

Publish the complete tested firmware project and hardware design, then document tool versions, wiring, startup, measurements, and demonstrated integration. Add photos, plots, and video evidence before submitting the project.
