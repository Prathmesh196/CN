# Computer Networks Laboratory (CN Lab)

This repository contains all **19 Computer Networks Laboratory experiments**, covering digital line encoding, error detection and correction, sliding-window ARQ protocols, TCP/UDP socket programming in C++ (Winsock2), DNS lookup, offline PCAP analysis, Wireshark packet captures, and Cisco Packet Tracer network simulations.

## Repository Overview

| Category | Count | Details |
| :--- | :---: | :--- |
| **C++ & Socket Experiments** | 14 Folders | Line encoding, Hamming, CRC, ARQ, TCP/UDP file & media transfer, calculator, DNS, PCAP analyzer, multithreaded chat |
| **Cisco & Packet Analysis Experiments** | 5 Folders | Small networks, OSPFv2, RIPv2, multi-process Wireshark analysis, FLSM subnetting |
| **C++ Source Files** | 27 | Standard C++ and Windows Winsock2 implementations |
| **Cisco Packet Tracer Files** | 4 | Saved .pkt topology files for Experiments 2, 8, 9, and 15 |
| **Wireshark Capture Files** | 3 | Loopback .pcapng captures for Experiments 3, 4, and 5 |

## Experiments Index (1 to 19)

| Exp | Title | Type / Protocol | Files & Documentation |
| :---: | :--- | :--- | :--- |
| **1** | Line Encoding Schemes | C++ Standalone | [Experiment_1_Line_Encoding](Experiment_1_Line_Encoding/README.md) |
| **2** | Small Computer Networks (Wired, VLAN, Wireless, Router) | Cisco Packet Tracer | [Cisco/Experiment_2](Cisco/Experiment_2/readme.md) |
| **3** | Hamming Code Error Detection and Correction | C++ TCP (Port 54000) + Wireshark | [Experiment_3_Hamming](Experiment_3_Hamming/README.md) |
| **4** | Cyclic Redundancy Check (CRC) Error Detection | C++ TCP (Port 54001) + Wireshark | [Experiment_4_CRC](Experiment_4_CRC/README.md) |
| **5** | One-Bit Sliding Window (Stop-and-Wait ARQ) | C++ UDP (Port 54005) + Wireshark | [Experiment_5_One_Bit_ARQ](Experiment_5_One_Bit_ARQ/README.md) |
| **6** | Go-Back-N ARQ Protocol | C++ UDP (Port 54006) + Wireshark | [Experiment_6_Go_Back_N](Experiment_6_Go_Back_N/README.md) |
| **7** | Selective Repeat ARQ Protocol | C++ UDP (Port 54007) + Wireshark | [Experiment_7_Selective_Repeat_ARQ](Experiment_7_Selective_Repeat_ARQ/README.md) |
| **8** | Single-Area OSPFv2 Dynamic Routing | Cisco Packet Tracer | [Cisco/Experiment_8](Cisco/Experiment_8/README.md) |
| **9** | Dynamic Routing using RIP Version 2 | Cisco Packet Tracer | [Cisco/Experiment_9](Cisco/Experiment_9/README.md) |
| **10A** | TCP Hello (Client-Server Greeting) | C++ TCP (Port 54002) + Wireshark | [Experiment_10_TCP_Hello](Experiment_10_TCP_Hello/README.md) |
| **10B** | TCP File Transfer | C++ TCP (Port 54003) + Wireshark | [Experiment_10_TCP_File_Transfer](Experiment_10_TCP_File_Transfer/README.md) |
| **11** | TCP Client-Server Calculator | C++ TCP (Port 54004) + Wireshark | [Experiment_11_TCP_Calculator](Experiment_11_TCP_Calculator/README.md) |
| **12** | TCP Media File Transfer | C++ TCP (Port 54008) + Wireshark | [Experiment_12_TCP_MediaTransfer](Experiment_12_TCP_MediaTransfer/README.md) |
| **13** | Reliable UDP File Transfer | C++ UDP (Port 54009) + Wireshark | [Experiment_13_UDP_FileTransfer](Experiment_13_UDP_FileTransfer/README.md) |
| **14** | Multiple Network Processes and Packet Analysis | Wireshark (Loopback and Wi-Fi) | [Cisco/Experiment_14](Cisco/Experiment_14/README.md) |
| **15** | Implement Subnetting and Test IP Addressing Schemes | Cisco Packet Tracer | [Cisco/Experiment_15](Cisco/Experiment_15/README.md) |
| **16** | Forward and Reverse DNS Lookup | C++ Winsock DNS | [Experiment_16_DNS_Lookup](Experiment_16_DNS_Lookup/README.md) |
| **17** | Offline PCAP Packet Format Analyzer | C++ Offline PCAP Parser | [Experiment_17_Packet_Analysis](Experiment_17_Packet_Analysis/README.md) |
| **18** | TCP Multithreaded Chat Server and Client | C++ TCP (Port 54010) + Wireshark | [Experiment_18_TCP_Multithreaded_Chat](Experiment_18_TCP_Multithreaded_Chat/README.md) |
| **19** | UDP Multithreaded Chat Server and Client | C++ UDP (Port 54011) + Wireshark | [Experiment_19_UDP_Multithreaded_Chat](Experiment_19_UDP_Multithreaded_Chat/README.md) |

## Prerequisites (Windows)

- **Compiler:** MinGW-w64 (g++) with **ws2_32** library support for Windows socket programs
- **Network Capture:** Wireshark with **Npcap** (Loopback traffic capture enabled)
- **Simulation:** Cisco Packet Tracer for .pkt projects

## General Compilation and Execution

1. Open each experiment's **README.md** for exact compilation flags, port numbers, execution order, and Wireshark filters.
2. For socket programming practicals, compile with Winsock2:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ client.cpp -o client.exe -lws2_32
```

3. Always start the **server** or **receiver** in Terminal 1 before starting the **client** or **sender** in Terminal 2.
4. For localhost captures on Windows, select **Adapter for loopback traffic capture** in Wireshark.
