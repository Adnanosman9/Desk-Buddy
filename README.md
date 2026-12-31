# Desk Buddy

<img width="1527" height="956" alt="image" src="https://github.com/user-attachments/assets/f3b1c217-ac35-4151-b4d0-e9f5117db88d" />

This is a simple desk module that works between your charger module and the device connection. 

It has power telemetry using INA sensor and it has a display on it for cool animations too. 

## Summary of specs

- Brain: It uses ESP32 as it's brain
- Buck converter: I used APK2112k-3V3 as buck converter to step down charger voltage to 3V3
- Power sensor: To calculate power, I used INA219AxD with a shunt resistor
- Port: USB C port on both sides.
- Switch: I used 4 MX mechanical switch for a cool look on the desk. 

## How to use it-

- Manage all the parts including 3d printed parts and others in the from the BOM
- Attach all the components as shown in the Assembly CAD file.
- Push the code then put the PCB inside the case.
- Connect the charger wiere to the first port and a C to C wire on the 2nd port and your phone. 

**Note: Don't connect ESP to any power source while the 1st port is connected to the PC.**

## The Board

The board schematic and PCB were made in KiCAD 10

Tried to keep all files minimalistic and easy to understand.

### Schematic

<img width="1138" height="786" alt="Screenshot 2026-12-31 124310" src="https://github.com/user-attachments/assets/a3fedb4c-baf4-472e-9928-1331b6a85b87" />

This schematic has the MCU, switches, display, buzzer, USB ports, buck converters and their passive components.

### ESP 32

<img width="806" height="897" alt="image" src="https://github.com/user-attachments/assets/14bf40a3-040a-4868-85d9-6bf98fa6221c" />


### PCB

<img width="875" height="779" alt="image" src="https://github.com/user-attachments/assets/4da21b02-f030-4daa-ab3e-c3a783146f6a" />

<img width="811" height="671" alt="image" src="https://github.com/user-attachments/assets/5769f69a-f093-487d-a9e5-4fec33eaf43c" />

<img width="1004" height="738" alt="image" src="https://github.com/user-attachments/assets/8adf1ced-728e-4b13-8bb9-4750a99147d3" />

## CAD

The enclosure of this PCB is built using Fusion360

The enclosure has 2 parts: the bottom case and the top cover.

### Bottom case

<img width="1036" height="776" alt="image" src="https://github.com/user-attachments/assets/205b64b4-6733-4f6f-b3e1-1f2b04e998c6" />

### Bottom cover (Print with acrylic for transparent look)

<img width="1003" height="693" alt="image" src="https://github.com/user-attachments/assets/81904608-3259-49fe-865a-e8b172c08e22" />

### Top cover

<img width="969" height="630" alt="image" src="https://github.com/user-attachments/assets/9fcdd4a1-1c64-4c84-bc12-19cd0960c009" />

### Assembly

<img width="1527" height="956" alt="Screenshot 2026-12-31 131451" src="https://github.com/user-attachments/assets/f2dd6a5e-ace7-46aa-977c-f3862897857f" />

## Firmware

The firmware in this repo is made using Gemini. I don't have the physical part yet, so I could not write it myself or check it. So the firmware is unchecked. If you are making it, match and check the code first. 

## BOM

