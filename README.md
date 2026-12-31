# Automatic Plant Watering System

An Arduino Uno based system that waters a plant automatically. It checks the
soil moisture by itself: when the soil is dry, the pump turns ON; when the
soil is wet, the pump turns OFF. The live status is shown on an I2C LCD.

## Components

- Arduino Uno
- Soil moisture sensor
- Relay module
- Mini water pump (3V–5V)
- I2C LCD 16x2 (address 0x27)
- Buzzer (wire type, red +, black −)
- Breadboard and jumper wires
- 9V battery for the Arduino
- 3 AA cells (4.5V) for the pump

## How it works

1. The soil sensor reads the soil and sends a raw analog value to the
   Arduino on pin A0.
2. The Arduino converts the raw value into a moisture percentage
   (dry air ~1023 = 0%, wet mud ~350–380, WET_RAW 400 = 100%).
3. Pump ON when the raw value is at or above 650 (dry), pump OFF when it is
   at or below 550 (wet). Between 550 and 650 the pump keeps its last state.
4. The buzzer sounds while the pump is ON.
5. The LCD shows the moisture percentage on line 1 and DRY – PUMP ON /
   WET – PUMP OFF on line 2. It is re-initialised when the pump changes
   state, so the display stays readable.
6. A watchdog timer (2 seconds) resets the Arduino if the code ever hangs.
7. The Serial Monitor (9600 baud) prints sensor value, moisture % and pump
   state every 200 ms.

## Wiring

| Component | Connection |
|---|---|
| LCD I2C | VCC → 5V, GND → GND, SDA → A4, SCL → A5 |
| Soil sensor | AO → A0, VCC → 5V, GND → GND |
| Relay module | VCC → 5V, GND → GND, IN → D7 |
| Buzzer | Red (+) → D8, Black (−) → GND |
| Pump (via relay) | Battery holder red (+) → relay COM (middle screw), pump red (+) → relay NO (left screw), NC stays empty, pump black (−) → battery holder black (−) directly |

## Power

- Arduino: 9V battery into the round DC jack.
- Pump: only 3 AA cells (4.5V) through the relay. Never connect 9V to the
  pump, it is made for 3V–5V only.

## Files

- `plant_watering.ino` — the Arduino code. Open it in the Arduino IDE with
  File > Open, then Upload. The LiquidCrystal_I2C library must be installed.
- `Plant_Watering_Demo_Video.mp4` — demo video of the working system.

## Group members

| Name | Roll No. |
|---|---|
| Muhammad AbuBakar | 2024-CS-013 |
| Muhammad Salman | 2024-CS-051 |
| Muhammad Talal | 2024-CS-083 |
| Muhammad Abdullah | 2024-CS-093 |

Project Development Lab — BSCS.
