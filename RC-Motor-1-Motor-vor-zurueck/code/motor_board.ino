#include <Servo.h>
#include <SPI.h>
#include <RF24.h>

// One motor on L9110 channel A. D5 and D6 are its TWO direction inputs,
// not outputs for two separate motors.
const uint8_t MOTOR_LEFT_PIN = 5;     // L9110 A-IA
const uint8_t MOTOR_REVERSE_PIN = 6;  // L9110 A-IB
const uint8_t SERVO_PIN = 3;
const uint8_t SPEED_POT_PIN = A0;
const uint8_t STEERING_POT_PIN = A1;
const uint8_t NRF_CE_PIN = 7;
const uint8_t NRF_CSN_PIN = 8;

RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);
const byte RADIO_ADDRESS[6] = "CAR01";
const uint8_t RADIO_CHANNEL = 76;

// Must match the sender. Speed is a raw ADC value: center is stopped.
struct ControlPacket {
  uint16_t speed;
  uint16_t steering;
};

const unsigned long RADIO_PACKET_TIMEOUT_MS = 300;
const unsigned long CONTROL_INTERVAL_MS = 20;
const int THROTTLE_CENTER = 512;
const int THROTTLE_DEADBAND = 40;

Servo steeringServo;
ControlPacket remoteControl = {512, 512};
bool radioReady = false;
bool haveRemotePacket = false;
bool motorArmed = false;
// 0 = no usable control, 1 = local (before any radio packet), 2 = radio.
uint8_t lastSource = 0;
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

// Signed PWM: positive is one direction, negative is the other.
int throttleToMotor(int raw) {
  raw = constrain(raw, 0, 1023);
  if (raw > THROTTLE_CENTER + THROTTLE_DEADBAND) {
    return map(raw, THROTTLE_CENTER + THROTTLE_DEADBAND, 1023, 0, 255);
  }
  if (raw < THROTTLE_CENTER - THROTTLE_DEADBAND) {
    return -map(raw, THROTTLE_CENTER - THROTTLE_DEADBAND, 0, 0, 255);
  }
  return 0;
}

void writeMotor(int pwm) {
  // Equal LOW inputs stop the motor. Stop both inputs before reversing.
  digitalWrite(MOTOR_LEFT_PIN, LOW);
  digitalWrite(MOTOR_REVERSE_PIN, LOW);
  if (pwm > 0) {
    analogWrite(MOTOR_LEFT_PIN, pwm);
  } else if (pwm < 0) {
    analogWrite(MOTOR_REVERSE_PIN, -pwm);
  }
}

void setup() {
  Serial.begin(115200);
  // Output latches are LOW before switching the pins to outputs.
  digitalWrite(MOTOR_LEFT_PIN, LOW);
  digitalWrite(MOTOR_REVERSE_PIN, LOW);
  pinMode(MOTOR_LEFT_PIN, OUTPUT);
  pinMode(MOTOR_REVERSE_PIN, OUTPUT);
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

  bool remoteFresh = radioReady && haveRemotePacket &&
                     (now - lastRemotePacketMs <= RADIO_PACKET_TIMEOUT_MS);
  // Local knobs work only until the first valid radio packet. Once radio
  // control was active, losing it stops the motor; it never auto-switches
  // to an unexpectedly positioned local throttle.
  uint8_t source = remoteFresh ? 2 : (haveRemotePacket ? 0 : 1);
  if (source != lastSource) motorArmed = false;
  lastSource = source;

  int throttleRaw = source == 2 ? remoteControl.speed :
                    (source == 1 ? analogRead(SPEED_POT_PIN) : THROTTLE_CENTER);
  int steeringRaw = source == 2 ? remoteControl.steering :
                    (source == 1 ? analogRead(STEERING_POT_PIN) : 512);
  int requestedPwm = source ? throttleToMotor(throttleRaw) : 0;
  // After startup, loss of link, or a source change, require neutral
  // before allowing the motor to move again.
  if (source == 0) motorArmed = false;
  else if (requestedPwm == 0) motorArmed = true;
  int appliedPwm = motorArmed ? requestedPwm : 0;
  writeMotor(appliedPwm);
  steeringServo.write(map(constrain(steeringRaw, 0, 1023), 0, 1023, 0, 180));

  if (now - lastDiagnosticMs >= 500) {
    lastDiagnosticMs = now;
    Serial.print(F("[Motor-Nano] source="));
    Serial.print(source == 2 ? F("radio") : (source == 1 ? F("local") : F("radio lost")));
    Serial.print(F(" age_ms="));
    Serial.print(haveRemotePacket ? now - lastRemotePacketMs : 0xFFFFFFFFUL);
    Serial.print(F(" throttleADC=")); Serial.print(throttleRaw);
    Serial.print(F(" steeringADC=")); Serial.print(steeringRaw);
    Serial.print(F(" armed=")); Serial.print(motorArmed ? F("yes") : F("no"));
    Serial.print(F(" motorPWM=")); Serial.println(appliedPwm);
  }
}
