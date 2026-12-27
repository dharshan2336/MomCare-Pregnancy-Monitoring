# System Architecture

MomCare follows a two-part design: a wearable belt module and a separate hub module.

## Belt module

The belt module is the wearable sensor section. Its planned components are:

| Component | Quantity | Role in the design |
|---|---:|---|
| AD8232 | 1 | ECG sensing |
| MAX30102 | 1 | Pulse oximetry and heart-rate sensing |
| DS18B20 | 1 | Temperature sensing |
| FSR402 | 4 | Force sensing |
| MPU6050 | 1 | Motion sensing |

## Hub module

The hub is planned around an ESP32. It includes an OLED display, buzzer, LED and humidity sensor.

| Component | Role in the design |
|---|---|
| ESP32 | Main controller |
| OLED display | Local display |
| Buzzer | Audible indication |
| LED | Visual indication |
| Humidity sensor | Environmental sensing |

## Design boundary

The project uses a belt-and-hub arrangement. The communication link between the two modules, power arrangement, enclosure design and detailed circuit connections still need to be confirmed and documented.

GPS is not part of the current component design.
