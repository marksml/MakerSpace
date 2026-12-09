# **Circuit Documentation**

## ** Circuit Designer Project Reference **
(https://app.cirkitdesigner.com/project/7ccf0038-d015-423b-ae59-bb7d7d17a472)

## **1\. Circuit Summary**

This circuit is a wireless-controlled single-motor vehicle system consisting of two Arduino Nano boards:

> * A **motor/receiver Nano** mounted on the vehicle.  
> * A **remote-control/transmitter Nano** operated by two potentiometers.

The two Nanos communicate using separate nRF24L01 radio modules. The remote Nano reads:

> * A speed/throttle potentiometer.  
> * A steering potentiometer.

It transmits these readings to the vehicle Nano. The vehicle Nano:

> * Controls one DC gear motor through channel A of an L9110 motor driver.  
> * Controls a micro servo using the steering input.  
> * Monitors radio communication and stops the motor if the radio link is lost.  
> * Uses a red LED on the transmitter to indicate missed radio acknowledgements.

The vehicle electronics use separate power sources:

> * A 9 V battery supplies the vehicle Arduino Nano through VIN.  
> * A 4 × AA battery holder supplies the L9110 motor driver.  
> * The servo is powered from the vehicle Nano's regulated 5 V output.  
> * The vehicle nRF24L01 is powered from the Nano's 3.3 V output.

The remote-control electronics use a separate 9 V battery connected to the transmitter Nano VIN. The transmitter potentiometers and nRF24L01 are powered from the transmitter Nano.  
**Important electrical considerations**

> 1. The nRF24L01 modules require a regulated 3.3 V supply and must not be connected directly to 5 V.  
> 2. The motor and servo can generate substantial supply noise. The electrolytic capacitor is connected across the vehicle servo supply and ground, but additional decoupling near the nRF24L01 and motor driver may be beneficial.  
> 3. A 9 V battery connected to Arduino VIN is acceptable only when the battery voltage is within the board's recommended input range.  
> 4. The L9110 motor-driver inputs are controlled using Arduino PWM-capable pins. The motor driver channel B is not used for motor control.

# ---

**2\. Component List**

## **Vehicle Electronics**

### **Arduino Nano — Motoren-Nano**

The vehicle controller. It receives wireless commands, reads local backup controls, drives the motor driver, and controls the steering servo.  
Functions:

> * Receives packets from the nRF24L01 receiver.  
> * Drives the L9110 motor-driver channel A.  
> * Generates the servo control signal.  
> * Reads two local trimmer potentiometers.  
> * Provides 3.3 V power to the nRF24L01.  
> * Provides 5 V power to the servo.

### ---

**nRF24L01 — Vehicle Receiver**

The vehicle-side wireless receiver. It communicates with the remote-control Nano using SPI and receives throttle and steering data.

### ---

**L9110 Zweikanal-Motortreiber**

A dual-channel motor driver. Only channel A is used in this circuit.  
Functions:

> * Drives the DC gear motor in both directions.  
> * Receives two logic/PWM control signals from the vehicle Nano.  
> * Uses the 4 × AA battery holder as its motor supply.

Channel B is not used for motor driving. Its B-IA input is connected to ground, while the remaining channel B connections are not wired.

### ---

**DC Gear Motor (3–6 V)**

The vehicle drive motor. It is connected to the L9110 channel A motor outputs.

### ---

**Micro Servo 9G**

The steering actuator. Its signal is controlled by the vehicle Nano, and its position is determined by the received steering value or the local steering control.

### ---

**Trimmer Potentiometer — First Trimmer**

A 10 kΩ trimmer potentiometer used as a local speed/throttle control.  
Its wiper is connected to analog input A1 according to the wiring list. However, the supplied vehicle code defines A0 as the speed input and A1 as the steering input. This creates a wiring-to-code assignment mismatch.

### ---

**Trimmer Potentiometer (1) — Second Trimmer**

A 10 kΩ trimmer potentiometer used as a local steering control.  
Its wiper is connected to analog input A0 according to the wiring list. The supplied code defines A1 as the steering input, so this potentiometer is also affected by the wiring-to-code assignment mismatch.

### ---

**Electrolytic Capacitor**

Connected between the vehicle 5 V rail and ground. It provides local bulk filtering for the servo and nearby electronics.  
The capacitance and voltage rating were not specified. The voltage rating should exceed 5 V; a rating of at least 10 V is recommended.

### ---

**9 V Battery — Vehicle Battery**

Supplies the vehicle Arduino Nano through its VIN input.

### ---

**4 × AA Battery Holder**

Supplies the L9110 motor driver. Its negative terminal is connected to the common vehicle ground.  
The actual voltage depends on the battery chemistry:

> * Four alkaline AA cells: approximately 6 V nominal.  
> * Four rechargeable NiMH AA cells: approximately 4.8 V nominal.

This supply is suitable for the specified 3–6 V motor when the batteries and motor-driver voltage limits are respected.

## ---

**Remote-Control Electronics**

### **Arduino Nano — Fernsteuerungs-Nano**

The transmitter controller. It reads the two remote-control potentiometers, transmits their ADC values, and controls the radio-link error LED.

### ---

**nRF24L01 — Sender**

The remote-control-side wireless transmitter. It communicates with the transmitter Nano using SPI.

### ---

**Potentiometer (1)**

A remote-control potentiometer connected to analog input A0 of the transmitter Nano.  
It is used as the speed/throttle control.

### ---

**Potentiometer**

A remote-control potentiometer connected to analog input A1 of the transmitter Nano.  
It is used as the steering control.

### ---

**9 V Battery (1) — Remote Battery**

Supplies the remote-control Nano through its VIN input.

### ---

**LED Two Pin (Red) — Funkstörung LED**

A red indicator LED used to show that the transmitter has not received successful radio acknowledgements for the configured number of consecutive transmissions.  
The LED is driven through a 220 Ω series resistor.

### ---

**Resistor — LED Vorwiderstand 220 Ω**

A 220 Ω current-limiting resistor connected in series with the radio-link error LED.

# ---

**3\. Component Wiring Details**

## **Vehicle Arduino Nano — Motoren-Nano**

Connections:

> * 5V  
>   Connected to:  
  * Micro servo \+5V  
  * Both vehicle trimmer potentiometer leg1 terminals  
  * Electrolytic capacitor positive terminal  
> * GND2  
>   Connected to:  
  * Micro servo GND  
  * Both vehicle trimmer potentiometer leg2 terminals  
  * L9110 GND  
  * 9 V vehicle battery negative terminal  
  * 4 × AA battery holder negative terminal  
  * Electrolytic capacitor negative terminal  
> * D2  
>   Connected to both trimmer potentiometer leg1 terminals according to the supplied net list. This is electrically unusual because D2 is also connected to the 5 V rail through the same potentiometer terminals. The connection should be reviewed before powering the circuit.  
> * D3  
>   Connected to the micro servo Signal input.  
> * D5  
>   Connected to L9110 A-IA. This is the forward motor-control input in the supplied code.  
> * D6  
>   Connected to L9110 A-IB. This is the reverse motor-control input in the supplied code.  
> * D7  
>   Connected to the vehicle nRF24L01 CE input.  
> * D8  
>   Connected to the vehicle nRF24L01 CSN input.  
> * D11  
>   Connected to the vehicle nRF24L01 MOSI input.  
> * D12  
>   Connected to the vehicle nRF24L01 MISO input.  
> * D13  
>   Connected to the vehicle nRF24L01 SCK input.  
> * 3V3  
>   Connected to the vehicle nRF24L01 VCC (3V) input.  
> * A1  
>   Connected to the wiper of the first vehicle trimmer potentiometer.  
> * A0  
>   Connected to the wiper of the second vehicle trimmer potentiometer.  
> * VIN  
>   Connected to the positive terminal of the vehicle 9 V battery.  
> * D1 and ICSP-GND  
>   Connected together according to the net list. This is an unusual connection and should be reviewed. D1 is normally the Nano's hardware serial transmit pin, while ICSP-GND is a ground connection.

The vehicle code uses:

> * A0 as the speed input.  
> * A1 as the steering input.

The supplied wiring connects the two vehicle trimmers in the opposite apparent order, so the local controls may be swapped unless the wiring or software is corrected.

## ---

**Vehicle nRF24L01**

Connections:

> * VCC (3V) → Vehicle Nano 3V3  
> * GND → Vehicle Nano GND  
> * CE → Vehicle Nano D7  
> * CSN → Vehicle Nano D8  
> * MOSI → Vehicle Nano D11  
> * MISO → Vehicle Nano D12  
> * SCK → Vehicle Nano D13  
> * IRQ → Not used

The radio is configured for:

> * Channel 76  
> * 1 Mbps data rate  
> * Low transmit power  
> * Automatic acknowledgements  
> * A 5-byte address of "CAR01"

## ---

**L9110 Motor Driver**

Connections:

> * VCC → Positive terminal of the 4 × AA battery holder  
> * GND → Common vehicle ground  
> * A-IA → Vehicle Nano D5  
> * A-IB → Vehicle Nano D6  
> * MOTOR A-A → DC motor V-  
> * MOTOR A-B → DC motor V+  
> * B-IA → Common vehicle ground

The following L9110 pins are not included in any electrical net and are therefore not connected:

> * MOTOR B-A  
> * MOTOR B-B  
> * B-IB

Only motor-driver channel A is used.  
The code implements motor direction as follows:

> * Positive PWM on D5: one direction.  
> * Positive PWM on D6: the opposite direction.  
> * Both inputs low: motor stopped.

The code briefly drives both inputs low before applying a new direction.

## ---

**DC Gear Motor**

Connections:

> * V- → L9110 MOTOR A-A  
> * V+ → L9110 MOTOR A-B

The motor polarity and resulting direction depend on the physical motor orientation and the two L9110 output connections.

## ---

**Micro Servo 9G**

Connections:

> * \+5V → Vehicle Nano 5V  
> * GND → Common vehicle ground  
> * Signal → Vehicle Nano D3

The vehicle code commands a position from 0° to 180° based on the steering ADC value.

## ---

**First Vehicle Trimmer Potentiometer**

Connections:

> * leg1 → Vehicle Nano 5V  
> * leg2 → Common vehicle ground  
> * wiper → Vehicle Nano A1

The component is specified as a 10 kΩ trimmer.

## ---

**Second Vehicle Trimmer Potentiometer**

Connections:

> * leg1 → Vehicle Nano 5V  
> * leg2 → Common vehicle ground  
> * wiper → Vehicle Nano A0

The component is specified as a 10 kΩ trimmer.  
The code labels A0 as speed and A1 as steering. The wiring list assigns the first and second trimmers in a way that may not correspond to those labels. Verify the desired control assignment.

## ---

**Electrolytic Capacitor**

Connections:

> * Positive terminal → Vehicle Nano 5V  
> * Negative terminal → Common vehicle ground

The capacitor is placed across the vehicle 5 V supply. Observe polarity when installing it.

## ---

**Vehicle 9 V Battery**

Connections:

> * Positive → Vehicle Nano VIN  
> * Negative → Common vehicle ground

This battery powers the vehicle Nano through its onboard voltage regulator.

## ---

**4 × AA Battery Holder**

Connections:

> * Positive → L9110 VCC  
> * Negative → Common vehicle ground

This battery pack supplies the motor-driver power stage and motor.

## ---

**Remote-Control Arduino Nano — Fernsteuerungs-Nano**

Connections:

> * 5V  
>   Connected to both remote potentiometer VCC terminals.  
> * GND2  
>   Connected to:  
  * Both remote potentiometer GND terminals  
  * Remote nRF24L01 GND  
  * Remote 9 V battery negative terminal  
  * LED cathode  
> * A0  
>   Connected to the OUT terminal of the first remote potentiometer. This is the speed input used by the transmitter code.  
> * A1  
>   Connected to the OUT terminal of the second remote potentiometer. This is the steering input used by the transmitter code.  
> * D4  
>   Connected to resistor pin1. This drives the radio-link error LED.  
> * D7  
>   Connected to remote nRF24L01 CE.  
> * D8  
>   Connected to remote nRF24L01 CSN.  
> * D11  
>   Connected to remote nRF24L01 MOSI.  
> * D12  
>   Connected to remote nRF24L01 MISO.  
> * D13  
>   Connected to remote nRF24L01 SCK.  
> * 3V3  
>   Connected to remote nRF24L01 VCC (3V).  
> * VIN  
>   Connected to the positive terminal of the remote 9 V battery.  
> * ICSP-5V  
>   Also connected to the remote 9 V battery positive terminal according to the supplied net list. This connection is unusual and should be checked against the actual Arduino Nano board pinout before applying power.

## ---

**Remote nRF24L01**

Connections:

> * VCC (3V) → Remote Nano 3V3  
> * GND → Remote Nano GND  
> * CE → Remote Nano D7  
> * CSN → Remote Nano D8  
> * MOSI → Remote Nano D11  
> * MISO → Remote Nano D12  
> * SCK → Remote Nano D13  
> * IRQ → Not used

The transmitter radio uses the same radio settings and address as the vehicle radio so that the two modules can communicate.

## ---

**Remote Potentiometer (Speed)**

Connections:

> * VCC → Remote Nano 5V  
> * GND → Remote Nano ground  
> * OUT → Remote Nano A0

The transmitter code reads this input as the raw speed/throttle value.

## ---

**Remote Potentiometer (Steering)**

Connections:

> * VCC → Remote Nano 5V  
> * GND → Remote Nano ground  
> * OUT → Remote Nano A1

The transmitter code reads this input as the raw steering value.

## ---

**Remote 9 V Battery**

Connections:

> * Positive → Remote Nano VIN  
> * Positive → Remote Nano ICSP-5V, according to the supplied net list  
> * Negative → Remote Nano ground and LED cathode

The ICSP-5V connection should be verified carefully. A raw 9 V battery should not normally be connected to a pin intended to carry regulated 5 V.

## ---

**Radio-Link Error LED**

Connections:

> * Cathode → Common remote-control ground  
> * Anode → Resistor pin2

The LED illuminates when the transmitter detects at least three consecutive failed radio transmissions.

## ---

**LED Series Resistor**

Connections:

> * pin1 → Remote Nano D4  
> * pin2 → LED anode

Resistance:

> * 220 Ω

The resistor limits the current through the red LED.

# ---

**4\. Documented Code**

## **4.1 Vehicle Motor/Receiver Nano Code**

### **Included Libraries**

`#include <Servo.h>`  
`#include <SPI.h>`  
`#include <RF24.h>`

The code uses:

> * Servo.h for servo control.  
> * SPI.h for communication with the nRF24L01.  
> * RF24.h for radio communication.

### ---

**Pin Assignments**

`const uint8_t MOTOR_LEFT_PIN = 5;`  
`const uint8_t MOTOR_REVERSE_PIN = 6;`  
`const uint8_t SERVO_PIN = 3;`  
`const uint8_t SPEED_POT_PIN = A0;`  
`const uint8_t STEERING_POT_PIN = A1;`  
`const uint8_t NRF_CE_PIN = 7;`  
`const uint8_t NRF_CSN_PIN = 8;`

The two motor pins control the two direction inputs of L9110 channel A:

> * D5 controls one motor direction.  
> * D6 controls the other motor direction.

The servo is connected to D3.  
The vehicle radio uses:

> * CE on D7.  
> * CSN on D8.  
> * Hardware SPI on D11, D12, and D13.

### ---

**Radio Packet Format**

`struct ControlPacket {`  
  `uint16_t speed;`  
  `uint16_t steering;`  
`};`

Each packet contains two unsigned 16-bit values:

> * speed: raw ADC value from 0 to 1023\.  
> * steering: raw ADC value from 0 to 1023\.

The sender and receiver must use exactly the same packet structure and field order.

### ---

**Radio Configuration**

The vehicle radio is configured with:

> * Address: "CAR01"  
> * Channel: 76  
> * Data rate: 1 Mbps  
> * Power level: low  
> * Automatic acknowledgements enabled  
> * Payload size equal to the packet structure size

The radio is placed into receive mode using:

`radio.startListening();`

### ---

**Radio Reception**

The readRadio() function checks for available packets and reads them from the nRF24L01.  
Packets are accepted only if both values are within the valid 10-bit ADC range:

`if (incoming.speed <= 1023 && incoming.steering <= 1023)`

When a valid packet is received:

> * The packet becomes the active remote-control command.  
> * The packet timestamp is updated.  
> * The radio link is considered valid until the timeout expires.

### ---

**Motor Control**

The throttleToMotor() function converts the raw throttle ADC value into signed PWM:

> * Positive values command one direction.  
> * Negative values command the other direction.  
> * Values near the midpoint are treated as neutral.

The configured center and deadband are:

`const int THROTTLE_CENTER = 512;`  
`const int THROTTLE_DEADBAND = 40;`

The motor is stopped when the input is within approximately 40 ADC counts of the center position.  
The writeMotor() function first sets both L9110 inputs low. It then applies PWM to only one input:

`digitalWrite(MOTOR_LEFT_PIN, LOW);`  
`digitalWrite(MOTOR_REVERSE_PIN, LOW);`

This ensures that the two direction inputs are not driven simultaneously during a direction change.

### ---

**Control Source Selection**

The receiver has three control states:

> 1. **Local control**  
>    Used before any valid radio packet has been received.  
> 2. **Radio control**  
>    Used while a valid packet has been received within the 300 ms timeout.  
> 3. **Radio lost**  
>    Used after a radio packet has been received but no fresh packet is available.

The timeout is:

`const unsigned long RADIO_PACKET_TIMEOUT_MS = 300;`

When radio control is lost, the motor is stopped. The code does not automatically switch back to the local throttle after radio control has been active.

### ---

**Motor Arming Safety**

The variable motorArmed prevents the motor from moving immediately after startup, a source change, or a radio-link failure.  
The motor must first see a neutral throttle command before it can move again. This helps prevent unexpected acceleration if the remote control is powered on with the throttle away from center.

### ---

**Steering Control**

The steering ADC value is mapped to a servo angle:

`steeringServo.write(`  
  `map(constrain(steeringRaw, 0, 1023), 0, 1023, 0, 180)`  
`);`

Therefore:

> * ADC value 0 commands approximately 0°.  
> * ADC value 512 commands approximately 90°.  
> * ADC value 1023 commands approximately 180°.

### ---

**Diagnostic Output**

The vehicle Nano sends diagnostic data over the serial interface at 115200 baud approximately every 500 ms.  
The output includes:

> * Active control source.  
> * Age of the last received packet.  
> * Throttle ADC value.  
> * Steering ADC value.  
> * Motor armed status.  
> * Applied motor PWM.

Example status fields include:  
`source=radio`  
`age_ms=20`  
`throttleADC=512`  
`steeringADC=510`  
`armed=yes`  
`motorPWM=0`

## ---

**4.2 Remote-Control/Transmitter Nano Code**

### **Included Libraries**

`#include <SPI.h>`  
`#include <RF24.h>`

The transmitter does not use the Servo library because it only reads potentiometers and transmits their values.

### ---

**Pin Assignments**

`const uint8_t SPEED_POT_PIN = A0;`  
`const uint8_t STEERING_POT_PIN = A1;`  
`const uint8_t NRF_CE_PIN = 7;`  
`const uint8_t NRF_CSN_PIN = 8;`  
`const uint8_t LINK_ERROR_LED_PIN = 4;`

The transmitter uses:

> * A0 for the speed potentiometer.  
> * A1 for the steering potentiometer.  
> * D7 for nRF24L01 CE.  
> * D8 for nRF24L01 CSN.  
> * D4 for the radio-link error LED.

### ---

**Transmission Packet**

The transmitter uses the same packet structure as the vehicle receiver:

`struct ControlPacket {`  
  `uint16_t speed;`  
  `uint16_t steering;`  
`};`

The potentiometer values are sent without scaling:

`packet.speed = (uint16_t)analogRead(SPEED_POT_PIN);`  
`packet.steering = (uint16_t)analogRead(STEERING_POT_PIN);`

Each value is normally between 0 and 1023\.

### ---

**Radio Configuration**

The transmitter uses the same settings as the vehicle receiver:

> * Address: "CAR01"  
> * Channel: 76  
> * Data rate: 1 Mbps  
> * Low transmit power  
> * Automatic acknowledgements enabled  
> * Fixed payload size matching ControlPacket

The transmitter opens the radio address for writing and stops listening:

`radio.openWritingPipe(RADIO_ADDRESS);`  
`radio.stopListening();`

### ---

**Transmission Rate**

Packets are transmitted every 20 ms:

`const unsigned long SEND_INTERVAL_MS = 20;`

This corresponds to a nominal transmission frequency of approximately 50 packets per second.

### ---

**Link-Failure Indication**

The transmitter uses a consecutive missed-acknowledgement counter:

`const uint8_t MISSED_ACK_LIMIT = 3;`

When a packet is acknowledged:

> * The missed-acknowledgement counter is cleared.  
> * The red LED is turned off.

When a packet is not acknowledged:

> * The counter increments.  
> * After three consecutive failures, the red LED is turned on.

The LED therefore indicates a likely loss of communication between the transmitter and vehicle receiver.

### ---

**Radio Initialization Retry**

If the transmitter cannot initialize its radio during startup, it retries once per second.  
This allows the system to recover from a temporary radio initialization problem without requiring an immediate reset.

### ---

**Diagnostic Output**

The transmitter sends serial diagnostic information at 115200 baud approximately every 500 ms.  
The output includes:

> * Current speed ADC value.  
> * Current steering ADC value.  
> * Radio initialization status.  
> * Whether the most recent packet received an acknowledgement.

Example fields include:  
`speedADC=512`  
`steeringADC=510`  
`radio=OK`  
`TX=ACK`

# ---

**5\. Review Items and Recommended Corrections**

The following items should be checked before assembling or powering the circuit:

> 1. **Vehicle trimmer wiring versus software**  
>    The wiring list connects the first trimmer to A1 and the second to A0, while the code defines A0 as speed and A1 as steering. Either swap the wiper connections or swap the software constants.  
> 2. **Vehicle D2 connection**  
>    The net list connects vehicle Nano D2 to the same net as the 5 V-connected trimmer terminals. This could place an I/O pin directly on the 5 V rail and should be corrected unless intentional.  
> 3. **Vehicle D1 to ICSP-GND connection**  
>    This connection is unusual and should be removed unless required by the actual board design.  
> 4. **Remote ICSP-5V connection**  
>    The remote Nano's ICSP-5V is connected to the 9 V battery positive terminal in the supplied net list. This should be verified and most likely removed. A raw 9 V supply must not be connected to a regulated 5 V rail.  
> 5. **nRF24L01 power decoupling**  
>    Add a local capacitor close to each nRF24L01 module, commonly decoupling capacitance in the 10–47 µF range in parallel with a 100 nF ceramic capacitor.  
> 6. **Motor supply noise**  
>    Consider adding suitable suppression capacitors at the DC motor terminals and ensuring that the motor current does not flow through thin logic-ground wiring.  
> 7. **Servo supply capability**  
>    The Nano 5 V regulator or USB supply may not be capable of reliably powering a servo under load. A separate regulated 5 V servo supply, with a common ground, may be preferable.