| Category | Designator | Part / Value | Package / Type | Qty | Link | Est. Unit Price (USD) | Est. Line Total (USD) | NOTE |
| :--- | :--- | :--- | :--- | :---: | :--- | :---: | :---: | :--- |
| MCU | U4 | ESP32-S3-WROOM-1-N16R8 | SMD Module | 1 | [BDTronics](https://www.bdtronics.com/esp32-s3-wroom-1-n16r8-espressif-wifi-bluetooth-smd-chipset-original-chip.html) | $7.000 | $7.000 | Single module |
| Power sensor | U2 | INA219AID | SOIC-8 | 1 | [LCSC](https://www.lcsc.com/product-detail/C138706.html) | $1.030 | $1.030 | Single Module |
| 3V3 converter | U1 | AP2112K-3.3TRG1 | SOT-23-5 | 1 | [LCSC](https://www.lcsc.com/product-detail/C51118.html?) | $0.155 | $0.780 | This comes in minimum 5p package |
| Level shifter | U3 | 74AHCT1G125GW | SOT-353/SC-70-5 | 1 | [LCSC](https://www.lcsc.com/product-detail/C151417.html) | $0.364 | $1.820 | This comes in minimum 5p package |
| USB port | J1, J2 | HRO TYPE-C-31-M-12 USB-C 16P | SMD | 2 | [LCSC](https://www.lcsc.com/product-detail/C165948.html?) | $0.174 | $0.870 | This comes in minimum 5p package |
| Display | OLED1 | 4-Pin I2C OLED | THT Header | 1 | [LCSC](https://www.lcsc.com/product-detail/C7466000.html) | $13.253 | $13.253 | Single module |
| Fuse | F1 | 3A Resettable Polyfuse | 1812 | 1 | [LCSC](https://www.lcsc.com/product-detail/C70072.html?) | $0.041 | $0.830 | This comes in minimum 5p package |
| TVS diode | D1 | TVS Diode | SMB | 1 | [LCSC](https://www.lcsc.com/product-detail/C78379.html?) | $0.174 | $0.870 | This comes in minimum 5p package |
| LED | D2–D7 | WS2812B RGB LED | 5050 SMD | 6 | [LCSC](https://www.lcsc.com/product-detail/C114586.html?) | $0.107 | $1.080 | This comes in minimum 5p package |
| Diode | D8 | 1N4148W Switching Diode | SOD-123 | 1 | [LCSC](https://www.lcsc.com/product-detail/C81598.html?) | $0.012 | $0.620 | This comes in minimum 50p package |
| Transistor | Q1 | S8050 NPN Transistor | TO-92 | 1 | [LCSC](https://www.lcsc.com/product-detail/C8327.html) | $0.015 | $0.740 | This comes in minimum 50p package |
| Buzzer | LS1 | Passive SMD Magnetic Buzzer (5×5mm/8.5×8.5mm) | SMD | 1 | [LCSC](https://www.lcsc.com/product-detail/C95300.html?) | $0.273 | $1.370 | This comes in minimum 5p package |
| Switches | SW1–SW4 | Switches | MX | 4 | [Daraz BD](https://www.daraz.com.bd/products/-i1575431524-s12645919877.html?) | $0.400 | $4.000 | This comes in minimum 10p package |
| Resistors | R7 | 0.05Ω 1W Shunt | 2512 | 1 | [LCSC](https://www.lcsc.com/product-detail/C4248455.html?) | $1.150 | $1.150 | Single module |
| Resistors | R1, R2 | 5.1kΩ | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C27834.html?) | $0.003 | $0.270 | This comes in minimum 100p package |
| Resistors | R3, R4 | 22Ω | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C17561.html?) | $0.004 | $0.410 | This comes in minimum 100p package |
| Resistors | R5, R6 | 4.7kΩ | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C17673.html?) | $0.002 | $0.240 | This comes in minimum 100p package |
| Resistors | R8 | 200Ω | 0805 | 1 | [LCSC](https://www.lcsc.com/product-detail/C17520.html?) | $0.004 | $0.350 | This comes in minimum 100p package |
| Resistors | R9, R10, R13, R14 | 10kΩ | 0805 | 4 | [LCSC](https://www.lcsc.com/product-detail/C17414.html?) | $0.003 | $0.320 | This comes in minimum 100p package |
| Resistors | R11 | 1kΩ | 0805 | 1 | [LCSC](https://www.lcsc.com/product-detail/C17513.html) | $0.003 | $0.280 | This comes in minimum 100p package |
| Resistors | R12 | 330Ω | 0805 | 1 | [LCSC](https://www.lcsc.com/product-detail/C17630.html?) | $0.003 | $0.300 | This comes in minimum 100p package |
| Resistors | R15, R16 | 22kΩ | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C17560.html?) | $0.005 | $0.500 | This comes in minimum 100p package |
| Capacitors | C1, C4, C7, C9–C15, C17 | 100nF | 0805 | 11 | [LCSC](https://www.lcsc.com/product-detail/C49678.html?) | $0.012 | $0.620 | This comes in minimum 50p package |
| Capacitors | C2, C3 | 10µF | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C15850.html?) | $0.019 | $0.390 | This comes in minimum 20p package |
| Capacitors | C5, C6 | 22µF | 0805 | 2 | [LCSC](https://www.lcsc.com/product-detail/C45783.html?) | $0.046 | $0.920 | This comes in minimum 20p package |
| Capacitors | C8 | 1µF | 0805 | 1 | [LCSC](https://www.lcsc.com/product-detail/C28323.html?) | $0.017 | $0.170 | This comes in minimum 10p package |
| Capacitors | C16 | 100µF Electrolytic | SMD | 1 | [LCSC](https://www.lcsc.com/product-detail/C970685.html?) | $0.037 | $0.730 | This comes in minimum 20p package |
| PCB | - | 77.5x68 mm | - | 1 | https://jlcpcb.com/ | 0.8 | 4+8.85 | This comes in minimum 5p orders and 8.85$ shipping charge to Dhaka (Bangladesh). It may vary by your location. |
| **Total** | — | — | — | **55** | — | — | **$53.16** | — |

---


### Tool summery and inspiration

This is a project I made to go out of current territory and do something fun.

Tools I have used

- Kicad
- Fusion 360

