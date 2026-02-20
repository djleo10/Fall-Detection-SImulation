import processing.serial.*;
import java.awt.event.KeyEvent;
import java.io.IOException;
Serial myPort;
String data = "";
float roll = 0, pitch = 0, yaw = 0; // Initialize rotation angles


void setup() {
  size(1280, 720, P3D); // 3D canvas with HD resolution
  //print(Serial.list());
  String portName = "/dev/tty.usbmodem12101";
  myPort = new Serial(this, portName, 9600); 
  myPort.bufferUntil('\n'); // Read until newline character
}
void draw() {
  background(233); // Light gray background
  
  // Display roll and pitch values
  fill(0); // Black text
  textSize(20);
  text("Pitch: " + nf(pitch, 1, 2) + "°", 20, height - 40); 
  text("Roll: " + nf(roll, 1, 2) + "°", 20, height - 20);
  
  // Translate to center for 3D object positioning
  translate(width / 2, height / 2, 0);

  // Apply rotation based on MPU6050 data
  rotateZ(radians(-pitch)); // Rotate around X-axis for pitch
  rotateX(radians(roll));   // Rotate around Z-axis for roll
  drawWheelchair();
}
void drawWheelchair() {
  noStroke();
  
  // Draw the wheelchair seat (box)
  fill(150, 150, 150);  // Light gray for the seat
  pushMatrix();
  translate(8.5, 0, 0);  // Position the seat
  box(80, 20, 120);     // Seat dimensions (width, height, depth)
  popMatrix();
  
  // Draw the wheelchair torso rest (box)
  fill(150, 10, 10);  // Light gray for the seat
  pushMatrix();
  translate(8.5, -50, -50);  // Position the seat
  box(80, 80, 20);     // Seat dimensions (width, height, depth)
  popMatrix();
  
  // Draw the wheelchair wheels
  fill(0, 0, 0); // Black color for wheels
  
  // Adjusting wheel sizes
  float frontWheelRadius = 20;  // Smaller front wheels
  float backWheelRadius = 50;   // Larger back wheels
  
  // Front-left wheel (smaller)
  pushMatrix();
  translate(-60, 30, 30);  // Position the wheel
  rotateY(HALF_PI);  // Rotate the wheel by 90 degrees
  cylinder(frontWheelRadius, 20); // Smaller front wheel
  popMatrix();

  // Front-right wheel (smaller)
  pushMatrix();
  translate(60, 30, 30);
  rotateY(HALF_PI);
  cylinder(frontWheelRadius, 20); // Smaller front wheel
  popMatrix();

  // Back-left wheel (larger)
  pushMatrix();
  translate(-60, -30, -30);  // Position the wheel
  rotateY(HALF_PI );  // Rotate the wheel by 90 degrees
  cylinder(backWheelRadius, 20); // Larger back wheel
  popMatrix();

  // Back-right wheel (larger)
  pushMatrix();
  translate(60, -30, -30);
  rotateY(HALF_PI );
  cylinder(backWheelRadius, 20); // Larger back wheel
  popMatrix();
}




// Function to draw a cylinder (to represent wheels)
void cylinder(float r, float h) {
  beginShape(QUAD_STRIP);
  float angleStep = TWO_PI / 30;
  for (float angle = 0; angle < TWO_PI; angle += angleStep) {
    float x0 = r * cos(angle);
    float y0 = r * sin(angle);
    float x1 = r * cos(angle + angleStep);
    float y1 = r * sin(angle + angleStep);
    
    vertex(x0, y0, 0);
    vertex(x1, y1, 0);
    
    vertex(x0, y0, h);
    vertex(x1, y1, h);
  }
  endShape(CLOSE);
}
// Draw X, Y, Z axes for orientation
void drawAxis(float len) {
  strokeWeight(2);

  // X-axis (red)
  stroke(255, 0, 0);
  line(0, 0, 0, len, 0, 0);

  // Y-axis (green)
  stroke(0, 255, 0);
  line(0, 0, 0, 0, len, 0);

  // Z-axis (blue)
  stroke(0, 0, 255);
  line(0, 0, 0, 0, 0, len);
}

// Serial event to process incoming MPU6050 data
void serialEvent(Serial myPort) { 
  // Read data from the serial port
  data = myPort.readStringUntil('\n');
  
  if (data != null) {
    data = trim(data); // Remove extra spaces
    String[] lines = split(data, '\n'); // Handle multiline input

    for (String line : lines) {
      if (line.contains(",")) { // Process pitch, roll data
        String[] angles = split(line, ',');
        if (angles.length == 2) { // Ensure valid pitch and roll data
          pitch = float(angles[0].trim()); // Parse pitch
          roll = float(angles[1].trim());  // Parse roll
        }
      }
    }
  }
}
