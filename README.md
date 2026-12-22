# Project: ArduinoAlarm
```text
This project implements an AVR-based embedded system using C++.

The firmware includes:

ADC sampling using a potentiometer.
Hysteresis-based threshold detection.
LED control based on sensor readings.
Active and alarm status flags using bitmasks.
USART serial output.
Object-oriented design and operator overloading.
The firmware is built using the AVR toolchain and tested in Wokwi.
```
```
Github repository: https://github.com/aracelj/ArduinoAlarm.git
```
Run using terminal with command for host_test.exe  
```
cmake --build build-host --target host_tests
 .\build-host\host_tests.exe   
```
Wokwi
```
wokwi.toml
```
## Project File Structure
```text
ArduinoAlarm/
│
├── build/                   ← AVR firmware (Makefile)
│   ├── firmware.elf
│   ├── firmware.hex
│   ├── firmware.0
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
│   └── image_sampleled.png
│   └── image_wokwi.png
│
├── Makefile
├── CMakeLists.txt
├── diagram.json
├── wokwi.toml
└── README.md

```
## Assessment Criteria (K1–K9):

### K1 AVR Toolchain:	
Compilation: Converts C/C++ source code into object files containing machine code.

Linking: Combines object files and required libraries into the final ELF executable.

Loading: The HEX file contains the firmware image that is loaded into the Wokwi microcontroller simulator.
```text
 avr-gcc --version                   
   output: avr-gcc.exe (GCC) 16.1.0
 /build/firmware.elf, /build/firmware.hex  
 /logs/memory-usage.log
 /screenshots/image_wokwi.png (wokwi simulator screenshot)
```

### K2 Sampling and Control:	
The firmware periodically samples the potentiometer using the ADC. A hysteresis mechanism uses separate ON and OFF thresholds to prevent rapid switching when the input fluctuates near the threshold. The LED reflects the current alarm/control state, and brief serial messages provide information about the sampled value and system status.
```
/screenshots/image_sampleled.png
```

### K3 Bitmasks:	

The AlarmController uses named bitmasks, ACTIVE_MASK and ALARM_MASK, to manage the active and alarm states. The activate() function uses bitwise OR (|=) to set the ACTIVE bit, while deactivate() uses bitwise AND with NOT (&= ~) to clear both ACTIVE and ALARM bits. In the update() function, the ALARM bit is set or cleared depending on the hysteresis thresholds. The isActive() and isAlarmOn() functions use bitwise AND (&) to check whether the corresponding bits are set. These operations modify only the selected bits, leaving other bits unchanged. Reserved bits remain zero because the status variable is initialized with only the ACTIVE bit set and the other operations do not modify reserved bits. Separate bitmask tests verify that setting or clearing one flag does not affect the other and that reserved bits remain zero.
```text
Bitmask definitions: src/AlarmController.hpp
Bitmask implementation: src/AlarmController.cpp
Bitmask test: tests/host_tests.cpp
```

### K4 Class Design:	
The project uses a C++ class called AlarmController to manage the active state, alarm state and hysteresis behavior of the system. The class stores its status internally and provides public functions such as activate(), deactivate(), update(), isActive() and isAlarmOn() to control and access its state. Its invariant is that the ACTIVE and ALARM flags are managed consistently, with the ALARM disabled when the controller is deactivated. The class receives ADC readings as input and returns the controller result and status through its public interface, without directly controlling the hardware peripherals. Compared with a standalone hysteresis function, the class stores the previous alarm state internally, so it does not need to receive and return that state on every call. This keeps the thresholds, state and control logic together, making the implementation easier to maintain, test and reuse.
```text
/src/AlarmController.hpp :Class declaration, private variables and public functions

/src/AlarmController.cpp: Constructor and update() function

/src/AlarmController.cpp: activate(), deactivate(), isActive() and isAlarmOn()
```

### K5 Operator Overloading:	
The project implements operator overloading in the custom Reading class. The equality operator (operator==) compares two Reading objects using their raw ADC values, while the inequality operator (operator!=) checks whether their values are different. This makes it possible to compare sensor readings directly using == and != instead of manually comparing their internal values. The operators are tested using readings with equal and different raw values to verify that both comparisons produce the expected results.
```text
/src/Reading.hpp – operator implementation
```

