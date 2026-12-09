# Experiment 8 – Dynamic Routing Deployment via Single-Area OSPFv2

## 1. Aim

To configure Open Shortest Path First version 2 (OSPFv2) in a single area and enable routers to exchange routing information dynamically.

## 2. Requirements

- Cisco Packet Tracer
- 3 Cisco 1941 routers
- 2 Cisco 2960 switches
- 2 PCs
- Copper Straight-Through cables

## 3. Network Topology

The practical uses three routers connected in a line. Each end router connects to a LAN containing one PC and one switch.

```text
PC0 -- Switch0 -- R1 -------- R2 -------- R3 -- Switch1 -- PC1
                   G0/1      G0/0
                              G0/1      G0/0
```

Router-to-router links use /30 networks. The two LANs use /24 networks. OSPF runs in Area 0.

## 4. Device Connections

| Source device | Interface | Destination device | Interface | Cable |
|---|---|---|---|---|
| PC0 | FastEthernet0 | Switch0 | Fa0/1 | Copper Straight-Through |
| Switch0 | Fa0/2 | R1 | G0/0 | Copper Straight-Through |
| R1 | G0/1 | R2 | G0/0 | Copper connection supported by Packet Tracer |
| R2 | G0/1 | R3 | G0/0 | Copper connection supported by Packet Tracer |
| R3 | G0/1 | Switch1 | Fa0/2 | Copper Straight-Through |
| Switch1 | Fa0/1 | PC1 | FastEthernet0 | Copper Straight-Through |

If Packet Tracer does not bring up a router-to-router link with the selected cable, use the appropriate crossover cable or the automatic connection tool.

## 5. IP Addressing Plan

| Device | Interface | IP address | Subnet mask |
|---|---|---:|---:|
| R1 | G0/0 | 192.168.1.1 | 255.255.255.0 |
| R1 | G0/1 | 10.0.12.1 | 255.255.255.252 |
| R2 | G0/0 | 10.0.12.2 | 255.255.255.252 |
| R2 | G0/1 | 10.0.23.1 | 255.255.255.252 |
| R3 | G0/0 | 10.0.23.2 | 255.255.255.252 |
| R3 | G0/1 | 192.168.2.1 | 255.255.255.0 |
| PC0 | NIC | 192.168.1.2 | 255.255.255.0 |
| PC1 | NIC | 192.168.2.2 | 255.255.255.0 |

Default gateways:

- PC0: 192.168.1.1
- PC1: 192.168.2.1

## 6. Step-by-Step Topology Creation

1. Open Cisco Packet Tracer.
2. Place three Cisco 1941 routers, two Cisco 2960 switches and two PCs.
3. Arrange the routers in a horizontal line.
4. Place one switch and one PC to the left of R1.
5. Place the other switch and PC to the right of R3.
6. Connect the devices using the connection table.
7. Wait for links to become green.

## 7. Configure R1

Open the leftmost router, Router0, and enter:

```text
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 1.1.1.1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
end
```

## 8. Configure R2

Open the middle router, Router1, and enter:

```text
enable
configure terminal
hostname R2
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.23.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 2.2.2.2
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0
end
```

## 9. Configure R3

Open the rightmost router, Router2, and enter:

```text
enable
configure terminal
hostname R3
interface gigabitEthernet 0/0
ip address 10.0.23.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.2.1 255.255.255.0
no shutdown
exit
router ospf 1
router-id 3.3.3.3
network 10.0.23.0 0.0.0.3 area 0
network 192.168.2.0 0.0.0.255 area 0
end
```

## 10. Configure the PCs

For each PC, open Desktop, then IP Configuration, and select Static.

**PC0**

| Field | Value |
|---|---|
| IPv4 address | 192.168.1.2 |
| Subnet mask | 255.255.255.0 |
| Default gateway | 192.168.1.1 |

**PC1**

| Field | Value |
|---|---|
| IPv4 address | 192.168.2.2 |
| Subnet mask | 255.255.255.0 |
| Default gateway | 192.168.2.1 |

## 11. Verify OSPF

On R2, run:

```text
show ip ospf neighbor
```

The practical showed R1 and R3 as OSPF neighbors in the FULL state.

Check the routing table:

```text
show ip route
```

Look for OSPF routes marked with O. R2 should learn the remote LAN networks:

- 192.168.1.0/24 through 10.0.12.1
- 192.168.2.0/24 through 10.0.23.2

Other useful commands:

```text
show ip interface brief
show ip protocols
show running-config
```

## 12. End-to-End Connectivity Test

On PC0, open Desktop, then Command Prompt, and run:

```text
ping 192.168.2.2
```

The practical successfully received replies from PC1. The first ping may time out while ARP entries are being learned; repeat the test if necessary.

## 13. Troubleshooting

| Problem | What to check |
|---|---|
| OSPF neighbor not FULL | Check interface IPs, masks, area, network statements and interface status. |
| Remote LAN missing from route table | Check that the LAN network is included in the router's OSPF network statements. |
| Interface down | Use show ip interface brief and configure no shutdown. |
| PC ping fails | Check PC IP, subnet mask and default gateway. |
| Duplicate router ID | Assign a unique router ID to each router. |

## 14. Save the Project

Save the completed Packet Tracer project as Experiment8.pkt or use the existing project filename. Do not overwrite an original project unless that is intended.

## 15. Result

Single-area OSPFv2 was configured across three routers. OSPF neighbor relationships reached FULL state, remote routes were learned dynamically, and PC0 successfully communicated with PC1.
