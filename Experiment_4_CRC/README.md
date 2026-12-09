# Experiment 4: Cyclic Redundancy Check (CRC) Error Detection over TCP

## 1. Aim

To implement Cyclic Redundancy Check (CRC) error detection using the generator polynomial 1101 over a TCP socket connection, including optional error injection and automatic NACK-triggered retransmission.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54001 |
| **CRC Generator** | 1101 (4-bit generator producing a 3-bit remainder) |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | TCP server listening on port 54001. Receives newline-terminated codewords, performs modulo-2 division with 1101, sends **NACK** if the remainder is non-zero, or sends **ACK** and recovers the original data when the remainder is 000. |
| **sender.cpp** | TCP client connecting to 127.0.0.1:54001. Accepts binary input, appends the 3-bit CRC remainder, optionally flips a bit at a chosen position, sends the codeword, and retransmits the uncorrupted codeword if **NACK** is received. |
| **Experiment_4_CRC_Capture.pcapng** | Sample Wireshark capture file stored in the folder. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_4_CRC** and run:

```bash
g++ receiver.cpp -o receiver.exe -lws2_32
g++ sender.cpp -o sender.exe -lws2_32
```

## 5. Execution Steps

**Important:** Always start the receiver first, then start the sender.

**Terminal 1 – Receiver (Start First)**

```powershell
.\receiver.exe
```

The receiver prints **CRC Receiver waiting for sender...** and listens on port 54001.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. When prompted with **Enter binary data:**, enter a binary string (for example, 1011001) and press **Enter**.
2. The sender displays the CRC remainder and the generated codeword.
3. When prompted with **Enter error position (0 for no error, 1-N to introduce error):**, enter **0** for error-free transmission, or enter a position between **1 and the codeword length** (for example, 3) to inject a single-bit error.
4. If an error is injected, the receiver sends **NACK**, and the sender automatically retransmits the original uncorrupted codeword to receive **ACK**.
5. Both programs exit automatically once **ACK** is received.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54001 | Applied **before** starting capture |
| **Display Filter** | tcp.port == 54001 | Applied **after** stopping capture |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54001** in the **Capture Filter** box and click **Start capturing packets**.
4. Run **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2 and inject a bit error (such as position 3) to generate retransmission traffic.
5. Click **Stop capturing packets**.
6. Enter **tcp.port == 54001** in the **Display Filter** bar and press **Enter**.
7. Inspect the **[PSH, ACK]** packets in order:
   - Expand **Transmission Control Protocol**, then **TCP payload** to view the corrupted codeword sent to port 54001, the **NACK** sent from port 54001, the retransmitted valid codeword, and the final **ACK**.
8. Click **File**, then **Save As**, and save the capture as a .pcapng file.

## 7. Expected Output

**Terminal 1 – Receiver (Error injected at position 3)**

```text
CRC Receiver waiting for sender...
Sender connected successfully!

Received codeword: 1001001110
CRC remainder at receiver: 010
Error detected in received data!
Sending NACK to request retransmission.

Received codeword: 1011001110
CRC remainder at receiver: 000
No error detected!
Recovered data: 1011001
```

**Terminal 2 – Sender (Error injected at position 3)**

```text
Connected to CRC receiver!
Enter binary data: 1011001
Data: 1011001
CRC remainder: 110
Generated codeword: 1011001110
Enter error position (0 for no error, 1-10 to introduce error): 3
Transmitted codeword: 1001001110
Codeword sent successfully!
Receiver response: NACK
Error detected. Retransmitting correct codeword...
Receiver response: ACK
Data successfully received!
```

## 8. Troubleshooting

- **Connection failed. Start receiver first.:** Launch receiver.exe before sender.exe.
- **Bind failed.:** Port 54001 is already in use; close any running receiver.exe instance.
- **Invalid binary input.:** Enter only 0 and 1 characters with no spaces.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** and **tcp port 54001** are selected.

## 9. Result

Successfully implemented CRC-4 (1101) error detection over TCP on port 54001, demonstrated NACK-triggered retransmission upon error injection, and verified the payloads in Wireshark.
