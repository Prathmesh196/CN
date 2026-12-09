# Experiment 3: Hamming Code Error Detection and Correction over TCP

## 1. Aim

To implement 12-bit Hamming Code (even parity) encoding at the sender, optional single-bit error injection, and syndrome-based single-bit error detection and correction at the receiver over a TCP socket connection.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | Windows Sockets 2 (ws2_32) |
| **Network Protocol** | TCP (AF_INET, SOCK_STREAM) |
| **IP Address and Port** | 127.0.0.1 (Loopback), Port 54000 |
| **Packet Capture Tool** | Wireshark with Npcap (Loopback capture enabled) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **receiver.cpp** | TCP server listening on port 54000. Receives the 12-bit Hamming codeword, computes the 4-bit syndrome using parity positions 1, 2, 4, and 8, corrects a single-bit error if detected, extracts the 8 data bits (positions 3, 5, 6, 7, 9, 10, 11, 12), and prints the recovered ASCII character. |
| **sender.cpp** | TCP client connecting to 127.0.0.1:54000. Prompts for a 7-bit ASCII character, encodes it into a 12-bit Hamming codeword, optionally flips a bit at position 1 through 12, and transmits the 12-byte codeword. |
| **Experiment_3_Hamming_Capture.pcapng** | Sample Wireshark capture file stored in the folder. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_3_Hamming** and run:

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

The receiver displays **Receiver waiting for sender...** and listens on port 54000.

**Terminal 2 – Sender (Start Second)**

```powershell
.\sender.exe
```

1. When prompted with **Enter an ASCII character:**, type a single standard 7-bit ASCII character (for example, A) and press **Enter**.
2. The sender displays the ASCII value and the generated 12-bit Hamming codeword.
3. When prompted with **Enter error position (0 for no error, 1-12 to introduce error):**, enter **0** to transmit without errors, or enter a number from **1 to 12** (for example, 5) to flip that bit before sending.
4. Both programs display their results and exit automatically after the transfer completes.

## 6. Wireshark Capture Steps

### A. Adapter and Filter Reference

| Setting | Value | Usage |
| :--- | :--- | :--- |
| **Network Adapter** | Adapter for loopback traffic capture (Npcap Loopback Adapter) | Selected because communication uses 127.0.0.1 |
| **Capture Filter** | tcp port 54000 | Applied **before** starting capture to record only port 54000 TCP packets |
| **Display Filter** | tcp.port == 54000 | Applied **after** stopping capture to view port 54000 packets |

### B. Capture and Inspection Procedure

1. Open **Wireshark**.
2. Select **Adapter for loopback traffic capture**.
3. Enter **tcp port 54000** in the **Capture Filter** box.
4. Click **Start capturing packets**.
5. Launch **receiver.exe** in Terminal 1, then run **sender.exe** in Terminal 2 and complete the transmission.
6. Click **Stop capturing packets**.
7. Enter **tcp.port == 54000** in the **Display Filter** bar and press **Enter**.
8. Inspect the captured packets:
   - Verify the TCP 3-way handshake (**SYN**, **SYN-ACK**, **ACK**).
   - Select the **[PSH, ACK]** packet with **Len=12** sent to port 54000.
   - Expand **Transmission Control Protocol**, then **TCP payload (12 bytes)** to view the transmitted 12-bit ASCII codeword.
9. Click **File**, then **Save As**, and save the capture as a .pcapng file (for example, Experiment_3_Hamming_Capture.pcapng).

## 7. Expected Output

**Terminal 1 – Receiver (Error injected at position 5)**

```text
Receiver waiting for sender...
Sender connected successfully!

Received codeword: 010000000001
Syndrome: 5
Error detected at position: 5
Error corrected.
Corrected codeword: 010010000001
Recovered data bits: 01000001
ASCII value: 65
Recovered character: A
```

**Terminal 2 – Sender (Error injected at position 5)**

```text
Connected to receiver successfully!
Enter an ASCII character: A
ASCII value: 65
Generated Hamming codeword: 010010000001
Enter error position (0 for no error, 1-12 to introduce error): 5
Transmitted codeword: 010000000001
Hamming codeword sent successfully!
```

## 8. Troubleshooting

- **Connection failed. Start receiver first.:** You ran sender.exe before receiver.exe. Always start receiver.exe first.
- **Bind failed.:** Port 54000 is already occupied by another process. Close the conflicting terminal and retry.
- **Undefined reference linker error:** Make sure **-lws2_32** is included at the end of the g++ command.
- **No packets in Wireshark:** Confirm **Adapter for loopback traffic capture** is selected (not Wi-Fi) and the capture filter is **tcp port 54000**.

## 9. Result

Successfully encoded an ASCII character into a 12-bit Hamming codeword, transmitted it over TCP on port 54000, detected and corrected a single-bit error using the receiver syndrome, and verified the 12-byte payload in Wireshark.
