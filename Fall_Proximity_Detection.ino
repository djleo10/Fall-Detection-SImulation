
// ONLY BUZZER LED AND ULTRASOUND DETECTION
// // Pin definitions for Ultrasonic Sensor
// const int trigPin = 9;
// const int echoPin = 10;

// // Pin definitions for Buzzer
// const int buzzerPin = 43;

// // Pin definitions for 4-digit 7-segment display
// const int segmentPins[] = {34, 13, 8, 12, 35, 11, 36, 37}; // a, b, c, d, e, f, g, dp
// const int digitPins[] = {38, 39, 40, 41}; // D1, D2, D3, D4

// // Segment mapping for numbers 0-9 (common cathode)
// const byte digits[10] = {
//   0b00111111, // 0
//   0b00000110, // 1
//   0b01011011, // 2
//   0b01001111, // 3
//   0b01100110, // 4
//   0b01101101, // 5
//   0b01111101, // 6
//   0b00000111, // 7
//   0b01111111, // 8
//   0b01101111  // 9
// };

// // Distance thresholds (in cm)
// const int CRITICAL_DISTANCE = 20;
// const int WARNING_DISTANCE = 50;
// const int CAUTION_DISTANCE = 70;

// // Variables for display refresh
// unsigned long lastRefreshTime = 0;
// const int refreshInterval = 2; // Refresh each digit every 2 ms
// int currentDigit = 0; // Currently displayed digit
// int distanceToDisplay = 0; // Distance to show on the display

// void setup() {
//   // Setup for ultrasonic sensor
//   pinMode(trigPin, OUTPUT);
//   pinMode(echoPin, INPUT);

//   // Setup for buzzer
//   pinMode(buzzerPin, OUTPUT);

//   // Setup for 7-segment display
//   for (int i = 0; i < 8; i++) pinMode(segmentPins[i], OUTPUT);
//   for (int i = 0; i < 4; i++) pinMode(digitPins[i], OUTPUT);
// }

// int getDistance() {
//   digitalWrite(trigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(trigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trigPin, LOW);
  
//   long duration = pulseIn(echoPin, HIGH);
//   return (duration / 2) / 29.1; // Convert to cm
// }

// void displayDigit(int num, int digit) {
//   // Turn off all digits before switching
//   for (int i = 0; i < 4; i++) digitalWrite(digitPins[i], HIGH);

//   // Set the segments for the current number
//   byte segments = digits[num];
//   for (int i = 0; i < 8; i++) {
//     digitalWrite(segmentPins[i], segments & (1 << i));
//   }

//   // Activate the current digit (common cathode: set LOW)
//   digitalWrite(digitPins[digit], LOW);
// }

// void refreshDisplay() {
//   // Check if it's time to refresh the next digit
//   unsigned long currentTime = millis();
//   if (currentTime - lastRefreshTime >= refreshInterval) {
//     lastRefreshTime = currentTime;

//     // Update the current digit
//     int digitsToDisplay[4] = {
//       distanceToDisplay / 1000,         // Thousands place
//       (distanceToDisplay / 100) % 10,  // Hundreds place
//       (distanceToDisplay / 10) % 10,   // Tens place
//       distanceToDisplay % 10           // Ones place
//     };

//     displayDigit(digitsToDisplay[currentDigit], currentDigit);

//     // Move to the next digit
//     currentDigit = (currentDigit + 1) % 4;
//   }
// }

// // Custom noTone function to stop the buzzer
// void stopBuzzer(int frequency, int duration, int pause) {

//   noTone(buzzerPin);// Turn off buzzer
//   unsigned long startTime = millis();
  
//   while (millis() - startTime < duration + pause) {
//     refreshDisplay(); // Keep refreshing the display during the buzzing
//   }
// }

// void buzz(int frequency, int duration, int pause) {
//   tone(buzzerPin, frequency, duration); // Play sound
//   unsigned long startTime = millis();
  
//   while (millis() - startTime < duration + pause) {
//     refreshDisplay(); // Keep refreshing the display during the buzzing
//   }
// }

// void loop() {
//   int distance = getDistance();
//   distanceToDisplay = distance; // Update the display value

