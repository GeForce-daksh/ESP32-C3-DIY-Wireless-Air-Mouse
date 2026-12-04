#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <HijelHID_BLEMouse.h>
#include <math.h>

HijelBLEMouse bleMouse("DIY Air Mouse", "MaxturboDIY");
Adafruit_MPU6050 mpu;

// Pins (ESP32-C3)
const int PIN_SDA = 8;
const int PIN_SCL = 9;

const int PIN_LEFT_BTN  = 2;
const int PIN_RIGHT_BTN = 3;

const int PIN_ENC_A  = 4;
const int PIN_ENC_B  = 5;
const int PIN_ENC_SW = 6;

// Tuning values
float spdScale    = 10.0f;
float driftThresh = 0.04f;
float alpha       = 0.35f;

// Calibration & filter state
float biasX = 0.0f;
float biasY = 0.0f;
float filtX = 0.0f;
float filtY = 0.0f;

// Sub-pixel leftover so slow motion doesn't stutter
float remX = 0.0f;
float remY = 0.0f;

// Input tracking
bool prevLeft  = HIGH;
bool prevRight = HIGH;
bool prevMid   = HIGH;

uint8_t prevEncAB = 0;
int encSteps = 0;


void runGyroCalibration() {
  sensors_event_t acc, gyro, temp;
  const int N = 600;
  double sumX = 0.0;
  double sumY = 0.0;

  Serial.println("Calibrating gyro, do not move...");
  delay(800);

  for (int i = 0; i < N; i++) {
    mpu.getEvent(&acc, &gyro, &temp);
    sumX += gyro.gyro.x;
    sumY += gyro.gyro.y;
    delay(2);
  }

  biasX = (float)(sumX / N);
  biasY = (float)(sumY / N);
  filtX = 0.0f;
  filtY = 0.0f;

  Serial.println("Gyro ready");
}


int readScrollDelta() {
  uint8_t nowAB = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  int scrollOut = 0;

  if (nowAB != prevEncAB) {
    uint8_t transition = (prevEncAB << 2) | nowAB;

    // CW transitions
    if (transition == 0b0001 || transition == 0b0111 ||
        transition == 0b1110 || transition == 0b1000) {
      encSteps++;
    }
    // CCW transitions
    else if (transition == 0b0010 || transition == 0b1011 ||
             transition == 0b1101 || transition == 0b0100) {
      encSteps--;
    }

    prevEncAB = nowAB;

    // 4 detents/pulses per physical notch on most encoders
    if (encSteps >= 4) {
      scrollOut = 1;
      encSteps = 0;
    } else if (encSteps <= -4) {
      scrollOut = -1;
      encSteps = 0;
    }
  }

  return scrollOut;
}


void handleMouseButtons() {
  bool lNow = digitalRead(PIN_LEFT_BTN);
  if (lNow != prevLeft) {
    bleMouse.setButton(MouseButton::Left, lNow == LOW);
    prevLeft = lNow;
  }

  bool rNow = digitalRead(PIN_RIGHT_BTN);
  if (rNow != prevRight) {
    bleMouse.setButton(MouseButton::Right, rNow == LOW);
    prevRight = rNow;
  }

  bool mNow = digitalRead(PIN_ENC_SW);
  if (mNow != prevMid) {
    delay(5);
    mNow = digitalRead(PIN_ENC_SW);
    if (mNow != prevMid) {
      bleMouse.setButton(MouseButton::Middle, mNow == LOW);
      prevMid = mNow;
    }
  }
}


void updateCursorFromGyro() {
  sensors_event_t acc, gyro, temp;
  mpu.getEvent(&acc, &gyro, &temp);

  float rawX = gyro.gyro.x - biasX;
  float rawY = gyro.gyro.y - biasY;

  filtX = alpha * rawX + (1.0f - alpha) * filtX;
  filtY = alpha * rawY + (1.0f - alpha) * filtY;

  float gx = (fabs(filtX) < driftThresh) ? 0.0f : filtX;
  float gy = (fabs(filtY) < driftThresh) ? 0.0f : filtY;

  remX += gy * spdScale;
  remY += gx * spdScale;

  int moveX = (int)remX;
  int moveY = (int)remY;

  if (moveX != 0 || moveY != 0) {
    bleMouse.move(moveX, moveY);
    remX -= moveX;
    remY -= moveY;
  }

  if (gx == 0.0f && gy == 0.0f) {
    remX *= 0.5f;
    remY *= 0.5f;
  }
}


void setup() {
  Serial.begin(115200);

  pinMode(PIN_LEFT_BTN, INPUT_PULLUP);
  pinMode(PIN_RIGHT_BTN, INPUT_PULLUP);
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);

  prevEncAB = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);

  if (!mpu.begin()) {
    Serial.println("MPU6050 init failed");
    while (true) {
      delay(100);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

  runGyroCalibration();

  Serial.println("Starting BLE mouse...");
  bleMouse.begin();
  Serial.println("Ready");
}


void loop() {
  if (!bleMouse.isPaired()) {
    remX = 0.0f;
    remY = 0.0f;
    delay(50);
    return;
  }

  updateCursorFromGyro();
  handleMouseButtons();

  int scroll = readScrollDelta();
  if (scroll != 0) {
    bleMouse.addScroll(scroll);
  }

  delay(2);
}