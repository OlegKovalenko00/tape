import random
import struct
import sys

path = sys.argv[1]
count = int(sys.argv[2])
seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1

random.seed(seed)

with open(path, "wb") as file:
    for _ in range(count):
        value = random.randint(-1000000, 1000000)
        file.write(struct.pack("<i", value))
