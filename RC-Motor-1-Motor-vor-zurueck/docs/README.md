# **Circuit Documentation**

[https://app.cirkitdesigner.com/project/7ccf0038-d015-423b-ae59-bb7d7d17a472](https://app.cirkitdesigner.com/project/7ccf0038-d015-423b-ae59-bb7d7d17a472)

## **1\. Circuit Summary**

This circuit consists of two Arduino Nano boards communicating wirelessly through two nRF24L01 radio modules:

> * **Motor/receiver Nano**  
  * Receives speed and steering commands.  
  * Drives one DC gear motor through an MX1508 motor driver.  
  * Drives a micro servo for steering.  
  * Can use two local trimmer potentiometers before a valid radio packet is received.  
  * Is powered from a 9 V battery through the Nano VIN input.  
  * Uses an nRF24L01 connected through the SPI interface.  
> * **Remote/transmitter Nano**  
  * Reads two potentiometers for speed and steering.  
  * Transmits the raw 10-bit analog readings through an nRF24L01 module.  
  * Uses a red LED to indicate a missing wireless link.  
  * Is powered from a 9 V battery through the Nano VIN input.

The motor driver is powered separately from a 4 × AA battery holder. The motor driver and motor-side Nano share a common ground. The wireless modules operate from the Arduino Nano 3.3 V supply.  
The supplied motor-board software includes safety behavior:

> * The motor starts disabled.  
> * The motor must receive a neutral throttle command before movement is permitted.  
> * A lost radio connection stops the motor.  
> * The system does not automatically switch from radio control back to a local throttle after a radio connection has been established.

### **Important Design Observations**

> 1. **The nRF24L01 modules require a stable 3.3 V supply.** The Nano 3.3 V output must not be exposed to excessive current. A dedicated 3.3 V regulator is recommended for reliable operation.  
> 2. **The motor driver is powered by the 4 × AA battery holder**, while the receiver Nano is powered by a separate 9 V battery.  
> 3. **The motor driver input labels and the software comments differ.** The code refers to an L9110-style motor channel, while the listed hardware is an MX1508. The listed connections still use IN1 and IN2 for one motor channel.  
> 4. **The motor polarity is reversed relative to the software’s direction naming**, because the motor’s V- is connected to MOT-A+ and the motor’s V+ is connected to MOT-A-.  
> 5. The net list connects some unrelated circuit sections only through similarly named power pins. Verify the intended grounding and power distribution before applying power.

# ---

**2\. Component List**

## **Arduino Nano — Motoren-Nano**

Motor-side controller. It receives commands from the nRF24L01 receiver, controls the motor driver, and controls the steering servo. It also reads two local trimmer potentiometers when no radio packet has yet been received.

## **nRF24L01 — Receiver**

Wireless receiver connected to the motor-side Nano through the SPI bus. It receives a packet containing speed and steering ADC values.

## **Arduino Nano — Fernsteuerungs-Nano**

Remote-control transmitter. It reads the two control potentiometers and sends their raw analog values to the motor-side Nano.

## **nRF24L01 — Sender**

Wireless transmitter connected to the remote-control Nano through SPI. It transmits control packets and uses automatic acknowledgements to detect link status.

## **Trimmer Potentiometer — Speed/Local Control**

A 10 kΩ trimmer connected to analog input A1 on the motor-side Nano. It provides local steering or control input according to the circuit wiring.

## **Trimmer Potentiometer (1) — Speed/Local Control**

A 10 kΩ trimmer connected to analog input A0 on the motor-side Nano. It provides a local throttle input.

## **Potentiometer — Remote Control**

A potentiometer connected to analog input A0 on the remote-control Nano. Its output is transmitted as the speed value.

## **Potentiometer (1) — Remote Control**

A potentiometer connected to analog input A1 on the remote-control Nano. Its output is transmitted as the steering value.

## **MX1508 Motor Driver**

Dual H-bridge motor driver. Only one motor channel is used. IN1 and IN2 control the motor direction and PWM. The driver is powered from the 4 × AA battery holder.

## **DC Gear Motor**

3–6 V motor connected to motor channel A of the MX1508.

## **Micro Servo 9G**

Steering actuator. It receives a servo signal from motor-side Nano pin D3.

## **9 V Battery — Motor Board**

Powers the motor-side Arduino Nano through its VIN input.

## **9 V Battery (1) — Remote Board**

Powers the remote-control Arduino Nano through its VIN and ICSP-5V connections.

## **4 × AA Battery Holder**

Provides motor-driver power through the MX1508 5V+ input.

## **Red LED — Funkstörung LED**

Indicates a wireless communication fault on the remote-control board. The LED is turned on after repeated missed acknowledgements.

## **220 Ω Resistor**

Limits current through the red link-status LED.

## **Electrolytic Capacitor**

Connected across a listed 5 V and ground net. It is intended to provide local supply filtering. The capacitance value and voltage rating were not specified.

# ---

**3\. Wiring Details**

## **3.1 Motor-Side Arduino Nano**

The motor-side Nano has the following connections:

> * VIN → positive terminal of the motor-side 9 V battery.  
> * GND → nRF24L01 receiver GND.  
> * GND2 → motor driver ground, motor-side servo ground, and the two local trimmer potentiometer ground legs.  
> * 5V → micro servo \+5V, both local trimmer potentiometer leg1 connections, and the positive terminal of the electrolytic capacitor.  
> * 3V3 → nRF24L01 receiver VCC (3V).  
> * D2 → both local trimmer potentiometer leg1 connections and the servo supply net as listed. This is an unusual connection and should be verified; the software does not use D2.  
> * D3 → micro servo Signal.  
> * D5 → MX1508 IN1.  
> * D6 → MX1508 IN2.  
> * D7 → nRF24L01 receiver CE.  
> * D8 → nRF24L01 receiver CSN.  
> * D11 → nRF24L01 receiver MOSI.  
> * D12 → nRF24L01 receiver MISO.  
> * D13 → nRF24L01 receiver SCK.  
> * A0 → wiper of the 10 kΩ trimmer potentiometer connected as the local throttle input.  
> * A1 → wiper of the 10 kΩ trimmer potentiometer connected as the local steering input.  
> * D1 → ICSP-GND according to the supplied net list. This is not a normal functional connection and should be checked before assembly.

### **Motor-Side Power Notes**

The motor-side Nano is powered through VIN, so its 9 V battery is passed through the Nano’s onboard voltage regulator. The servo is powered from the Nano 5V pin. A servo should preferably use a separate regulated 5 V supply if its current demand causes Nano resets or radio interference.

## ---

**3.2 Motor-Side nRF24L01 Receiver**

The receiver nRF24L01 is connected as follows:

> * VCC (3V) → motor-side Nano 3V3.  
> * GND → motor-side Nano GND.  
> * CE → motor-side Nano D7.  
> * CSN → motor-side Nano D8.  
> * MOSI → motor-side Nano D11.  
> * MISO → motor-side Nano D12.  
> * SCK → motor-side Nano D13.  
> * IRQ → not connected.

The radio is configured as an RF24 receiver using:

> * Address: CAR01  
> * Channel: 76  
> * Data rate: 1 Mbps  
> * Power level: RF24\_PA\_LOW  
> * Automatic acknowledgement enabled

## ---

**3.3 Local Trimmer Potentiometers**

### **10 kΩ Trimmer Potentiometer**

> * wiper → motor-side Nano A1.  
> * leg1 → the listed 5 V net.  
> * leg2 → motor-side ground.

### **10 kΩ Trimmer Potentiometer (1)**

> * wiper → motor-side Nano A0.  
> * leg1 → the listed 5 V net.  
> * leg2 → motor-side ground.

The trimmer potentiometers are used only before the receiver has received its first valid radio packet. Once a valid radio packet has been received, loss of the radio link disables the motor rather than switching automatically to local controls.

## ---

**3.4 Micro Servo 9G**

> * Signal → motor-side Nano D3.  
> * \+5V → motor-side Nano 5V.  
> * GND → motor-side ground.

The software commands the servo to:

> * Start at 90°.  
> * Map an input range of 0–1023 to an output range of 0–180°.

## ---

**3.5 MX1508 Motor Driver**

> * 5V+ → positive terminal of the 4 × AA battery holder.  
> * GND → negative terminal of the 4 × AA battery holder and motor-side ground.  
> * IN1 → motor-side Nano D5.  
> * IN2 → motor-side Nano D6.  
> * IN3 → not connected.  
> * IN4 → not connected.  
> * MOT-A+ → DC motor V-.  
> * MOT-A- → DC motor V+.  
> * MOTB+ → not connected.  
> * MOTB- → not connected.

The motor driver uses one H-bridge channel. The software applies PWM to either D5 or D6 and holds the other input low.

### **Motor Direction Note**

Because the motor’s V- is connected to MOT-A+ and its V+ is connected to MOT-A-, the physical direction may be opposite to the direction names used in the software. Reverse the two motor wires if the desired forward and reverse directions are inverted.

## ---

**3.6 DC Gear Motor**

> * V- → MX1508 MOT-A+.  
> * V+ → MX1508 MOT-A-.

The motor is powered exclusively through the MX1508 H-bridge and should not be connected directly to an Arduino Nano pin.

## ---

**3.7 Motor-Side 9 V Battery**

> * Positive → motor-side Nano VIN.  
> * Negative → the listed motor-side ground net.

The battery powers the Nano through VIN. It does not directly power the motor driver.

## ---

**3.8 Motor Driver Battery Holder**

> * Positive → MX1508 5V+.  
> * Negative → MX1508 GND and the listed common ground net.

A 4 × AA holder normally produces approximately 4.8–6 V, depending on battery type and charge state, which is appropriate for a 3–6 V motor and the MX1508 supply input. Confirm the actual battery chemistry and voltage before use.

## ---

**3.9 Remote-Control Arduino Nano**

The remote-control Nano has the following connections:

> * VIN → positive terminal of the remote-board 9 V battery.  
> * ICSP-5V → the same positive battery net as VIN.  
> * GND2 → remote-board ground.  
> * 5V → both remote potentiometer VCC pins.  
> * 3V3 → transmitter nRF24L01 VCC (3V).  
> * D4 → resistor leading to the red link-status LED.  
> * D7 → transmitter nRF24L01 CE.  
> * D8 → transmitter nRF24L01 CSN.  
> * D11 → transmitter nRF24L01 MOSI.  
> * D12 → transmitter nRF24L01 MISO.  
> * D13 → transmitter nRF24L01 SCK.  
> * A0 → output of the remote speed potentiometer.  
> * A1 → output of the remote steering potentiometer.

## ---

**3.10 Remote-Control nRF24L01 Transmitter**

> * VCC (3V) → remote-control Nano 3V3.  
> * GND → remote-control ground.  
> * CE → remote-control Nano D7.  
> * CSN → remote-control Nano D8.  
> * MOSI → remote-control Nano D11.  
> * MISO → remote-control Nano D12.  
> * SCK → remote-control Nano D13.  
> * IRQ → not connected.

The transmitter uses the same radio configuration as the receiver so that the two modules can communicate.

## ---

**3.11 Remote-Control Potentiometers**

### **Remote Speed Potentiometer**

> * VCC → remote-control Nano 5V.  
> * GND → remote-control ground.  
> * OUT → remote-control Nano A0.

The software transmits this value as speed.

### **Remote Steering Potentiometer**

> * VCC → remote-control Nano 5V.  
> * GND → remote-control ground.  
> * OUT → remote-control Nano A1.

The software transmits this value as steering.

## ---

**3.12 Link-Status LED and Resistor**

> * Remote-control Nano D4 → resistor pin1.  
> * Resistor pin2 → red LED Anode.  
> * Red LED Cathode → remote-control ground.

The resistor is 220 Ω and limits LED current.  
The software uses active-high fault indication:

> * LED **ON**: no confirmed link, or three consecutive missed acknowledgements.  
> * LED **OFF**: a packet was transmitted and acknowledged successfully.

## ---

**3.13 Electrolytic Capacitor**

> * Positive terminal → the listed 5 V power net.  
> * Negative terminal → the listed ground net.

The capacitor polarity must be observed. Its voltage rating should exceed the highest voltage present on the connected supply rail. The capacitance value was not specified in the supplied design.

# ---

**4\. Documented Code**

Two Arduino programs are provided: one for the motor-side Nano and one for the remote-control Nano.

## ---

**4.1 Motor-Side Nano Program**

### **Included Libraries**

`#include <Servo.h>`  
`#include <SPI.h>`  
`#include <RF24.h>`

> * Servo.h controls the steering servo.  
> * SPI.h provides the SPI bus used by the nRF24L01.  
> * RF24.h provides the radio interface.

### **Pin Assignments**

`const uint8_t MOTOR_LEFT_PIN = 5;`  
`const uint8_t MOTOR_REVERSE_PIN = 6;`  
`const uint8_t SERVO_PIN = 3;`  
`const uint8_t SPEED_POT_PIN = A0;`  
`const uint8_t STEERING_POT_PIN = A1;`  
`const uint8_t NRF_CE_PIN = 7;`  
`const uint8_t NRF_CSN_PIN = 8;`

The motor uses Nano pins D5 and D6 as two H-bridge control inputs. The servo uses D3. The local potentiometers are read on A0 and A1.

### **Radio Packet**

`struct ControlPacket {`  
  `uint16_t speed;`  
  `uint16_t steering;`  
`};`

Both boards must use exactly the same packet structure. Each field contains a raw 10-bit ADC value in the range 0–1023.

### **Radio Configuration**

The receiver is configured with:

> * Radio address: CAR01  
> * RF channel: 76  
> * Data rate: 1 Mbps  
> * Power level: low  
> * Automatic acknowledgement enabled  
> * Fixed payload size equal to the packet structure size

The receiver opens a reading pipe and enters listening mode.

### **Radio Reception**

The receiver continuously checks for available packets. A packet is accepted only when:

`incoming.speed <= 1023 && incoming.steering <= 1023`

When a valid packet is received:

> * The packet becomes the active remote-control command.  
> * The packet timestamp is updated.  
> * The receiver records that a valid remote packet has been received.

### **Throttle Processing**

The received or local throttle value is converted into signed motor PWM:

> * Values above the center plus deadband command one direction.  
> * Values below the center minus deadband command the other direction.  
> * Values inside the deadband command zero PWM.

The relevant constants are:

`const int THROTTLE_CENTER = 512;`  
`const int THROTTLE_DEADBAND = 40;`

This prevents small joystick or potentiometer fluctuations from causing motor movement.

### **Motor Control**

The motor-control function first drives both motor inputs low:

`digitalWrite(MOTOR_LEFT_PIN, LOW);`  
`digitalWrite(MOTOR_REVERSE_PIN, LOW);`

It then applies PWM to only one input:

> * Positive PWM → D5  
> * Negative PWM → D6  
> * Zero PWM → both inputs low

This provides a stop state before changing direction.

### **Radio Timeout and Arming**

A radio packet is considered fresh for 300 ms:

`const unsigned long RADIO_PACKET_TIMEOUT_MS = 300;`

The receiver operates in three logical states:

| Source | Meaning   |
| :---- | :---- |
| Local | No valid radio packet has ever been received |
| Radio | A valid radio packet was received recently |
| Radio lost | A radio packet was previously received, but the link timed out |

When the radio is lost, the throttle is forced to neutral and the motor is stopped. The motor must receive a neutral command before it can be armed again.

### **Servo Control**

The steering value is constrained to 0–1023 and mapped to 0–180°:

`steeringServo.write(`  
  `map(constrain(steeringRaw, 0, 1023), 0, 1023, 0, 180)`  
`);`

### **Diagnostic Output**

Every 500 ms, the motor-side Nano reports:

> * Active control source  
> * Age of the last radio packet  
> * Throttle ADC value  
> * Steering ADC value  
> * Motor armed state  
> * Applied motor PWM

The serial interface operates at 115200 baud.

## ---

**4.2 Remote-Control Nano Program**

### **Included Libraries**

`#include <SPI.h>`  
`#include <RF24.h>`

The transmitter does not require the Servo library.

### **Pin Assignments**

`const uint8_t SPEED_POT_PIN = A0;`  
`const uint8_t STEERING_POT_PIN = A1;`  
`const uint8_t NRF_CE_PIN = 7;`  
`const uint8_t NRF_CSN_PIN = 8;`  
`const uint8_t LINK_ERROR_LED_PIN = 4;`

The two potentiometers are read on A0 and A1. The link-status LED is controlled from D4.

### **Transmit Timing**

Packets are transmitted every 20 ms:

`const unsigned long SEND_INTERVAL_MS = 20;`

This corresponds to a nominal update rate of approximately 50 packets per second.

### **Reading and Sending Controls**

The transmitter reads both analog inputs without scaling:

`packet.speed = (uint16_t)analogRead(SPEED_POT_PIN);`  
`packet.steering = (uint16_t)analogRead(STEERING_POT_PIN);`

The raw values are packed into the ControlPacket structure and transmitted to the receiver.

### **Acknowledgement Monitoring**

The transmitter uses automatic acknowledgements. If radio.write() returns true, the receiver acknowledged the packet:

> * The missed-acknowledgement counter is reset.  
> * The error LED is turned off.

If radio.write() returns false:

> * The missed-acknowledgement counter increments.  
> * After three consecutive failures, the error LED is turned on.

`const uint8_t MISSED_ACK_LIMIT = 3;`

A successful transmission clears the error indication immediately.

### **Radio Initialization Retry**

If radio initialization fails during startup, the transmitter retries once per second. During this period, the link-status LED remains on.

### **Diagnostic Output**

Every 500 ms, the transmitter reports:

> * Speed ADC value  
> * Steering ADC value  
> * Radio initialization state  
> * Whether the last transmission received an acknowledgement

The serial interface operates at 115200 baud.

# ---

**5\. Recommended Verification Before Operation**

> 1. Verify all ground connections, especially the motor-driver ground, Nano ground, servo ground, and battery negatives.  
> 2. Confirm that the nRF24L01 modules receive only 3.3 V.  
> 3. Confirm the motor driver supply voltage and motor polarity.  
> 4. Test the motor with the wheels or mechanical load safely lifted.  
> 5. Confirm that the motor remains stopped when the radio transmitter is turned off.  
> 6. Check that the motor does not start until a neutral throttle command is received.  
> 7. Verify that the red LED turns off after successful acknowledged transmissions.  
> 8. Inspect the unusual net-list connections involving Nano D2, D1, and ICSP-GND before powering the circuit.  
> 9. Add appropriate supply bypassing near each nRF24L01 module and near the motor driver if communication resets or motor noise are observed.