//   if (distance < CRITICAL_DISTANCE && distance >= 0) {
//     buzz(1000, 50, 50); // High frequency, short breaks
//   } 
//   else if (distance < WARNING_DISTANCE) {
//     buzz(800, 200, 200); // Medium frequency, medium breaks
//   }
//   else if (distance < CAUTION_DISTANCE) {
//     buzz(600, 500, 500); // Low frequency, long breaks
//   }
//   else {
//     stopBuzzer(0, 100000, 100000); // Ensure the buzzer is turned off when beyond CAUTION_DISTANCE
//   }

//   refreshDisplay(); // Continuously refresh the display
// }







// ONLY FALL 45 deg DETECTION
// #include <Wire.h>
// #include <MPU6050.h>  // Include the MPU6050 library

// MPU6050 mpu;
// const int buzzerPin = 43; // Define the buzzer pin

// void setup() {
//   Serial.begin(9600);
//   Wire.begin();
//   mpu.initialize();

//   if (mpu.testConnection()) {
//     Serial.println("MPU6050 connected successfully");
//   } else {
//     Serial.println("MPU6050 connection failed");
//   }

//   pinMode(buzzerPin, OUTPUT); // Initialize the buzzer pin as an output
// }

// void loop() {
//   int16_t ax, ay, az;
//   mpu.getAcceleration(&ax, &ay, &az);

//   // Calculate the angle (pitch angle in degrees)
//   float angle = atan2(ay, az) * 180.0 / PI;

//   // Print out accelerometer data and angle
//   Serial.print("X: "); Serial.print(ax);
//   Serial.print(" Y: "); Serial.print(ay);
//   Serial.print(" Z: "); Serial.print(az);
//   Serial.print(" Angle: "); Serial.println(angle);

//   // Check if angle exceeds 45 degrees and trigger buzzer
//   if (abs(angle) > 45) {
//     tone(buzzerPin, 1000, 50); // High-pitched alert sound
//   } else {
//     noTone(buzzerPin); // Turn off buzzer if angle is less than 45
//   }

//   delay(1000); // Delay to avoid serial buffer overload
// }




// COMBINATION
#include <Wire.h>
#include <MPU6050.h>  // Include MPU6050 library

// Pin assignments
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 43;  
const int LEDPin = 42;

// Display Pins
const int segmentPins[] = {34, 13, 8, 12, 35, 11, 36, 37}; // a, b, c, d, e, f, g, dp
const int digitPins[] = {38, 39, 40, 41}; // D1, D2, D3, D4
byte digits[10] = {B00111111, B00000110, B01011011, B01001111, B01100110, B01101101, B01111101, B00000111, B01111111, B01101111}; // Segment representation for 0-9

// Distance thresholds (in cm)
const int CRITICAL_DISTANCE = 20;
const int WARNING_DISTANCE = 50;
const int CAUTION_DISTANCE = 100;

// Variables for display refresh
unsigned long lastRefreshTime = 0;
const int refreshInterval = 2; // Refresh each digit every 2 ms
int currentDigit = 0;          // Currently displayed digit
int distanceToDisplay = 0;     // Distance to show on the display

// Timing for the 1000ms print interval
unsigned long lastPrintTime = 0; 
const int printInterval = 1000; // Print every 1000ms

