import struct
import sys
from collections import Counter

input_path = sys.argv[1]
output_path = sys.argv[2]


def read_values(path):
    with open(path, "rb") as file:
        data = file.read()

    if len(data) % 4 != 0:
        raise RuntimeError("file size is not divisible by 4")

    values = []

    for i in range(0, len(data), 4):
        values.append(struct.unpack("<i", data[i:i + 4])[0])

    return values


input_values = read_values(input_path)
output_values = read_values(output_path)

if len(input_values) != len(output_values):
    print("wrong length")
    sys.exit(1)

if output_values != sorted(output_values):
    print("output is not sorted")
    sys.exit(1)

if Counter(input_values) != Counter(output_values):
    print("different values")
    sys.exit(1)

print("OK")
