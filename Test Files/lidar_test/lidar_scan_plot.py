"""Plot binary LDR1 scans sent by the STM32 over USB CDC.

Install: py -m pip install pyserial matplotlib
Run:     py lidar_scan_plot.py COM5
Close PuTTY before opening the same COM port.
"""
import argparse
import math
import struct
import sys

MAGIC = b'LDR1'
HEADER = struct.Struct('<4sIH')
POINT = struct.Struct('<HH')
MAX_SCAN_POINTS = 700  # Match MAX_SCAN_POINTS in the STM32 code.


class ScanParser:
    def __init__(self):
        self.buffer = bytearray()

    def feed(self, data):
        self.buffer.extend(data)
        scans = []
        while True:
            start = self.buffer.find(MAGIC)
            if start < 0:
                # A partial magic marker might span two reads.
                del self.buffer[:-3]
                break
            if start:
                del self.buffer[:start]
            if len(self.buffer) < HEADER.size:
                break
            _, number, count = HEADER.unpack_from(self.buffer)
            if count > MAX_SCAN_POINTS:
                del self.buffer[0]
                continue
            length = HEADER.size + count * POINT.size
            if len(self.buffer) < length:
                break
            points = list(POINT.iter_unpack(self.buffer[HEADER.size:length]))
            del self.buffer[:length]
            scans.append((number, points))
        return scans


def main():
    parser = argparse.ArgumentParser(description='Display STM32 LiDAR scans')
    parser.add_argument('port', nargs='?', default='COM6', help='USB COM port (default: COM5)')
    parser.add_argument('--range', type=float, default=3.0, dest='map_range', help='map radius in meters (default: 3)')
    args = parser.parse_args()
    if args.map_range <= 0:
        parser.error('--range must be positive')

    try:
        import serial
        import matplotlib.pyplot as plt
        from matplotlib.animation import FuncAnimation
    except ImportError as exc:
        print(f'Missing package: {exc.name}. Install with: py -m pip install pyserial matplotlib', file=sys.stderr)
        return 1

    try:
        ser = serial.Serial(args.port, 115200, timeout=0)
    except serial.SerialException as exc:
        print(f'Cannot open {args.port}: {exc}\nCheck the COM port and close PuTTY.', file=sys.stderr)
        return 1

    scan_parser = ScanParser()
    fig, ax = plt.subplots()
    ax.set_title('Waiting for LiDAR scans...')
    ax.set_xlabel('X (meters)')
    ax.set_ylabel('Y (meters)')
    ax.set_xlim(-args.map_range, args.map_range)
    ax.set_ylim(-args.map_range, args.map_range)
    ax.set_aspect('equal', adjustable='box')
    ax.grid(True)
    ax.plot(0, 0, 'ro', label='LiDAR')
    ax.legend(loc='upper right')
    scatter, = ax.plot([], [], 'k.', markersize=3)

    def update(_frame):
        try:
            data = ser.read(ser.in_waiting)
        except serial.SerialException as exc:
            ax.set_title(f'Serial connection lost: {exc}')
            animation.event_source.stop()
            return (scatter,)
        scans = scan_parser.feed(data)
        if scans:
            number, points = scans[-1]  # Show the newest full scan.
            x, y = [], []
            for angle_q6, distance_q2 in points:
                if distance_q2 == 0 or angle_q6 >= 360 * 64:
                    continue
                angle = math.radians(angle_q6 / 64.0)
                distance = distance_q2 / 4000.0  # quarter-mm to meters
                x.append(distance * math.cos(angle))
                y.append(distance * math.sin(angle))
            scatter.set_data(x, y)
            ax.set_title(f'Scan {number} | {len(points)} points | {len(x)} valid distances')
        return (scatter,)

    animation = FuncAnimation(fig, update, interval=50, cache_frame_data=False)
    try:
        plt.show()
    finally:
        ser.close()
    return 0


if __name__ == '__main__':
    sys.exit(main())
