# Experiment 9 – Dynamic Routing Deployment via RIP

## 1. Aim

To configure dynamic routing using Routing Information Protocol version 2 (RIPv2) and verify communication between different LANs.

## 2. Requirements

- Cisco Packet Tracer
- 3 Cisco 1941 routers
- 2 Cisco 2960 switches
- 2 PCs
- Copper Ethernet cables

## 3. Network Topology

The practical uses the same three-router line topology as the OSPF experiment. RIPv2 is configured on all three routers.

```text
PC0 -- Switch0 -- R1 -------- R2 -------- R3 -- Switch1 -- PC1
```

## 4. Device Connections

| Source device | Interface | Destination device | Interface |
|---|---|---|---|
| PC0 | FastEthernet0 | Switch0 | Fa0/1 |
| Switch0 | Fa0/2 | R1 | G0/0 |
| R1 | G0/1 | R2 | G0/0 |
| R2 | G0/1 | R3 | G0/0 |
| R3 | G0/1 | Switch1 | Fa0/2 |
| Switch1 | Fa0/1 | PC1 | FastEthernet0 |

Use the appropriate Ethernet cable selected in Packet Tracer. Wait for the links to become active.

## 5. IP Addressing Plan

The same addressing plan was used as the OSPF practical.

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

## 6. Topology Creation

1. Open Cisco Packet Tracer.
2. Open the existing Experiment 9 project or create the three-router topology shown above.
3. Place three routers, two switches and two PCs.
4. Connect each device using the connection table.
5. Confirm that the links are active.

## 7. Configure R1

Open the leftmost router and enter:

```text
enable
configure terminal
hostname R1
no router ospf 1
router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
end
```

The OSPF removal command is relevant when converting a copy of the OSPF practical. If configuring a fresh router with no OSPF process, it may report that the process does not exist; continue with RIP configuration.

## 8. Configure R2

Open the middle router and enter:

```text
enable
configure terminal
hostname R2
no router ospf 1
router rip
version 2
no auto-summary
network 10.0.0.0
end
```

R2 has both router-to-router interfaces in the 10.0.0.0 major network.

## 9. Configure R3

Open the rightmost router and enter:

```text
enable
configure terminal
hostname R3
no router ospf 1
router rip
version 2
no auto-summary
network 10.0.0.0
network 192.168.2.0
end
```

## 10. Configure the PCs

Open each PC, select Desktop, then IP Configuration, and select Static.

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

## 11. Verify RIP

On R2, run:

```text
show ip route
```

Look for routes marked with R:

- 192.168.1.0/24 through 10.0.12.1
- 192.168.2.0/24 through 10.0.23.2

The practical showed these remote routes with RIP administrative distance 120 and a hop count of 1.

Check the protocol configuration:

```text
show ip protocols
```

Check interface status:

```text
show ip interface brief
```

## 12. Test Connectivity

On PC0, open Desktop, then Command Prompt.

Run:

```text
ping 192.168.2.2
```

The practical received replies from PC1. One initial timeout may occur while ARP resolution takes place. Repeat the ping if needed.

## 13. Troubleshooting

| Problem | What to check |
|---|---|
| RIP routes do not appear | Check RIP version, network statements and interface IP addresses. |
| Routes appear with an unexpected protocol | Check whether an old routing process is still configured. |
| Ping fails | Verify PC gateways and router interface status. |
| Router interface is down | Use no shutdown on the interface. |
| Wrong network advertised | Check the RIP network statements against the interface addressing. |

## 14. Save the Project

Save the Packet Tracer project in this experiment folder as Experiment9.pkt, preserving the original file if necessary.

## 15. Result

RIPv2 was configured on three routers. The routers exchanged network information, the routing table displayed remote networks marked with R, and PC0 successfully communicated with PC1.
