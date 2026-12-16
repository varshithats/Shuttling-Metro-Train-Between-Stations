#include <LiquidCrystal_I2C.h> 
LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust the I2C address if needed 
// L298N Motor Driver Pins 
#define MOTOR_IN1 8  
// Motor 1 forward 
#define MOTOR_IN2 9  // Motor 1 reverse 
#define MOTOR_IN3 10 // Motor 2 forward 
#define MOTOR_IN4 11 // Motor 2 reverse 
#define MOTOR_IN5 12 // Motor 3 forward 
#define MOTOR_IN6 13 // Motor 3 reverse 
#define MOTOR_IN7 14 // Motor 4 forward 
#define MOTOR_IN8 15 // Motor 4 reverse 
// IR Sensor Pins (Optional) 
#define IR_SENSOR_IN 2  // IR sensor for passengers entering 
#define IR_SENSOR_OUT 3 // IR sensor for passengers exiting 
// Timing 
unsigned long travelTime = 5000;  // Time to travel between stations (in milliseconds) 
unsigned long stopDuration = 9000; // Time stopped at each station (in milliseconds) 
// Variables 
bool atStation1 = true;    // Starts at Station 1 
int passengerCount = 0;    // Tracks total passenger count 
void setup() { 
// Initialize LCD 
lcd.init(); 
lcd.backlight(); 
lcd.setCursor(0, 0); 
lcd.print("Initializing..."); 
delay(2000); 
// Setup Motor Pins 
pinMode(MOTOR_IN1, OUTPUT); 
pinMode(MOTOR_IN2, OUTPUT); 
pinMode(MOTOR_IN3, OUTPUT); 
pinMode(MOTOR_IN4, OUTPUT); 
pinMode(MOTOR_IN5, OUTPUT); 
pinMode(MOTOR_IN6, OUTPUT); 
pinMode(MOTOR_IN7, OUTPUT); 
pinMode(MOTOR_IN8, OUTPUT); 
stopMotors(); // Ensure motors are stopped initially 
// Setup IR Sensor Pins 
pinMode(IR_SENSOR_IN, INPUT); 
pinMode(IR_SENSOR_OUT, INPUT); 
 lcd.clear(); 
} 
void loop() { 
  if (atStation1) { 
    displayStationInfo("MANDYA"); 
    monitorIR(); 
    delay(stopDuration);  // Wait at Station 1 
    // Move to Station 2 (All motors forward) 
    lcd.clear(); 
    lcd.setCursor(0, 0); 
    lcd.print("TUMKUR"); 
    moveForward();  // Move all motors forward 
    delay(travelTime);  // Travel time between stations 
    stopMotors(); 
    atStation1 = false; // Now at Station 2 
  } else { 
    displayStationInfo("TUMKUR"); 
    monitorIR(); 
    delay(stopDuration);  // Wait at Station 2 
// Move to Station 1 (All motors backward) 
    lcd.clear(); 
    lcd.setCursor(0, 0); 
    lcd.print("Moving to MANDYA..."); 
    moveBackward();  // Move all motors backward 
    delay(travelTime);  // Travel time between stations 
    stopMotors(); 
    atStation1 = true; // Now at Station 1 
  } 
} 
// Function to monitor IR sensors for passenger count 
void monitorIR() { 
  if (digitalRead(IR_SENSOR_IN) == LOW) { // Passenger entering 
    passengerCount++; 
    updatePassengerCount(); 
    delay(200); // Debounce delay 
  } 
  if (digitalRead(IR_SENSOR_OUT) == LOW) { // Passenger exiting 
    if (passengerCount > 0) passengerCount--; 
    updatePassengerCount(); 
    delay(200); // Debounce delay 
  } 
} 
// Function to update passenger count on LCD 
void updatePassengerCount() { 
  lcd.setCursor(0, 1); 
  lcd.print("Passengers: ");
lcd.print(passengerCount); 
lcd.print("   "); // Clear any trailing digits 
} 
// Function to display station information on LCD 
void displayStationInfo(String stationName) { 
lcd.setCursor(0, 0); 
lcd.print("At "); 
lcd.print(stationName); 
lcd.print("    "); // Clear trailing text 
updatePassengerCount(); 
} 
// Function to move train forward (toward Station 2) 
void moveForward() { 
// Move all motors forward 
digitalWrite(MOTOR_IN1, HIGH);  // Motor 1 forward 
digitalWrite(MOTOR_IN2, LOW);   // Motor 1 reverse 
digitalWrite(MOTOR_IN3, HIGH);  // Motor 2 forward 
digitalWrite(MOTOR_IN4, LOW);   // Motor 2 reverse 
digitalWrite(MOTOR_IN5, HIGH);  // Motor 3 forward 
digitalWrite(MOTOR_IN6, LOW);   // Motor 3 reverse 
digitalWrite(MOTOR_IN7, HIGH);  // Motor 4 forward 
digitalWrite(MOTOR_IN8, LOW);   // Motor 4 reverse 
} 
// Function to move train backward (toward Station 1) 
void moveBackward() { 
// Move all motors backward 
digitalWrite(MOTOR_IN1, LOW);   // Motor 1 reverse 
digitalWrite(MOTOR_IN2, HIGH);  // Motor 1 forward 
digitalWrite(MOTOR_IN3, LOW);   // Motor 2 reverse 
digitalWrite(MOTOR_IN4, HIGH);  // Motor 2 forward 
digitalWrite(MOTOR_IN5, LOW);   // Motor 3 reverse 
digitalWrite(MOTOR_IN6, HIGH);  // Motor 3 forward 
digitalWrite(MOTOR_IN7, LOW);   // Motor 4 reverse 
digitalWrite(MOTOR_IN8, HIGH);  // Motor 4 forward 
} 
// Function to stop all motors 
void stopMotors() { 
digitalWrite(MOTOR_IN1, LOW); 
digitalWrite(MOTOR_IN2, LOW); 
digitalWrite(MOTOR_IN3, LOW); 
digitalWrite(MOTOR_IN4, LOW); 
digitalWrite(MOTOR_IN5, LOW); 
digitalWrite(MOTOR_IN6, LOW); 
digitalWrite(MOTOR_IN7, LOW); 
digitalWrite(MOTOR_IN8, LOW); 
}
