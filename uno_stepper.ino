#include <Wire.h>
#include <MPU6050.h>  // Include the MPU6050 library
#include <Stepper.h>  // Include the Stepper motor library

MPU6050 mpu;

// Stepper motor configuration

const int stepsPerRevolution = 500;  // change this to fit the number of steps per revolution
// for your motor


// initialize the stepper library on pins 8 through 11:
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

int stepCount = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 connected successfully");
  } else {
    Serial.println("MPU6050 connection failed");
  }

  // Initialize the stepper motor speed (60 RPM)
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Calculate the angle (pitch angle in degrees)
  float angle = atan2(ay, az) * 180.0 / PI;
  float angleX = -(atan2(ax, az) * 180.0 / PI);

  // Print out accelerometer data and angle
  Serial.print("X: "); Serial.print(ax);
  Serial.print(" Y: "); Serial.print(ay);
  Serial.print(" Z: "); Serial.print(az);
  Serial.print(" Angle: "); Serial.print(angle);
  Serial.print(" AngleX: "); Serial.println(angleX);

  // Check if the X-axis angle is within 20-30 degrees
  // if (angleX > 20 && angleX < 30) {
  //   Serial.println("AngleX within range! Spinning motor at 60 RPM...");
  //   myStepper.step(stepsPerRevolution ); // Spin stepper one full revolution per second
  // } else {
  //   Serial.println("AngleX out of range. Motor stopped.");
  // }

  if (angleX > 20 && angleX < 30) {
    Serial.println("Y-axis low: Motor moving forward...");
    int sensorReading = 300;
    // map it to a range from 0 to 100:
    int motorSpeed = map(sensorReading, 0, 1023, 0, 100);
    // set the motor speed:
    if (motorSpeed > 0) {
      myStepper.setSpeed(motorSpeed);
      // step 1/100 of a revolution:
      myStepper.step(stepsPerRevolution / 10);
    }

  } else if (angleX > 30 && angleX < 50) {
    Serial.println("Y-axis high: Motor moving backward...");
    int sensorReading = 300;
    // map it to a range from 0 to 100:
    int motorSpeed = map(sensorReading, 0, 1023, 0, 100);
    // set the motor speed:
    if (motorSpeed > 0) {
      myStepper.setSpeed(motorSpeed);
      // step 1/100 of a revolution:
      myStepper.step(stepsPerRevolution / 10);
    }
                   // Small delay for stability
  } else {
    Serial.println("Y-axis within range: Motor stopped.");
  }

  delay(1000); // Delay to avoid serial buffer overload
}



