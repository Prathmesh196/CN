# Experiment 17: Offline PCAP Packet Format Analyzer

## 1. Aim

To parse a classic .pcap capture file in C++ and decode the Ethernet II header, IPv4 header, and TCP or UDP transport headers for every packet in the capture.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | C++ Standard Library only (iostream, fstream, vector, iomanip, sstream, string, cstdint) |
| **Supported Format** | Classic PCAP (.pcap, magic 0xD4C3B2A1 or 0xA1B2C3D4) with Ethernet Link Type 1 |
| **Additional Files** | capture.pcap (sample classic PCAP file in the folder) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **packet_analyzer.cpp** | Reads the 24-byte classic PCAP global header, verifies Ethernet link type (1), iterates over every 16-byte packet header, and prints Ethernet MAC addresses/EtherType, IPv4 header fields/IPs, and TCP flags/ports/sequence numbers or UDP ports/length/checksum. |
| **capture.pcap** | Sample classic PCAP file included in the directory for testing. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_17_Packet_Analysis** and run:

```bash
g++ packet_analyzer.cpp -o packet_analyzer.exe
```

## 5. Execution Steps

This is a single-terminal offline analysis program.

**Terminal 1**

```powershell
.\packet_analyzer.exe
```

1. When prompted with **Enter PCAP file name:**, type **capture.pcap** (or another classic .pcap filename without quotes) and press **Enter**.
2. The program decodes each Ethernet packet sequentially, prints the Ethernet, IPv4, and TCP/UDP fields, displays the total packet count, and exits.

## 6. Wireshark Capture Steps (Optional: Generating a Compatible PCAP File)

Because packet_analyzer.exe analyzes saved files offline rather than capturing live traffic, Wireshark is only needed if you want to create your own test capture:

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Wi-Fi or Ethernet Adapter | Required because Ethernet Link Type 1 is needed (do **not** use Loopback) |
| **Save File Type** | Wireshark/tcpdump/... - pcap | Classic .pcap format required (do **not** save as .pcapng) |

1. Open **Wireshark** and capture traffic on your **Wi-Fi** or **Ethernet** adapter.
2. Generate traffic (for example, visit a website), then click **Stop capturing packets**.
3. Click **File**, then **Save As**, set **Save as type** to **Wireshark/tcpdump/... - pcap**, and save inside **CN_Lab/Experiment_17_Packet_Analysis**.
4. Run **.\packet_analyzer.exe** and enter your saved .pcap filename.

## 7. Expected Output

```text
===== PACKET FORMAT ANALYZER =====
Enter PCAP file name: capture.pcap

PCAP file opened successfully!
Analyzing Ethernet packets...

====================================
PACKET NUMBER: 1
====================================

--- ETHERNET HEADER ---
Destination MAC: 00:11:22:33:44:55
Source MAC     : 66:77:88:99:aa:bb
EtherType      : 0x800
Ethernet Header Length: 14 bytes

--- IP HEADER ---
Version          : 4
Header Length    : 20 bytes
Total Length     : 60 bytes
Identification   : 12345
TTL              : 64
Protocol Number  : 6
Source IP        : 192.168.1.10
Destination IP   : 93.184.215.14

--- TCP HEADER ---
Source Port      : 51234
Destination Port : 80
Sequence Number  : 1000001
Acknowledgment   : 0
Header Length    : 40 bytes
Flags            : SYN 
Window Size      : 64240
...
====================================
Total Packets Analyzed: <N>
Packet analysis completed.
```

## 8. Troubleshooting

- **Unable to open PCAP file.:** Verify capture.pcap is in the current working directory and enter the filename without quotation marks.
- **Unsupported PCAP format. Save the capture as classic PCAP.:** You opened a .pcapng file; re-save it in Wireshark using the classic **pcap** format.
- **This program requires Ethernet captures.:** Your capture came from a non-Ethernet adapter such as Loopback; capture on Wi-Fi or Ethernet instead.

## 9. Result

Successfully parsed capture.pcap using packet_analyzer.cpp and extracted Ethernet II, IPv4, TCP, and UDP header fields for every packet in the capture.
