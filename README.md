# ArduinoAlarm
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