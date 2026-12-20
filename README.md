# ArduinoAlarm
1. Environment and Build (K1)
Hardware: Arduino Uno R3, ATmega328P, 16 MHz.

Software: C++, AVR-GCC 16.1.0, AVR-libc, GNU Binutils 2.46.1 and Wokwi.

The firmware uses a custom main() function and direct AVR register access without the Arduino core or Arduino APIs.

Toolchain location: D:\tools\avr-gcc-16.1.0-x64-windows

The Makefile compiles and links the source into an ELF executable. avr-objcopy converts the ELF into an Intel HEX file, which is loaded into Wokwi. The ELF is also used for debugging.

2. Functionality and Invariants (K2–K3)
The potentiometer connected to A0 provides ADC readings from 0 to 1023, sampled approximately every 100 ms using Timer1. USART reports the raw value and controller status at each sampling event.

ADC >= 800: alarm ON.
ADC <= 750: alarm OFF.
ADC 751–799: previous alarm state maintained.
The onboard LED on D13 reflects the alarm state.

The status byte uses named masks: bit 0 = active and bit 1 = alarm. Reserved bits must remain zero. An inactive controller cannot have an active alarm. Deactivation clears the alarm. Invalid readings above 1023 return an error without changing the state.

3. Software Design (K4–K5)
The AlarmController class handles activation, deactivation, input validation and hysteresis. Hardware I/O is separated into register-level functions for ADC, GPIO, Timer1 and USART.

The invariant is that the alarm can only be active when control is enabled, and reserved status bits remain zero.

A standalone hysteresis function could evaluate thresholds but would require external state management. The class encapsulates both the previous alarm state and activation state, making the behaviour easier to test and maintain.

The Reading class represents a raw ADC measurement. Overloaded operator== and operator!= allow meaningful equality and inequality comparisons.

The procedural approach is appropriate for hardware operations, while OOP is used for the stateful control logic.

4. Testing and Debugging (K7)
The host test suite covers threshold boundaries, hysteresis, valid values 0 and 1023, invalid value 1024, activation/deactivation and Reading comparisons.

Wokwi testing demonstrates potentiometer input, LED behaviour and USART output. Exact threshold verification is performed by host tests.

Debugging record: Document one actual bug encountered, its symptoms, initial hypothesis, debugging tools, correction and retesting results.
    Debugging Report
    1. Bug Description – Symptoms
    Bug: Incorrect initial alarm state.

    When running host_tests.exe in PowerShell, the program stopped with an assertion failure at line 12 of host_tests.cpp.

    Error message:
    ```
    Assertion failed: alarm.isActive(),
    file host_tests.cpp, line 12
    ```
    The controller was expected to start active with the alarm OFF, but the initial active-state test failed.


    2. Hypothesis
    The constructor in AlarmController.cpp was suspected of initializing the status byte incorrectly.

    The required initial state was:

    Active bit = ON.
    Alarm bit = OFF.
    Reserved bits = 0.

    3. Tools Used
    CMake for project configuration and building.
    Visual Studio C++ compiler.
    PowerShell terminal to execute commands.
    C++ assert() statements to identify the failing test.

    4. Fix Applied
    The constructor was corrected to initialize the status byte using the named active bitmask:

    AlarmController.cpp
    ```
    AlarmController::AlarmController() : status(ACTIVE_MASK) {}
    ```
    This sets the initial status to 0x01, meaning the controller is active and the alarm is OFF.

    5. Testing and Verification
    Steps to reproduce:
        Build the project using 
        ```
        cmake --build build.
        ```

        Run the host tests again
        ```
        .\build\Debug\host_tests.exe.
        ```
        Observe the assertion failure at line 12.

    Steps to verify the fix:

        Correct the constructor in AlarmController.cpp.
        Rebuild the project using:
        ```
        powershell
        cmake --build build
        ```
        Run the host tests again:
        ```
        powershell
        .\build\Debug\host_tests.exe
        ```
        Result:
        ```
        All host tests passed!
        ```
        The successful test run confirmed that the initial active state was corrected.

    6. Conclusion
    The bug was caused by incorrect initialization of the status byte. Initializing it with ACTIVE_MASK corrected the problem without changing the hysteresis logic. The fix was verified by rebuilding and successfully running the host test suite.

5. Memory and Design Analysis (K8)
Record actual AVR memory measurements using avr-size:

Flash: [actual usage] bytes.
Static SRAM: [actual usage] bytes.
Available SRAM: [actual remaining amount] bytes.
The remaining SRAM must accommodate the stack and runtime/library data. Fixed-width types and static allocation avoid heap requirements in the core logic.

Timer-based sampling is preferred over blocking delays because the main loop can continue executing between sampling events. Integer ADC comparisons are preferred over floating-point calculations because the thresholds are exact integer values and no floating-point precision is needed.

CMake generates build-system files, Make executes build rules, and the compiler translates source code into object code.

One simulation limitation is that Wokwi cannot fully verify real electrical behaviour or physical hardware tolerances.

6. Work Plan and Reproducibility (K9)
Configure and verify the AVR toolchain.
Implement the controller and hardware I/O.
Implement operator overloading.
Develop and run host tests.
Compile and simulate firmware in Wokwi.
Measure memory, document debugging and prepare the oral explanation.
Build and test commands, versions and results are recorded in logs/build.log and logs/test.log.

Reproduction commands (Windows PowerShell):

Clone the repository:
```
powershell
git clone https://github.com/aracelj/ArduinoAlarm.git
cd ArduinoAlarm
```
Build and execute host tests:
```
powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\host_tests.exe
```
Build AVR firmware:
```
powershell
avr-g++ --version
avr-gcc --version
avr-objcopy --version
make clean
make
avr-size build/firmware.elf
```
Run Wokwi using Visual Studio Code and select Wokwi: Start Simulator.

Build and test commands, versions and results are recorded in logs/build.log and logs/test.log.

7. Sources and Tools
ZakKemble AVR-GCC 16.1.0 toolchain and included AVR-libc/binutils.
Microchip ATmega328P datasheet and AVR documentation.
Wokwi Arduino Uno simulator documentation.
Course-provided starter files, circuit diagrams and host-test template.
Tools used: Visual Studio Code, PowerShell, AVR-GCC, GNU Make and Wokwi. Sources and tool usage should be cited according to the educational provider's referencing rules.

8. Source References and Build Commands
Source references:

AVR-GCC: https://github.com/ZakKemble/avr-gcc-build
Wokwi: https://docs.wokwi.com/
ATmega328P: https://www.microchip.com/en-us/product/ATmega328P
Course-provided starter files and test template.
Build commands (Windows PowerShell):

```
powershell
avr-g++ --version
avr-gcc --version
avr-objcopy --version

make clean
make

avr-size build/main.elf
Host tests: Run the test target provided by the project Makefile.
```

Simulation: Open the project in VS Code and select Wokwi: Start Simulator.

The build produces build/main.elf and build/main.hex. The HEX file is loaded into Wokwi.