# Experiment 14 – Analyse Network Packet Formats Using Wireshark

## 1. Aim

To capture and analyse network traffic using Wireshark and examine Ethernet II, IPv4, TCP, UDP and ICMP packet fields across loopback and Wi-Fi interfaces.

## 2. Requirements

- Windows computer
- Wireshark 5.0.0 or compatible version
- Npcap 1.89 or compatible version
- Npcap Loopback Adapter
- Active Wi-Fi adapter
- Existing TCP calculator and UDP file-transfer programs used in the networking practicals

## 3. Overview of the Practical

This practical involved multiple separate packet-capture activities. No single Packet Tracer project file was used.

| Activity | Capture interface | Traffic analysed |
|---|---|---|
| Loopback ping | Adapter for loopback traffic capture | IPv4 and ICMP |
| TCP calculator | Adapter for loopback traffic capture | TCP |
| UDP file transfer | Adapter for loopback traffic capture | UDP |
| Wi-Fi traffic | Intel Wi-Fi 6E AX211 adapter | Ethernet II, IPv4 and TCP |

Important: UDP was captured on loopback in the documented practical. Do not describe it as a Wi-Fi UDP capture.

## 4. Open Wireshark and Select an Interface

1. Open Wireshark.
2. To capture local program traffic, select Adapter for loopback traffic capture.
3. To capture traffic sent through the wireless network, select the active Intel Wi-Fi 6E AX211 adapter.
4. Start the capture before generating traffic.

## 5. Activity 1 – Capture IPv4 and ICMP Using Ping

1. Open Wireshark.
2. Select Adapter for loopback traffic capture.
3. Start capturing.
4. Open Windows Command Prompt.
5. Run:

```text
ping 127.0.0.1
```

6. Return to Wireshark and stop the capture.
7. Apply this display filter:

```text
ip
```

8. Select an ICMP packet and expand Internet Protocol Version 4 and Internet Control Message Protocol.

The practical captured ICMP traffic over IPv4 on the loopback interface.

### IPv4 Fields Observed

The captured packet showed:

| Field | Observed value |
|---|---|
| Version | 4 |
| Header length | 20 bytes |
| DSCP | 0 |
| Total length | 60 bytes |
| Identification | 30865 (0x7891) |
| Flags | 0 |
| Fragment offset | 0 |
| TTL | 128 |
| Protocol | ICMP (1) |
| Header checksum | 0xC42D |
| Source address | 127.0.0.1 |
| Destination address | 127.0.0.1 |

Packet values may differ in a new capture.

## 6. Activity 2 – Capture TCP Traffic Using the TCP Calculator

The TCP calculator application used port 54004.

1. Open Wireshark.
2. Select Adapter for loopback traffic capture.
3. Start capturing.
4. Apply the capture filter:

```text
tcp port 54004
```

5. Start the TCP calculator server first.
6. Start the client in another terminal.
7. Perform a calculator request.
8. Stop the Wireshark capture.
9. Apply the display filter:

```text
tcp.port == 54004
```

10. Select a TCP data packet and expand Transmission Control Protocol and Data.

### TCP Fields Observed

One inspected packet showed:

| Field | Observed value |
|---|---|
| Source port | 63674 |
| Destination port | 54004 |
| Relative sequence number | 1 |
| Relative acknowledgement number | 1 |
| TCP segment length | 22 bytes |
| Header length | 20 bytes |
| Flags | PSH, ACK |
| Window size | 255 |

The source port and sequence details may differ in another execution.

## 7. Activity 3 – Capture UDP Traffic Using File Transfer

The UDP file-transfer application used port 54009.

1. Open Wireshark.
2. Select Adapter for loopback traffic capture.
3. Start capturing.
4. Apply the capture filter:

```text
udp port 54009
```

5. Start the UDP receiver first.
6. Start the sender in another terminal.
7. Transfer the sample file.
8. Confirm that the receiver saves the transferred file.
9. Stop the capture.
10. Apply the display filter:

```text
udp.port == 54009
```

11. Select a UDP packet and expand User Datagram Protocol and Data.

### UDP Fields Observed

One inspected packet showed:

