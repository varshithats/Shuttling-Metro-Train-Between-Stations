# Shuttling Metro Train Between Stations

An embedded systems project that automates a metro train shuttling between two stations. It uses an Arduino Uno, an L298 motor driver and IR sensors, with an I2C LCD for status display.

## Components Used
- Arduino Uno
- L298 motor driver board
- DC motors with wheels
- 2 IR sensors (passenger entry and exit)
- 16x2 I2C LCD display
- Batteries and jumper wires

## Working
1. **Setup:** Connect the IR sensors, LCD module, LCD display, L298 motor driver and batteries to the Arduino Uno using jumper wires.
2. **Programming:** Upload the code to the Arduino to control the sensors and motors.
3. **Testing:** Check that the sensors count passengers accurately and the motors respond.
4. **Final assembly:** Integrate all parts into a working shuttling metro train.

The train starts at Station 1, travels to Station 2, stops for a set time, then returns. The cycle repeats while the LCD shows the passenger count.

## Pin Connections

| Component | Arduino Pin |
|---|---|
| Motor 1 (IN1, IN2) | 8, 9 |
| Motor 2 (IN3, IN4) | 10, 11 |
| Motor 3 (IN5, IN6) | 12, 13 |
| Motor 4 (IN7, IN8) | 14, 15 |
| IR sensor (entering) | 2 |
| IR sensor (exiting) | 3 |
| LCD (I2C) | SDA, SCL (address 0x27) |

## Settings
- Travel time between stations: 5000 ms
- Stop duration at each station: 9000 ms

## Advantages
- Reduced wait times and higher frequency
- Improved capacity and efficiency
- Less traffic congestion and environmental benefits
- Better accessibility and coverage
- Cost-effective
- Reliable and predictable service

## Applications
- High-frequency urban commuting
- Airport connections
- City center shuttle services
- Integration with multi-modal transport
- Tourist and sightseeing services
- Sustainable urban development

## Future Scope
- Fully automated and smart train operation
- Greener technologies
- Expanded networks to underserved areas
- Integration with buses, trams and ride-sharing
- Better accessibility for all passengers
- Role in future smart cities

## How to Run
1. Install the Arduino IDE.
2. Install the **LiquidCrystal_I2C** library (Sketch → Include Library → Manage Libraries).
3. Open `metro_train.ino`.
4. Select **Arduino Uno** and your port, then click **Upload**.
5. If the LCD stays blank, change the I2C address from `0x27` to `0x3F`.

## Files
- `metro_train.ino`: Arduino source code
- `Shuttling Metro Train Between Stations Mini Project Report.pdf`: full project report

## Project Domain
Embedded Systems

![Metro Train](train.jpg)

## Flow Chart
![Flow Chart](flowchart.jpg)

## Hardware
![IR Sensor](irsensor.jpg)
![L298 Motor Driver](l298.jpg)
![LCD](lcd.jpg)
