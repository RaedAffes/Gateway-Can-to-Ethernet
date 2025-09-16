# Can-Ethernet Gateway



# CAN to Ethernet Gateway (with Shared Memory & Realistic Frames)

This project simulates a CAN-to-Ethernet gateway using:
- SocketCAN (`vcan0`)
- Raw Ethernet Sockets (`dummy0` or other virtual interfaces)
- Shared memory + semaphores
- Multithreading
- Realistic frame generation & conversion

## 🧪 Setup

```bash
# Setup virtual CAN
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0

# Setup dummy Ethernet interface (optional)
sudo ip link add dummy0 type dummy
sudo ip link set dummy0 up
