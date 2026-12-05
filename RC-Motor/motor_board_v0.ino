#include <Servo.h>
#include <SPI.h>
#include <RF24.h>

// Pin assignment from the current circuit
const uint8_t MODE_PIN = 2;       // LOW: servo + one motor; HIGH: two motors
const uint8_t SERVO_PIN = 3;
const uint8_t MOTOR_LEFT_PIN = 5; // L9110 A-IA
const uint8_t MOTOR_RIGHT_PIN = 6; // L9110 B-IB
const uint8_t SPEED_POT_PIN = A0;
const uint8_t STEERING_POT_PIN = A1;
const uint8_t NRF_CE_PIN = 7;
const uint8_t NRF_CSN_PIN = 8;

// The other nRF24L01 board must use the same address, channel, data rate,
// and payload format: two raw 10-bit ADC values (speed, steering).
RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);
const byte RADIO_ADDRESS[6] = "CAR01";
const uint8_t RADIO_CHANNEL = 76;

struct ControlPacket {
  uint16_t speed;
  uint16_t steering;
};

const unsigned long RADIO_PACKET_TIMEOUT_MS = 1500;
const unsigned long CONTROL_INTERVAL_MS = 20;
const int ADC_MAX_VALUE = 890;

Servo steeringServo;
ControlPacket remoteControl = {0, 512};
bool radioReady = false;
bool haveRemotePacket = false;
unsigned long lastRemotePacketMs = 0;
unsigned long lastControlMs = 0;
unsigned long lastDiagnosticMs = 0;

void readRadio() {
  if (!radioReady) return;
  while (radio.available()) {
    ControlPacket incoming;
    radio.read(&incoming, sizeof(incoming));
    if (incoming.speed <= 1023 && incoming.steering <= 1023) {
      remoteControl = incoming;
      haveRemotePacket = true;
      lastRemotePacketMs = millis();
    }
  }
}
int scaleRawValueTo(int rawValue, int maxValue) {
  return map(constrain(rawValue, 0, ADC_MAX_VALUE), 0, ADC_MAX_VALUE, 0, maxValue);
}

void writeMotor(uint8_t pin, int scaledSpeed) {
  // Current L9110 wiring uses one PWM input per motor channel, so this is
  // forward-only speed control. Zero is stopped; ADC_MAX_VALUE is full PWM.
  analogWrite(pin, scaledSpeed);
}

void writeServo(int rawAngle) {

}

void setup() {
  Serial.begin(115200);
  Serial.println(F("[Motor-Nano] Start; Serial 115200"));
  pinMode(MODE_PIN, INPUT); // jumper selects GND or VIN; do not drive D2
  pinMode(MOTOR_LEFT_PIN, OUTPUT);
  pinMode(MOTOR_RIGHT_PIN, OUTPUT);
  writeMotor(MOTOR_LEFT_PIN, 0);
  writeMotor(MOTOR_RIGHT_PIN, 0);
  steeringServo.attach(SERVO_PIN);
  steeringServo.write(90);

  radioReady = radio.begin();
  Serial.print(F("[Motor-Nano] nRF24 init: "));
  Serial.println(radioReady ? F("OK") : F("ERROR"));
  if (radioReady) {
    radio.setChannel(RADIO_CHANNEL);
    radio.setDataRate(RF24_1MBPS);
    radio.setPALevel(RF24_PA_LOW);
    radio.setAutoAck(true);
    radio.setPayloadSize(sizeof(ControlPacket));
    radio.openReadingPipe(1, RADIO_ADDRESS);
    radio.startListening();
  }
}

void loop() {
  readRadio();
  unsigned long now = millis();
  if (now - lastControlMs < CONTROL_INTERVAL_MS) return;
  lastControlMs = now;

  // Use the radio source while fresh packets arrive; otherwise use the local pots.
  bool remoteActive = radioReady && haveRemotePacket &&
                      (now - lastRemotePacketMs <= RADIO_PACKET_TIMEOUT_MS);
  int speedRaw = remoteActive ? remoteControl.speed : analogRead(SPEED_POT_PIN);
  int speedScaled = scaleRawValueTo(speedRaw, 255); 

  int steeringRaw = remoteActive ? remoteControl.steering : analogRead(STEERING_POT_PIN);
  int steeringScaled = scaleRawValueTo(steeringRaw, 180); 

  int angle; int left; int right;

  // D2 LOW: one motor plus servo steering. D2 HIGH: differential two-motor steering.
  if (digitalRead(MODE_PIN) == LOW) {
    left = speedScaled; 
    right = speedScaled;
    angle = steeringScaled;
  } else {
    left = constrain((long)speedScaled + ((long)steeringScaled - 90), 0, 255);
    right = constrain((long)speedScaled - ((long)steeringScaled - 90), 0, 255);
    angle = 90;
      }
    writeMotor(MOTOR_LEFT_PIN, left);
    writeMotor(MOTOR_RIGHT_PIN, right);
    steeringServo.write(angle);
    
      if (now - lastDiagnosticMs >= 500) {
    lastDiagnosticMs = now;
    Serial.print(F("[Motor-Nano] mode="));
    Serial.print(digitalRead(MODE_PIN) == LOW ? F("servo+motor") : F("2 motors"));
    Serial.print(F(" radio=")); Serial.print(radioReady ? F("OK") : F("ERROR"));
    Serial.print(F(" source=")); Serial.print(remoteActive ? F("radio") : F("local"));
    Serial.print(F(" packageAge_ms="));
    Serial.print(haveRemotePacket ? (now - lastRemotePacketMs) : 0xFFFFFFFFUL);
    Serial.print(F(" speedADC=")); Serial.print(speedRaw);
    Serial.print(F(" steeringADC=")); Serial.print(steeringRaw);
    Serial.print(F(" servoAngle=")); Serial.print(angle);
    Serial.print(F(" motorLeft=")); Serial.print(left);
    Serial.print(F(" motorRight=")); Serial.println(right);
      }
}
