#!/usr/bin/env python3
"""Read the STM32 system bootloader device ID using AN3155. No erase, write or option-byte commands."""
import argparse
import contextlib
import os
import sys
import time


def identify(write, read):
    def take(n):
        data = bytearray()
        while len(data) < n:
            chunk = read(n - len(data))
            if not chunk:
                raise ValueError("Timed out. Check TP1, TP7 and BOOT/RESET, then re-enter ROM.")
            data.extend(chunk)
        return bytes(data)

    def ack():
        got = take(1)
        if got != b'\x79':
            raise ValueError("Expected ACK, received 0x%02X. Reset into ROM and retry." % got[0])

    write(b'\x7f')
    ack()
    write(b'\x02\xfd')
    ack()
    length = take(1)[0] + 1
    if length != 2:
        raise ValueError("Unexpected product ID length %d" % length)
    pid = int.from_bytes(take(length), "big")
    ack()
    return pid


@contextlib.contextmanager
def port_io(path):
    if os.name != 'posix':
        import serial  # Windows only, pip install pyserial
        with serial.Serial(path, 115200, bytesize=8, parity='E', stopbits=1,
                           timeout=1.2, write_timeout=1.2) as port:
            time.sleep(0.15)
            port.reset_input_buffer()
            yield port.write, port.read
        return
    import termios as t
    if not path.startswith('/dev/'):
        raise ValueError("Specify the USB serial device in /dev/.")
    fd = os.open(path, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    try:
        old = t.tcgetattr(fd)
        opts = t.tcgetattr(fd)
        opts[0] = opts[1] = opts[3] = 0
        opts[2] = t.CS8 | t.CLOCAL | t.CREAD | t.PARENB
        opts[4] = opts[5] = t.B115200
        opts[6][t.VTIME] = 12
        opts[6][t.VMIN] = 0
        t.tcsetattr(fd, t.TCSANOW, opts)
        try:
            os.set_blocking(fd, True)
            time.sleep(0.15)
            t.tcflush(fd, t.TCIFLUSH)
            def send(data):
                if os.write(fd, data) != len(data):
                    raise OSError("Partial serial write")
            yield send, lambda count: os.read(fd, count)
        finally:
            t.tcsetattr(fd, t.TCSANOW, old)
    finally:
        os.close(fd)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('port', help='Serial port of this board, for example /dev/cu.SLAB_USBtoUART or COM6')
    args = parser.parse_args()
    try:
        with port_io(args.port) as (send, receive):
            pid = identify(send, receive)
    except (OSError, ValueError, ImportError) as e:
        print(str(e), file=sys.stderr)
        return 1
    print("ROM product ID 0x%03X" % pid)
    if pid != 0x453:
        print("Unexpected family. Check the device marking and selected port.", file=sys.stderr)
        return 2
    print("Expected STM32C031 family response. No flash was changed.")
    print("Re-enter ROM before connecting in STM32CubeProgrammer.")
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