### K7 Testing and Debugging:	
### Testing: 
The project was tested using a host-side test program to verify the AlarmController functionality and hysteresis behavior. The tests cover the initial controller state, activation and deactivation, threshold boundaries, retention of the previous alarm state, invalid sensor readings, valid ADC extremes and disabled controller behavior. The potentiometer and LED interaction was also tested in Wokwi to verify that the LED responds correctly to the alarm state. During development, debugging was performed by examining the program behavior, checking test results and correcting any issues found. The final tests were used to verify that the controller behaved as expected.
```text

Using Wokwi Simulator
wokwi.toml
```
### Debugging Experience
```text
Bug: Incorrect compiler configuration.
Symptom: CMake was using MSVC instead of AVR-G++.
Cause: The project was configured with a Visual Studio generator.
Tools: PowerShell, CMake and AVR-G++.
Fix: Configured a separate AVR build using MinGW Make and AVR-G++.
Verification: Generated firmware.elf and inspected its memory sections using avr-size.
```

### K8 Resource Analysis:	
The firmware was built for the AVR microcontroller [insert chip model]. The memory usage was analysed using the avr-size command on the generated ELF file. The report identifies the amount of Flash memory used by the program and SRAM used by static variables, including the .data and .bss sections. Some SRAM is reserved for the stack and runtime/library requirements, so not all available memory should be treated as free. The firmware does not require a heap because it uses fixed-size objects and statically allocated memory rather than dynamic memory allocation. CMake is used to configure and generate the build system, Make executes the build instructions, and AVR-GCC compiles and links the source code. One limitation of Wokwi simulation is that it cannot fully verify the electrical behavior of the physical circuit, including real-world electrical noise and component tolerances.
```text
\build\firmware.elf
   text    data     bss     dec     hex filename
    768      48       0     816     330 build\firmware.elf
```

### K9 Work Plan and Reproducibility:	
The project was developed in several stages, starting with setting up the AVR toolchain and configuring the build environment. The hardware initialization, ADC sampling, timer and UART functionality were implemented before developing the AlarmController and hysteresis logic. The Reading class and operator overloading were then implemented and tested. After implementation, the firmware was compiled, linked and tested using host-side tests and the Wokwi simulator. The project includes its source files, build configuration, test files and simulator configuration to make the development process reproducible. Another user can follow the build instructions in this README to compile the firmware and repeat the tests. It is explain the design decisions, class responsibilities, bitmask operations, hysteresis behavior, resource usage and debugging process during the oral presentation.


## Build Commands
Build firmware.cpp 
Compile firmware.cpp for the ATmega328P:
```powershell
avr-g++ -mmcu=atmega328p -DF_CPU=16000000UL -Os -c src/firmware.cpp -o firmware.o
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
Assuming the Wokwi VS Code extension is installed:
```text
Open the project in VS Code.
Press Ctrl + Shift + P.
Search for Wokwi: Start Simulator.
Press Enter to start the simulation.
```

## Invariants
### Reading
Stores a valid 10-bit ADC reading (0–1023).
Equality compares the raw sensor values.

### AlarmController
Reserved status bits remain zero.
Active and alarm flags represent valid system states.
Alarm transitions follow the defined hysteresis thresholds.
Verification: Invariants are checked through the implementation and relevant tests in test/host_tests.cpp.

## Procedural and Object-Oriented Programming
The project combines procedural programming and OOP.

Procedural: firmware.cpp coordinates ADC sampling, hardware interaction and the main execution flow.
OOP: Reading encapsulates sensor readings, while AlarmController manages alarm state and hysteresis logic.
Design choice: This combination keeps the main firmware simple while separating sensor data and alarm behaviour into reusable, testable classes.

## Operator Overloading
The Reading class implements operator overloading for comparing sensor readings.

operator== checks whether two readings have the same raw value.
operator!= checks whether two readings have different raw values.
This makes comparisons easier to read and allows Reading objects to be compared directly.

Implementation: src/Reading.hpp, src/Reading.cpp
```text
test/host_tests.cpp
```

## Memory Usage
```Run
avr-size -A build/firmware.elf
```
Memory Usage
The project targets the ATmega328P (Arduino Uno).

Memory usage was measured using avr-size.

```text
Resource	Available	Used	Remaining
Flash	    32,768 B	816 B	31,952 B
SRAM	    2,048 B	    48 B	2,000 B
```
The firmware uses 816 bytes of Flash and 48 bytes of static SRAM. The remaining SRAM must accommodate the runtime stack and other memory requirements.

Dynamic heap allocation is not required by the firmware, avoiding unnecessary memory overhead and fragmentation.

Evidence: logs/memory-usage.log


