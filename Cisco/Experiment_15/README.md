# Experiment 15 – Implement Subnetting and Test IP Addressing Schemes Using Packet Tracer

## 1. Aim

To divide a network into smaller subnets, assign IP addresses and subnet masks to devices, configure router interfaces, and test communication within and between subnets using Cisco Packet Tracer.

## 2. Requirements

- Cisco Packet Tracer
- 1 Cisco 1941 router
- 2 Cisco 2960 switches
- 4 PCs
- Copper Straight-Through cables

## 3. Network Topology

The topology contains two LANs connected through one router. Each LAN has a switch and two PCs.

```text
PC0 ----\
         Switch0 ---- G0/0  Router0  G0/1 ---- Switch1 ---- PC2
PC1 ----/                                      \----------- PC3
```

- Subnet 1 connects to Router0 G0/0.
- Subnet 2 connects to Router0 G0/1.
- Router0 forwards traffic between the two subnets.

## 4. Device Connections

| Source device | Interface | Destination device | Interface | Cable |
|---|---|---|---|---|
| PC0 | FastEthernet0 | Switch0 | Fa0/1 | Copper Straight-Through |
| PC1 | FastEthernet0 | Switch0 | Fa0/2 | Copper Straight-Through |
| Switch0 | Fa0/3 | Router0 | G0/0 | Copper Straight-Through |
| Router0 | G0/1 | Switch1 | Fa0/3 | Copper Straight-Through |
| Switch1 | Fa0/1 | PC2 | FastEthernet0 | Copper Straight-Through |
| Switch1 | Fa0/2 | PC3 | FastEthernet0 | Copper Straight-Through |

## 5. Subnetting Calculation

Base network: 192.168.1.0/24.

The network is divided into four equal subnets by borrowing two host bits.

- Original prefix: /24
- New prefix: /26
- Subnet mask: 255.255.255.192
- Number of subnets: 4
- Host bits remaining: 6
- Total addresses per subnet: 64
- Usable host addresses per subnet: 62
- Block size: 64

### Subnet Table

| Subnet | Network address | Usable host range | Broadcast address |
|---|---|---|---|
| 1 | 192.168.1.0/26 | 192.168.1.1–192.168.1.62 | 192.168.1.63 |
| 2 | 192.168.1.64/26 | 192.168.1.65–192.168.1.126 | 192.168.1.127 |
| 3 | 192.168.1.128/26 | 192.168.1.129–192.168.1.190 | 192.168.1.191 |
| 4 | 192.168.1.192/26 | 192.168.1.193–192.168.1.254 | 192.168.1.255 |

The practical uses the first two subnets.

## 6. Step-by-Step Topology Creation

1. Open Cisco Packet Tracer.
2. Place one Cisco 1941 router.
3. Place two Cisco 2960 switches.
4. Place four PCs.
5. Arrange PC0 and PC1 on the left, connected through Switch0.
6. Arrange PC2 and PC3 on the right, connected through Switch1.
7. Place Router0 between the two switches.
8. Connect all devices using the connection table.
9. Wait for the links to become green.

## 7. Router Configuration

Open Router0, select CLI and enter:

```text
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.192
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.1.65 255.255.255.192
no shutdown
end
```

G0/0 is the default gateway for Subnet 1. G0/1 is the default gateway for Subnet 2.

## 8. PC Configuration

For each PC:

1. Double-click the PC.
2. Open Desktop.
3. Select IP Configuration.
4. Select Static.
5. Enter the IP address, subnet mask and default gateway shown below.

| PC | IP address | Subnet mask | Default gateway | Subnet |
|---|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.192 | 192.168.1.1 | 1 |
| PC1 | 192.168.1.3 | 255.255.255.192 | 192.168.1.1 | 1 |
| PC2 | 192.168.1.66 | 255.255.255.192 | 192.168.1.65 | 2 |
| PC3 | 192.168.1.67 | 255.255.255.192 | 192.168.1.65 | 2 |

## 9. Test Communication Within Subnet 1

1. Open PC0.
2. Select Desktop, then Command Prompt.
3. Run:

```text
ping 192.168.1.3
```

The practical received four replies from PC1.

## 10. Test Communication Within Subnet 2

1. Open PC2.
2. Select Desktop, then Command Prompt.
3. Run:

```text
ping 192.168.1.67
```

The practical received four replies from PC3.

## 11. Test Communication Between Subnets

1. Open PC0.
2. Select Desktop, then Command Prompt.
3. Run:

```text
ping 192.168.1.66
```

This tests communication from PC0 in Subnet 1 to PC2 in Subnet 2 through Router0.

The practical received three replies out of four. The first request may time out while ARP resolution takes place.

## 12. Verify Router Interfaces

Open Router0 CLI and enter:

```text
end
show ip interface brief
```

The practical showed:

| Interface | IP address | Status |
|---|---|---|
| GigabitEthernet0/0 | 192.168.1.1 | up/up |
| GigabitEthernet0/1 | 192.168.1.65 | up/up |

Both router interfaces were operational.

## 13. Troubleshooting

| Problem | What to check |
|---|---|
| PC cannot ping another PC in the same subnet | Check PC addresses and subnet masks. |
| PC cannot ping a device in the other subnet | Check the default gateway and router interfaces. |
| Interface is down | Use show ip interface brief and configure no shutdown. |
| Incorrect subnet membership | Check the /26 mask, network address and host range. |
| First ping times out | Repeat the ping after ARP resolution. |

## 14. Save the Project

Select File, then Save As. Save the Packet Tracer project in this experiment folder. Preserve any existing project file rather than overwriting it unintentionally.

## 15. Result

The 192.168.1.0/24 network was divided into four /26 subnets. Two subnets were configured using a router, two switches and four PCs. Same-subnet and inter-subnet communication were tested successfully.
