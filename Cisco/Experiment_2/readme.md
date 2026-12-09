# Experiment 2 – Small Wired and Wireless Network Configuration

## 1. Aim

To create and configure a small wired and wireless network using Cisco Packet Tracer, assign IP addresses, configure a switch and router, connect a wireless laptop, and test network connectivity.

## 2. Requirements

- Cisco Packet Tracer
- Cisco 2960 switch
- Cisco 1941 router
- PCs and a laptop
- Wireless access point
- Copper Ethernet cables
- Wireless network adapter for the laptop, if not already installed

## 3. Topology

The practical used a wired LAN with two PCs, a switch and a router. A wireless access point and laptop were added to demonstrate wireless connectivity.

```text
PC0 ----------------\
                     \
                      Switch0 -------- Router0
                     /      \
PC1 ----------------/        \
                               Access Point )))) Laptop
```

The wireless access point is connected to the switch. The laptop joins the wireless network using the configured SSID and WPA2 passphrase.

## 4. Device and Addressing Details

| Device | Interface / Connection | IP address | Subnet mask | Default gateway |
|---|---|---:|---:|---:|
| PC0 | FastEthernet0 | 192.168.1.1 | 255.255.255.0 | 192.168.1.254 |
| PC1 | FastEthernet0 | 192.168.1.2 | 255.255.255.0 | 192.168.1.254 |
| Laptop | Wireless | 192.168.1.3 | 255.255.255.0 | 192.168.1.254 |
| Router0 | G0/0 | 192.168.1.254 | 255.255.255.0 | — |

Wireless settings:

| Setting | Value |
|---|---|
| SSID | CN_LAB |
| Security | WPA2-PSK |
| Encryption | AES |
| Passphrase | CNlab@12345 |

## 5. Step-by-Step Topology Creation

1. Open Cisco Packet Tracer.
2. Place two PCs, one Cisco 2960 switch, one Cisco 1941 router, one access point and one laptop.
3. Connect the PCs and router to the switch using Copper Straight-Through cables.
4. Connect the access point to the switch using an Ethernet cable.
5. If the laptop does not have a wireless interface, open its Physical tab, power it off, install a compatible wireless module such as WPC300N, and power it on again.
6. Wait for wired links to become active.

## 6. Configure the PCs

For each PC:

1. Double-click the PC.
2. Open Desktop, then IP Configuration.
3. Select Static.
4. Enter the IP address, subnet mask and default gateway from the addressing table.

Configure PC0 as 192.168.1.1/24 and PC1 as 192.168.1.2/24. Use 192.168.1.254 as the gateway.

## 7. Configure the Wireless Access Point

1. Open the access point configuration window.
2. Set the SSID to CN_LAB.
3. Select WPA2-PSK security.
4. Select AES encryption.
5. Set the passphrase to CNlab@12345.
6. Apply the settings.

On the laptop, open the wireless configuration utility, select CN_LAB, enter the passphrase and connect.

Configure the laptop with IP address 192.168.1.3, subnet mask 255.255.255.0 and default gateway 192.168.1.254.

## 8. Configure the Switch

The practical used VLAN 10 named COMPUTER_LAB. The relevant switch configuration was:

```text
enable
configure terminal
hostname CN_Switch
vlan 10
name COMPUTER_LAB
exit
interface range fa0/1 - 3
switchport mode access
switchport access vlan 10
exit
```

The switch port connected to the router was also assigned to VLAN 10:

```text
interface gigabitEthernet 0/1
switchport mode access
switchport access vlan 10
exit
end
```

Port assignments should match the actual cabling in the Packet Tracer file. If your port numbers differ, use the interfaces actually connected to the devices.

## 9. Configure the Router

Open Router0, select CLI and enter:

```text
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.254 255.255.255.0
no shutdown
end
```

## 10. Verification and Testing

From PC0, open Desktop, then Command Prompt.

Test the router:

```text
ping 192.168.1.254
```

Test the other wired PC:

```text
ping 192.168.1.2
```

Test the wireless laptop:

```text
ping 192.168.1.3
```

Useful Windows networking commands demonstrated during the practical included:

```text
ipconfig
arp -a
netstat
nslookup google.com
tracert google.com
pathping google.com
nbtstat -n
nbtstat -c
```

Note: Packet Tracer does not support every option or command available in full Windows. For example, netstat -an was not supported in the Packet Tracer PC command prompt during this practical.

## 11. Expected Result

- Wired PCs should communicate through the switch.
- The router interface should be active.
- The laptop should associate with the CN_LAB wireless network.
- The laptop should communicate with devices in the same LAN.
- The switch should show the configured VLAN membership.

## 12. Troubleshooting

| Problem | What to check |
|---|---|
| Link remains red | Check cable type, selected ports and interface state. |
| PC cannot ping gateway | Check IP address, subnet mask, gateway and router interface. |
| Laptop cannot join Wi-Fi | Check SSID, WPA2 passphrase and wireless adapter. |
| Devices in VLAN cannot communicate | Check that their switch ports are assigned to the same VLAN. |
| Router interface is down | Enter the interface configuration and use no shutdown. |

## 13. Save the Project

Select File, then Save As. Save the Packet Tracer project in this experiment folder with a descriptive name such as Experiment_2_Network_Configuration.pkt.

## 14. Result

A small wired and wireless network was configured in Cisco Packet Tracer. IP addressing, VLAN configuration, router connectivity and wireless association were demonstrated.
