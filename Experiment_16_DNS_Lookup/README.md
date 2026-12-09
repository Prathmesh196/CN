# Experiment 16: Forward and Reverse DNS Lookup

## 1. Aim

To implement a DNS lookup program in C++ using Winsock (**getaddrinfo** and **getnameinfo**) that performs both **Reverse DNS Lookup** (IPv4 address to hostname) and **Forward DNS Lookup** (domain name to IPv4 addresses).

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 (with active internet and DNS access) |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | DNS (UDP/TCP Port 53 via the system DNS resolver) |
| **Packet Capture Tool** | Wireshark (optional, for inspecting live DNS queries) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **dns_lookup.cpp** | Standalone Winsock client that checks whether user input is an IPv4 address using inet_pton. If valid IPv4, calls **getnameinfo** with NI_NAMEREQD for reverse lookup; otherwise calls **getaddrinfo** (AF_INET, SOCK_STREAM) for forward lookup. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_16_DNS_Lookup** and run:

```bash
g++ dns_lookup.cpp -o dns_lookup.exe -lws2_32
```

## 5. Execution Steps

This is a single-terminal program.

**Terminal 1**

```powershell
.\dns_lookup.exe
```

1. When prompted with **Enter an IP address or domain name:**, enter either:
   - A domain name (for example, **example.com**) for Forward DNS Lookup, or
   - An IPv4 address (for example, **8.8.8.8**) for Reverse DNS Lookup.
2. The program prints the resolved IP addresses or hostname and terminates automatically.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

Because DNS queries go to your external DNS server over your active network interface (not loopback 127.0.0.1), select your **Wi-Fi** or **Ethernet** adapter.

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Wi-Fi or Ethernet Adapter | Selected because DNS queries go outside loopback |
| **Capture Filter** | port 53 | Applied **before** starting capture |
| **Display Filter** | dns | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open PowerShell and optionally clear cached DNS entries so a live packet is sent:

```powershell
ipconfig /flushdns
```

2. Open **Wireshark**.
3. Select your active **Wi-Fi** or **Ethernet** adapter (do **not** select Loopback).
4. Enter **port 53** in the **Capture Filter** box and click **Start capturing packets**.
5. Run **.\dns_lookup.exe** and query a domain name (such as example.com) or IPv4 address (such as 8.8.8.8).
6. Click **Stop capturing packets**.
7. Enter **dns** in the **Display Filter** bar and press **Enter**.
8. Inspect the DNS query and response packets:
   - Expand **Domain Name System (query)**, then **Queries** to view the requested domain name or in-addr.arpa PTR name.
   - Expand **Domain Name System (response)**, then **Answers** to view the returned A (IPv4) or PTR (hostname) record.
9. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Forward DNS Lookup**

```text
===== DNS LOOKUP PROGRAM =====
Enter an IP address or domain name: example.com

Forward DNS Lookup Successful!
Domain Name: example.com
IP Addresses:
93.184.215.14
```

**Reverse DNS Lookup**

```text
===== DNS LOOKUP PROGRAM =====
Enter an IP address or domain name: 8.8.8.8

Reverse DNS Lookup Successful!
IP Address: 8.8.8.8
Hostname: dns.google
```

## 8. Troubleshooting

- **DNS lookup failed. Unable to resolve the domain name.:** Verify your internet connection and DNS settings, or check the domain spelling.
- **Reverse DNS lookup failed. No hostname is available for this IP address.:** Many IP addresses lack a configured PTR record, causing NI_NAMEREQD to fail.
- **No DNS packets captured in Wireshark:** Run **ipconfig /flushdns** before running dns_lookup.exe and confirm **Wi-Fi** or **Ethernet** (not Loopback) is selected.

## 9. Result

Successfully executed Forward and Reverse DNS lookups using Winsock (getaddrinfo and getnameinfo) and inspected live DNS query and response packets in Wireshark.