// MPU6050 setup
MPU6050 mpu;
int ax, ay, az;  // Accelerometer values
int gx, gy, gz;  // roational  values
float pitch, roll, yaw;
float dt = 0.01; 
void setup() {
  // Setup for ultrasonic sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Setup for buzzer
  pinMode(buzzerPin, OUTPUT);

  // Setup for 7-segment display
  for (int i = 0; i < 8; i++) pinMode(segmentPins[i], OUTPUT);
  for (int i = 0; i < 4; i++) pinMode(digitPins[i], OUTPUT);

  // Start I2C communication and initialize MPU6050
  Wire.begin();
  mpu.initialize();
  
  // Initialize serial communication
  Serial.begin(9600);
  
  // Check if MPU is connected
  if (mpu.testConnection()) {
    Serial.println("MPU6050 connected successfully");
  } else {
    Serial.println("MPU6050 connection failed");
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  return (duration / 2) / 29.1; // Convert to cm
}

void displayDigit(int num, int digit) {
  // Turn off all digits before switching
  for (int i = 0; i < 4; i++) digitalWrite(digitPins[i], HIGH);

  // Set the segments for the current number
  byte segments = digits[num];
  for (int i = 0; i < 8; i++) {
    digitalWrite(segmentPins[i], segments & (1 << i));
  }

  // Activate the current digit (common cathode: set LOW)
  digitalWrite(digitPins[digit], LOW);
}

void refreshDisplay() {
  // Check if it's time to refresh the next digit
  unsigned long currentTime = millis();
  if (currentTime - lastRefreshTime >= refreshInterval) {
    lastRefreshTime = currentTime;

    // Update the current digit
    int digitsToDisplay[4] = {
      distanceToDisplay / 1000,         // Thousands place
      (distanceToDisplay / 100) % 10,  // Hundreds place
      (distanceToDisplay / 10) % 10,   // Tens place
      distanceToDisplay % 10           // Ones place
    };

    displayDigit(digitsToDisplay[currentDigit], currentDigit);

    // Move to the next digit
    currentDigit = (currentDigit + 1) % 4;
  }
}

// Custom noTone function to stop the buzzer
void stopBuzzer() {
  noTone(buzzerPin); // Turn off buzzer
  unsigned long startTime = millis();
  
  while (millis() - startTime <  500) {
    refreshDisplay(); // Keep refreshing the display during the buzzing
  }
}

void buzz(int frequency, int duration, int pause) {
  tone(buzzerPin, frequency, duration); // Play sound
  unsigned long startTime = millis();
  
  while (millis() - startTime < duration + pause) {
    refreshDisplay(); // Keep refreshing the display during the buzzing
  }
}

// Function to print the accelerometer data every 1000ms
void printAccelerometerData() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastPrintTime >= printInterval) {
    lastPrintTime = currentMillis;

    // Read accelerometer values
    mpu.getAcceleration(&ax, &ay, &az);
    // mpu.getRotation(&gx, &gy, &gz);
  
    // Calculate the pitch angle
    float angle = atan2(ay, az) * 180.0 / PI;  // Calculate tilt angle in degrees
    // Calculate the pitch and roll angles
    float pitch = atan2(ay, az) * 180.0 / PI;
    float roll = atan2(ax, az) * 180.0 / PI;
    
    // float yaw += gz * dt;
    
  
    // // Print the values to the Serial Monitor
    // Serial.print("X: "); Serial.print(ax);
    // Serial.print(" Y: "); Serial.print(ay);
    // Serial.print(" Z: "); Serial.print(az);
    // Serial.print(" Angle: "); Serial.println(angle);
    // Send data over Serial in a comma-separated format
    Serial.print(pitch);
    Serial.print(",");
    Serial.println(roll);
    // Serial.print(",");
    // Serial.println(yaw);

  }
}

void checkTilt() {
  // Read accelerometer values
  mpu.getAcceleration(&ax, &ay, &az);
  
  // Calculate the pitch angle
  float angle = atan2(ay, az) * 180.0 / PI;  // Calculate tilt angle in degrees
  
  // Trigger the buzzer based on angle thresholds
  if (abs(angle) > 45) {
    for (int i = 0; i < 5; i++) {  // Increase repetition for a more urgent signal
      buzz(1200, 50, 20); // High frequency, very short beeps with minimal pauses
      digitalWrite(LEDPin, HIGH); // Turn on the red LED
      delay(50);                     // Keep it on for the same duration as the beep
      digitalWrite(LEDPin, LOW);  // Turn off the red LED
      delay(20);                     // Pause between blinks
    }
  } else if (abs(angle) > 30) {
    buzz(800, 50, 15); // Medium frequency, medium beeps for moderate tilt
    digitalWrite(LEDPin, LOW);  // Turn off the red LED
  } else if (abs(angle) > 20) {
    buzz(600, 400, 300); // Low frequency, slower beeps for small tilt
  } else {
    stopBuzzer(); // Stop the buzzer when the tilt is small enough
    digitalWrite(LEDPin, LOW);  // Turn off the red LED
  }
}

void loop() {
  int distance = getDistance();
  distanceToDisplay = distance; // Update the display value

  if (distance < CRITICAL_DISTANCE && distance >= 0) {
    buzz(1000, 50, 50); // High frequency, short breaks
  } 
  else if (distance < WARNING_DISTANCE) {
    buzz(800, 200, 200); // Medium frequency, medium breaks
  }
  else if (distance < CAUTION_DISTANCE) {
    buzz(600, 500, 500); // Low frequency, long breaks
  }
  else {
    stopBuzzer(); // Ensure the buzzer is turned off when beyond CAUTION_DISTANCE
  }

  // Print accelerometer data every 1000ms
  printAccelerometerData();

  checkTilt(); // Check the MPU tilt every loop iteration
  
  refreshDisplay(); // Continuously refresh the display
}