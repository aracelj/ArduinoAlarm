### Dec. 22, 2026
### Submitted by Araceli Jakobsson



# Project: ArduinoAlarm
Project Description
```text
This project implements an AVR-based embedded alarm system using C++ for the Arduino Uno R3 (ATmega328P, 16 MHz).

The firmware includes:

  ADC sampling using a potentiometer.
  Hysteresis-based threshold detection.
  LED control based on sensor readings.
  Active and alarm status flags using bitmasks.
  USART serial output.
  Object-oriented design and operator overloading.
  The firmware is built using the AVR toolchain and tested in Wokwi.
The firmware is built using the AVR-GCC toolchain and tested using host-based tests and the Wokwi simulator.
```

```
Github repository: https://github.com/aracelj/ArduinoAlarm.git
```
## Running Host Tests
Run using terminal for host_test.exe  
```powershell
cmake --build build-host --target host_tests
 .\build-host\host_tests.exe   
```

Wokwi Simulator
```
Install the Wokwi Simulator extension in VS Code.
Open the ArduinoAlarm project folder.
Press Ctrl + Shift + P.
Select Wokwi: Start Simulator.

Wokwi uses the following project files:
  wokwi.toml – simulator configuration
  build/firmware.hex – compiled AVR firmware
  build/firmware.elf – firmware debug information
  diagram.json – circuit configuration
```

## Project File Structure
```text
ArduinoAlarm/
│
├── build/                   ← AVR firmware (Makefile)
│   ├── firmware.elf
│   ├── firmware.hex
│   ├── firmware.o
│   ├── AlarmController.o
│   ├── Reading.o
│   └── firmware.map
│
├── build-host/              ← Host tests (CMake)
│   └── host_tests.exe
│
├── src/
│   ├── firmware.cpp
│   ├── Reading.cpp
│   ├── Reading.hpp
│   ├── AlarmController.cpp
│   ├── AlarmController.hpp
│   └── UnoBoard.hpp
│
├── tests/
│   └── host_tests.cpp
│
├── screenshots/
│   ├── image_sampleled.png
│   └── image_wokwi.png
│
├── logs/
│   ├── avr-version.log
│   ├── build.log
│   └── memory-usage.log
│
├── Makefile
├── CMakeLists.txt
├── diagram.json
├── wokwi.toml
└── README.md

```
## Assessment Criteria (K1–K9):

### K1 AVR Toolchain:	
The project uses AVR-GCC 16.1.0 for the ATmega328P.

The build process consists of compilation, linking and conversion to Intel HEX format. The resulting firmware is loaded into the Wokwi simulator.
```text
Evidence:
  build/firmware.elf
  build/firmware.hex
  build/firmware.map
  logs/avr-version.log
  logs/build.log
  screenshots/image_wokwi.png
```

### K2 Sampling and Control:	
The firmware samples the potentiometer through ADC0 approximately every 100 ms using Timer1.
```
ADC value	  Alarm state
0–750	      OFF
751–799	      Maintain previous state
800–1023	  ON
The LED on D13 reflects the alarm state.

USART provides brief serial output containing the raw ADC reading and system status during each sampling event.

Evidence: screenshots/image_sampleled.png
```

### K3 Bitmasks:	
```
The AlarmController uses named bitmasks:

ACTIVE_MASK – bit 0.
ALARM_MASK – bit 1.
The activate() function sets the active bit using bitwise OR.

The deactivate() function clears both active and alarm bits using bitwise AND with NOT.

The update() function sets or clears the alarm bit without affecting the active bit.

The isActive() and isAlarmOn() functions use bitwise AND to check individual flags.

Reserved bits remain zero. Host tests verify that bitwise operations preserve the required state and that reserved bits are not modified.

Evidence:
  src/AlarmController.hpp
  src/AlarmController.cpp
  tests/host_tests.cpp
```

### K4 Class Design:	
```
The project uses a C++ class called AlarmController to manage the active state, alarm state and hysteresis behavior.

The class stores its status internally and provides:

activate()
deactivate()
update()
isActive()
isAlarmOn()
Its invariant is that the alarm cannot be active when the controller is deactivated. The status flags are managed consistently, and reserved bits remain zero.

The class receives ADC readings through its public interface and manages the control logic without directly accessing hardware registers.

Compared with a standalone hysteresis function, the class stores the previous alarm state internally, so it does not need to receive and return that state on every call. This keeps the thresholds, state and control logic together, making the implementation easier to maintain, test and reuse.

Evidence:

src/AlarmController.hpp
src/AlarmController.cpp
```
### K5 – Operator Overloading
```
The custom Reading class implements operator overloading.

operator== compares two readings using their raw ADC values.
operator!= checks whether two readings have different raw values.
This allows Reading objects to be compared directly using == and !=.

Host tests verify equality and inequality using identical and distinct readings.

Evidence:
  src/Reading.hpp
  src/Reading.cpp
  tests/host_tests.cpp
```
### K7 – Testing and Debugging	

