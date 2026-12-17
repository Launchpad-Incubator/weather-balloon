# Pinouts

3.3V goes to positive bus on breadboard
GND goes to negative bus on breadboard

## BMP280

### On breadboard

GND is BMP280 black wire
VIN (3.3V) is BMP280 red wire

### On Arduino

A4 is BMP280 blue wire
A5 is BMP280 yellow wire

## GPS

### Orientation

GPS front is side with light on it, back is side with UBlox chip (square thingy)

### On Arduino

3rd pin from the right of GPS goes to D7
4th pin from the right of GPS goes to D8
LEAVE 5TH PIN UNCONNECTED!!!

### On breadboard

VIN (3.3V) goes to rightmost pin of GPS
GND goes to 2nd pin from the right of GPS

## DHT22

### Orientation

DHT22 front is side with grills on it
The 4 pins with the grills lining up in between them are 1-4
Look at the front of the DHT22, and the 1st pin there is pin 1

### On breadboard

VIN (3.3V) goes to Pin 1 on DHT22
GND goes to Pin 4 on DHT22
(No pin 3 usage)
Place a 10K Ohm resistor between pins 1 & 2, but on the same row, so the wires are still there, but there is a connection between both

### Orientation

D2 goes to Pin 2 on the DHT22

## Rev-P

***Pins go left to right***

### On separate 9V battery

1ST PIN GOES TO GND
2ND PIN GOES TO VCC

### On Arduino

3RD PIN GOES TO A7 (DATA)

# Notes for pinouts (merge these)

A5 goes to BMP280 SCL and then gets chained into MCP4728 SCL
A4 goes to BMP280 SDA and then gets chained into MCP4728 SDA
One of the arduino GND's goes to all the GND on each component
The arduino's 3.3V goes to all the VCC on each component EXCEPT the Rev P 6 Wind Sensor

Rev P 6 Wind Sensor MUST have a separate 9V battery with it, GND of the battery (negative) goes to Rev P 6 GND, VCC of battery (positive) goes to Rev P 6 VCC
A7 goes to Rev P 6 Wind Sensor OUT (output)
