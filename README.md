# Bluetooth-Based Smart Home Appliance Control (LPC2129 + TRIAC)

A smart home automation system that enables wireless control of AC home appliances (such as a light bulb and a fan) using an Android smartphone. The system is built around the **LPC2129 ARM7 Microcontroller**, an **HC-05 Bluetooth Module**, and optically isolated **TRIAC** switching circuits for safe high-voltage AC control.

---

## 📋 Features

* **Wireless Control:** Operate appliances remotely from an Android smartphone via Bluetooth.
* **Optical Isolation:** Uses **MOC3063** zero-crossing optocouplers to safely isolate the low-voltage microcontroller from the 230V AC mains.
* **Solid-State Switching:** Utilizes **BT136 TRIACs** for silent, reliable, and spark-free AC load switching.
* **Inductive Load Protection:** Equipped with **RC Snubber circuits** ($39\,\Omega$ 1W + $100\,\text{nF}$ 400V) to protect the TRIACs from voltage spikes, especially when switching inductive loads like a fan.
* **Expandable Design:** Additional GPIO pins on the LPC2129 can be easily configured to control more appliances.

---

## 🛠️ Key Components

| Component | Quantity | Description |
| :--- | :---: | :--- |
| **LPC2129** | 1 | 32-bit ARM7TDMI-S Microcontroller |
| **HC-05 Module** | 1 | Serial Bluetooth Transceiver Module |
| **MOC3063** | 2 | Zero-Crossing Optoisolator / Optocoupler |
| **BT136** | 2 | 4A, 600V Bidirectional TRIAC |
| **Resistors ($330\,\Omega$)** | 2 | Current-limiting resistors for MOC3063 input LEDs |
| **Resistors ($180\,\Omega$)** | 2 | Gate current-limiting resistors for BT136 TRIACs |
| **RC Snubber Network** | 2 | $39\,\Omega$ (1W) Resistor + $100\,\text{nF}$ (400V) Capacitor |
| **AC Loads** | 2 | 230V AC Bulb and 230V AC Fan |
| **Android Smartphone** | 1 | Runs a Bluetooth Serial Terminal or custom control app |

---

## 🔌 Pin Connections Summary

### Bluetooth Module (HC-05) to LPC2129
| HC-05 Pin | LPC2129 Pin | Function |
| :--- | :--- | :--- |
| **TXD** | `P0.1 (RXD0)` | UART0 Receive Data |
| **RXD** | `P0.0 (TXD0)` | UART0 Transmit Data |
| **VCC** | `5V / 3.3V` | Power Supply (check module specs) |
| **GND** | `GND` | Common Ground |

### Appliance Control (LPC2129 to TRIAC Circuits)
| LPC2129 Pin | Connected To | Function |
| :--- | :--- | :--- |
| **`P0.16`** | Bulb Control Circuit | Triggers Bulb Optocoupler (`MOC3063`) |
| **`P0.17`** | Fan Control Circuit | Triggers Fan Optocoupler (`MOC3063`) |
| **`GND`** | Common Ground | Shared ground reference for low-voltage side |

---

## ⚙️ How It Works

1. **Command Transmission:** The user sends a control command (e.g., `'1'` for Bulb ON, `'2'` for Bulb OFF, `'3'` for Fan ON, `'4'` for Fan OFF) from an Android smartphone via Bluetooth.
2. **Data Reception:** The **HC-05** module receives the wireless signal and forwards it to the **LPC2129** microcontroller over the UART0 interface (`TXD0`/`RXD0`).
3. **Signal Processing:** The LPC2129 decodes the incoming character and sets the corresponding GPIO pin (`P0.16` for Bulb, `P0.17` for Fan) HIGH or LOW.
4. **Optical Isolation & Switching:** 
   * When a GPIO pin goes HIGH, current flows through the $330\,\Omega$ resistor into the internal LED of the **MOC3063** optocoupler.
   * The optocoupler activates the gate of the **BT136 TRIAC** through the $180\,\Omega$ resistor.
   * The TRIAC conducts, completing the 230V AC circuit and turning the connected Bulb or Fan ON.
5. **Snubber Protection:** The RC snubber ($39\,\Omega$ + $100\,\text{nF}$) across the TRIAC absorbs high $dV/dt$ transients, preventing false triggering and component damage.

---

## ⚠️ Safety Warning

> **DANGER: HIGH VOLTAGE (230V AC)**
> This project involves working directly with mains AC voltage. Improper handling can result in severe electric shock, fire, or death.
> * Always disconnect the 230V AC power supply before assembling, modifying, or touching the circuit.
> * Maintain strict physical separation between the low-voltage DC side (LPC2129/HC-05) and the high-voltage AC side (BT136/Mains).
> * House the final circuit inside a properly insulated enclosure.

---

## 🚀 Getting Started

1. **Hardware Setup:** Assemble the circuit according to the block diagram and pin connections table above. Double-check all ground connections and AC isolation gaps.
2. **Firmware:** Write and compile the Embedded C code (using Keil uVision or similar IDE) to initialize UART0 at `9600 bps` and configure `P0.16` and `P0.17` as outputs. Flash the `.hex` file to the LPC2129 using Flash Magic.
3. **App Setup:** Pair your Android smartphone with the `HC-05` module (default PIN is usually `1234` or `0000`). Open any Bluetooth Serial Terminal app and send your programmed commands to toggle the bulb and fan.
