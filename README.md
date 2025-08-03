# SMART-HEATER-SYSTEM
SMART HEATER USING ARDUINO-UNO BOARD ACCORDING TO TEMPERATURE


# DESCRIPTION:-

This project is an **Arduino-based temperature control system** designed to manage a heater using a temperature sensor, an LCD display, and audible/visual alerts. The system continuously monitors the temperature and automatically adjusts the heater state to ensure safe and effective temperature regulation.

## Features

- **DS18B20 Digital Temperature Sensor** for accurate temperature readings  
- **Heater control** based on temperature range logic  
- **LCD (I2C 16x2)** display showing live temperature and system state  
- **Buzzer alert** for critical conditions like low temperature or overheating  
- **Multiple operational states**:
  - IDLE
  - HEATING
  - STABILIZING
  - TARGET_REACHED`
  - OVERHEAT
  - LOW_TEMP

## Components Used

- Arduino UNO (or compatible board)  
- DS18B20 temperature sensor  
- 16x2 I2C LCD display  
- Buzzer  
- Relay module or transistor for heater control  
- Heater element  
- Resistors, wires, breadboard  

## Pin Configuration

| Component      | Arduino Pin |
|----------------|-------------|
| DS18B20 Data   | D4          |
| Heater Control | D2          |
| Buzzer         | D3          |

## Temperature Control Logic

| Temperature (°C) | State            | Heater | Buzzer |
|------------------|------------------|--------|--------|
| < 16.0           | LOW_TEMP         | ON     | ON     |
| 16.0 - 25.0      | HEATING          | ON     | OFF    |
| 25.0 - 30.0      | HEATING          | ON     | OFF    |
| 30.0 - 35.0      | TARGET_REACHED   | OFF    | OFF    |
| (Falling in 25-35) | STABILIZING    | OFF    | OFF    |
| ≥ 35.0           | OVERHEAT         | OFF    | ON     |

## Display Output

The 16x2 LCD shows:
- **Current temperature**
- **Current state** (e.g., HEATING, OVERHEAT)
- EXAMPLE:-
      Temp: 29.5°C
      State: HEATING

### Prerequisites
- Install the following Arduino libraries:
  - OneWire
  - DallasTemperature
  - LiquidCrystal_I2C

## Future Improvements
- Add buttons for manual override
- Store temperature thresholds in EEPROM
