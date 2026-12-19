"""
motor_step-response.py

Sends a start command to the STM32, receives motor step-response
data over USB serial, saves it to a CSV file, and plots the results.
"""

import csv

import matplotlib.pyplot as plt
import serial


COM_PORT = "COM6"

# Baud rate is typically not significant for native USB CDC
BAUD_RATE = 115200

# The CSV file will be saved in the directory where you run the script
CSV_FILE = "motor_step_response.csv"


def main():
    time_ms = []
    reference_speed = []
    measured_speed = []
    duty = []

    print(f"Opening {COM_PORT}...")

    try:
        with serial.Serial(COM_PORT, BAUD_RATE, timeout=1) as connection:
            print("Connected to the STM32.")

            input("Lift the wheel, then press Enter to start the test...")

            # Start the motor test
            connection.write(b"G")
            connection.flush()

            print("Start command sent. Waiting for motor data...")

            while True:
                line = connection.readline().decode(
                    "utf-8", errors="replace"
                ).strip()

                # No data arrived during this read
                if not line:
                    continue

                # STM32 sends END after the final sample
                if line == "END":
                    print("Data collection complete.")
                    break

                # Expected format:
                # time_ms, reference_mm_s * 100, speed_mm_s * 100, duty
                parts = line.split(",")

                if len(parts) != 4:
                    print(f"Skipping unexpected line: {line}")
                    continue

                try:
                    sample_time = int(parts[0])

                    # Convert the scaled integers back to mm/s
                    sample_reference = int(parts[1]) / 100.0
                    sample_speed = int(parts[2]) / 100.0

                    sample_duty = int(parts[3])

                except ValueError:
                    print(f"Skipping invalid line: {line}")
                    continue

                time_ms.append(sample_time)
                reference_speed.append(sample_reference)
                measured_speed.append(sample_speed)
                duty.append(sample_duty)

                print(
                    f"{sample_time:4d} ms | "
                    f"Reference: {sample_reference:7.2f} mm/s | "
                    f"Speed: {sample_speed:7.2f} mm/s | "
                    f"Duty: {sample_duty:4d}%"
                )

    except serial.SerialException as error:
        print(f"Serial port error: {error}")
        return

    if not time_ms:
        print("No samples received. Nothing to plot.")
        return

    # Save the data to a CSV file
    with open(CSV_FILE, "w", newline="") as file:
        writer = csv.writer(file)

        writer.writerow([
            "time_ms",
            "reference_mm_s",
            "speed_mm_s",
            "duty_percent"
        ])

        writer.writerows(
            zip(time_ms, reference_speed, measured_speed, duty)
        )

    print(f"Saved {len(time_ms)} samples to {CSV_FILE}")

    # Convert time to seconds for the plot
    time_seconds = [sample / 1000.0 for sample in time_ms]

    fig, (ax_speed, ax_duty) = plt.subplots(
        2,
        1,
        sharex=True,
        figsize=(10, 7)
    )

    # Speed plot
    ax_speed.plot(
        time_seconds,
        reference_speed,
        "--",
        label="Reference speed"
    )

    ax_speed.plot(
        time_seconds,
        measured_speed,
        label="Measured speed"
    )

    ax_speed.set_title("Motor Closed-Loop Step Response")
    ax_speed.set_ylabel("Speed (mm/s)")
    ax_speed.grid(True)
    ax_speed.legend()

    # Duty-cycle plot
    ax_duty.plot(
        time_seconds,
        duty,
        color="tab:orange",
        label="Motor duty"
    )

    ax_duty.set_xlabel("Time (seconds)")
    ax_duty.set_ylabel("Duty cycle (%)")
    ax_duty.grid(True)
    ax_duty.legend()

    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()