#### Host-based testing
```
The host test program verifies:

Initial state: active and alarm off.
Hysteresis boundaries: 749, 750, 799 and 800.
Alarm retention: 799, 751 and 750.
Valid ADC extremes: 0 and 1023.
Invalid ADC value: 1024 returns an error without changing internal state.
Deactivation clears both active and alarm flags.
High readings cannot trigger the alarm while inactive.
Reactivation allows the alarm to trigger again.
Reading equality and inequality operators.
```
#### Wokwi testing
```
The potentiometer is adjusted in the simulator to observe the LED response and USART output.

Exact hysteresis boundaries are verified through host-based tests rather than mouse positioning in the simulator.

Evidence: screenshots/image_wokwi.png and tests/host_tests.cpp.
```
/src/Reading.hpp – operator implementation
```
#### Debugging experience
```
Bug: Incorrect compiler configuration.

Symptom: CMake was using MSVC instead of AVR-G++.

Cause: The project was configured with a Visual Studio generator.

Tools: PowerShell, CMake and AVR-G++.

Fix: Configured a separate AVR build using MinGW Make and AVR-G++.
Verification: Generated firmware.elf and inspected its memory sections using avr-size.
```

### K8 Resource Analysis:	
The project targets the ATmega328P microcontroller.

Memory usage is measured using:
```
avr-size build/firmware.elf
```
   text    data     bss     dec     hex filename
    768      48       0     816     330 build\firmware.elf
```
Memory usage:
```
Resource	Available	  Used	      Remaining
Flash	    32,768 B	  816 B	      31,952 B
SRAM	    2,048 B	      48 B	      2,000 B
```
Build system comparison:
```
CMake configures the host test build.
Make executes the AVR build instructions defined in the Makefile.
AVR-GCC compiles and links the firmware source code.
Evidence: build/firmware.elf and logs/memory-usage.log.
```

### K9 Work Plan and Reproducibility:	
The project was developed in several stages:

  Set up the AVR toolchain and build environment.
  Implement hardware initialization, ADC, Timer1 and USART functionality.
  Develop the AlarmController class and hysteresis logic.
  Implement the Reading class and operator overloading.
  Develop and run host-based tests.
  Build the AVR firmware and inspect memory usage.
  Test potentiometer and LED interaction in Wokwi.
  Document the implementation, testing and debugging process.
  The repository includes source files, build configurations, host tests, firmware files, simulator configuration and documentation.


## Build Commands
Build AVR firmware 
Compile firmware.cpp for the ATmega328P:
```powershell
mingw32-make
```

Run Host_tests.cpp
```
cmake --build build-host --target host_tests
.\build\host_tests.exe
```

Generate HEX file
```powershell
make all
 avr-objcopy -O ihex -R .eeprom build/firmware.elf build/firmware.hex
```

Check memory usage
```powershell
avr-size build/firmware.elf
```

Save the report:
```powershell
avr-size build/firmware.elf | Out-File logs/memory-usage.log
```

Run Wokwi simulator
```
Assuming the Wokwi VS Code extension is installed:
  Open the project in VS Code.
  Press Ctrl + Shift + P.
  Search for Wokwi: Start Simulator.
  Press Enter to start the simulation.
```

## Invariants
### Reading
  Stores a valid 10-bit ADC reading (0–1023).
  Equality compares the raw sensor values.
  Invalid readings are rejected by the controller without changing its state.

### AlarmController
  Reserved status bits remain zero.
  Active and alarm flags represent valid system states.
  The alarm is off when the controller is inactive.
  Alarm transitions follow the defined hysteresis thresholds.
  Verification: tests/host_tests.cpp.

## Procedural and Object-Oriented Programming
The project combines procedural programming and object-oriented programming.

Procedural approach: firmware.cpp coordinates ADC sampling, hardware interaction and the main execution flow.

Object-oriented approach: Reading encapsulates sensor readings, while AlarmController manages alarm state and hysteresis logic.

This combination keeps the main firmware simple while separating sensor data and alarm behavior into reusable, testable components.

## Operator Overloading
The Reading class implements:

operator== to check whether two readings have the same raw value.
operator!= to check whether two readings have different raw values.
This makes comparisons easier to read and allows Reading objects to be compared directly.

Implementation: src/Reading.hpp and src/Reading.cpp.

Tests: tests/host_tests.cpp.

## Memory Usage
Memory Usage
The project targets the ATmega328P (Arduino Uno).

```Run
avr-size -A build/firmware.elf
```
Memory usage was measured using avr-size.
```text
Resource	Available	Used	Remaining
Flash	    32,768 B	816 B	31,952 B
SRAM	    2,048 B	    48 B	2,000 B
```
The firmware uses 816 bytes of Flash and 48 bytes of static SRAM. The remaining SRAM must accommodate the runtime stack and other memory requirements.

Dynamic heap allocation is not required by the firmware, avoiding unnecessary memory overhead and fragmentation.

Evidence: logs/memory-usage.log