| Field | Observed value |
|---|---|
| Source port | 57162 |
| Destination port | 54009 |
| UDP length | 29 bytes |
| UDP checksum | 0xBD78 |
| Payload length | 21 bytes |

The UDP header is 8 bytes long. The observed values may differ in a later capture.

## 8. Activity 4 – Capture Wi-Fi Traffic

1. Open Wireshark.
2. Select the active Intel Wi-Fi 6E AX211 adapter.
3. Start capturing.
4. Generate network traffic. The practical used:

```text
ping 8.8.8.8
```

5. Stop the capture.
6. Apply the display filter:

```text
eth
```

7. Select a packet and expand Ethernet II, Internet Protocol Version 4 and Transmission Control Protocol where present.

### Ethernet II Fields Observed

| Field | Observed value |
|---|---|
| Source MAC | D8:07:B6:59:EF:AA |
| Destination MAC | 8C:F8:C5:76:98:0F |
| EtherType | IPv4 (0x0800) |

### IPv4 Fields Observed

| Field | Observed value |
|---|---|
| Version | 4 |
| Header length | 20 bytes |
| Total length | 125 bytes |
| Identification | 15706 |
| Flags | Don't Fragment |
| Fragment offset | 0 |
| TTL | 58 |
| Protocol | TCP (6) |
| Source IP | 172.64.148.235 |
| Destination IP | 192.168.0.107 |

### TCP Fields Observed

| Field | Observed value |
|---|---|
| Source port | 443 |
| Destination port | 59299 |
| TCP segment length | 85 bytes |
| Sequence number | 522 |
| Acknowledgement number | 659 |
| Header length | 20 bytes |
| Flags | PSH, ACK |
| Window size | 16 |

These are values from the inspected packet, not fixed values for every Wi-Fi capture.

Note: The Wi-Fi adapter displayed Ethernet II framing. This is normal with many wireless adapters and drivers. It does not necessarily mean that raw IEEE 802.11 frames are being captured.

## 9. Useful Wireshark Filters

| Purpose | Display filter |
|---|---|
| All IPv4 traffic | ip |
| Ethernet frames | eth |
| TCP traffic | tcp |
| UDP traffic | udp |
| ICMP traffic | icmp |
| TCP calculator | tcp.port == 54004 |
| UDP file transfer | udp.port == 54009 |

Capture filters and display filters are different. Capture filters restrict what Wireshark records; display filters only control which already-captured packets are shown.

## 10. Inspect Packet Headers

1. Select a packet in the packet list.
2. Expand the relevant protocol in the packet-details pane.
3. Expand Ethernet II to inspect MAC addresses and EtherType.
4. Expand Internet Protocol Version 4 to inspect IP addresses, TTL, protocol and fragmentation fields.
5. Expand Transmission Control Protocol to inspect ports, sequence numbers, acknowledgement numbers, flags and window size.
6. Expand User Datagram Protocol to inspect source port, destination port, length and checksum.
7. Expand Data to inspect application payload where available.

## 11. Save the Capture

1. Stop capturing.
2. Select File, then Save As.
3. Save each capture using a descriptive filename and the .pcapng format.

Suggested filenames:

- Experiment_14_ICMP_Loopback.pcapng
- Experiment_14_TCP_Calculator.pcapng
- Experiment_14_UDP_File_Transfer.pcapng
- Experiment_14_WiFi_Traffic.pcapng

## 12. Troubleshooting

| Problem | What to check |
|---|---|
| No packets appear | Check that the correct interface is selected and traffic is generated after capture starts. |
| TCP packets are missing | Confirm that the TCP server and client are running and that the filter uses port 54004. |
| UDP packets are missing | Confirm that the receiver starts first and that the filter uses port 54009. |
| Loopback traffic is missing | Select Adapter for loopback traffic capture. |
| Wi-Fi packets are missing | Select the active Wi-Fi adapter, not the loopback adapter. |
| Display filter shows no packets | Clear the filter and verify that the capture contains the expected traffic. |

## 13. Result

Network traffic was captured and analysed using Wireshark. Ethernet II, IPv4, TCP, UDP and ICMP fields were examined using loopback and Wi-Fi captures.
