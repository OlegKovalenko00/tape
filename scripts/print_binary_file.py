import struct
import sys

path = sys.argv[1]

with open(path, "rb") as file:
    data = file.read()

values = []

for i in range(0, len(data), 4):
    values.append(struct.unpack("<i", data[i:i + 4])[0])

print(values)
