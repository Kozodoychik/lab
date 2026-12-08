import os
import time

fd = os.open("/dev/virtual_cooler", os.O_RDONLY)

print(os.read(fd, 64).decode())
time.sleep(30)

os.close(fd)
