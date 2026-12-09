# Experiment 1: Line Encoding Schemes

## 1. Aim

To implement and observe the output of six digital-to-digital line encoding schemes (Unipolar NRZ, Polar NRZ-L, NRZ-I, Bipolar AMI, Manchester, and Differential Manchester) for a binary input string in C++.

## 2. Requirements

| Component | Details |
| :--- | :--- |
| **Operating System** | Windows 10 or Windows 11 |
| **Compiler** | MinGW-w64 (g++) |
| **Libraries** | C++ Standard Library (iostream, string) — no Winsock library required |
| **Network Protocol** | None (standalone console application) |

## 3. Project Files

| File | Purpose |
| :--- | :--- |
| **cn.cpp** | Reads a binary string from the keyboard, verifies that every character is 0 or 1, and prints the voltage/transition output for all six line encoding schemes. |

## 4. Compilation (Windows - MinGW)

Open PowerShell or Command Prompt inside **CN_Lab/Experiment_1_Line_Encoding** and run:

```bash
g++ cn.cpp -o cn.exe
```

## 5. Execution Steps

This is a single-terminal standalone program.

**Terminal 1**

```powershell
.\cn.exe
```

1. When prompted with **Enter binary data:**, type a binary string containing only **0** and **1** (for example, 1011001) and press **Enter**.
2. If any character other than 0 or 1 is entered, the program prints **Invalid binary input!** and terminates.
3. Observe the encoded output printed for all six line encoding schemes.
4. The program exits automatically after displaying the results.

## 6. Wireshark Capture Steps

Wireshark capture is **not applicable** for this experiment because cn.cpp runs entirely offline in memory and does not generate network traffic.

## 7. Expected Output

```text
Enter binary data: 1011001

Input Data:1011001

1.Unipolar NRZ: +V 0 +V +V 0 0 +V 
2.Polar NRZ-L: +V -V +V +V -V -V +V 
3.NRZ-I: +V +V -V +V +V +V -V 
4.Bipolar AMI: +V0-V+V00-V
5.Manchester: L-HH-LL-HL-HH-LH-LL-H.Differential Manchester: H-L L-H L-H H-L L-H H-L H-L 
```

**Note:** In cn.cpp, the Differential Manchester label prints directly after the Manchester output without a preceding newline because the source uses an escape sequence before the number 6.

## 8. Troubleshooting

- **g++ is not recognized:** Add the MinGW-w64 **bin** folder to your Windows **PATH** environment variable.
- **Invalid binary input!:** Ensure your input contains only 0 and 1 with no spaces or letters.

## 9. Result

Successfully compiled and executed cn.cpp to encode binary input data using Unipolar NRZ, Polar NRZ-L, NRZ-I, Bipolar AMI, Manchester, and Differential Manchester schemes.
