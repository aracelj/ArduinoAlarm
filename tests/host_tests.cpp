#include "AlarmController.hpp"

#include <iostream>
#include <cassert>
#include <cstdint>
#include <string>

void printResult(const std::string& test,
                 bool actual,
                 bool expected) {

    bool passed = (actual == expected);

    std::cout << test
              << " | Actual: " << (actual ? "ON" : "OFF")
              << " | Expected: " << (expected ? "ON" : "OFF")
              << " | Result: " << (passed ? "PASS" : "FAIL")
              << std::endl;

    assert(passed);
}

int main() {

    AlarmController alarm;

    std::cout << "\n========================================" << std::endl;
    std::cout << "       ALARM CONTROLLER HOST TESTS" << std::endl;
    std::cout << "========================================" << std::endl;


    // TEST 1: Initial state
    std::cout << "\n--- Test 1: Initial State ---" << std::endl;

    printResult("Active status", alarm.isActive(), true);
    printResult("Alarm status", alarm.isAlarmOn(), false);


    // TEST 2: Activation and deactivation
    std::cout << "\n--- Test 2: Activation / Deactivation ---" << std::endl;

    alarm.update(800);
    alarm.deactivate();

    printResult("Active after deactivate", alarm.isActive(), false);
    printResult("Alarm after deactivate", alarm.isAlarmOn(), false);

    alarm.activate();

    printResult("Active after activate", alarm.isActive(), true);


    // TEST 3: Basic hysteresis
    std::cout << "\n--- Test 3: Basic Hysteresis ---" << std::endl;

    int hysteresisValues[] = {749, 750, 799, 800};
    bool hysteresisExpected[] = {false, false, false, true};

    for (size_t i = 0; i < 4; i++) {

        alarm.update(hysteresisValues[i]);

        bool status = alarm.isAlarmOn();

        std::cout << "Input: " << hysteresisValues[i]
                  << " | Alarm: " << (status ? "ON" : "OFF")
                  << " | Expected: "
                  << (hysteresisExpected[i] ? "ON" : "OFF")
                  << " | Result: "
                  << (status == hysteresisExpected[i] ? "PASS" : "FAIL")
                  << std::endl;

        assert(status == hysteresisExpected[i]);
    }


    // TEST 4: Retain previous ON state
    std::cout << "\n--- Test 4: Retain Previous ON State ---" << std::endl;

    alarm.update(800);

    int onValues[] = {799, 751};
    bool onExpected[] = {true, true};

    for (size_t i = 0; i < 2; i++) {

        alarm.update(onValues[i]);

        printResult("Input " + std::to_string(onValues[i]),
                    alarm.isAlarmOn(),
                    onExpected[i]);
    }


    // TEST 5: Retain previous OFF state
    std::cout << "\n--- Test 5: Retain Previous OFF State ---" << std::endl;

    alarm.update(750);

    int offValues[] = {751, 799};
    bool offExpected[] = {false, false};

    for (size_t i = 0; i < 2; i++) {

        alarm.update(offValues[i]);

        printResult("Input " + std::to_string(offValues[i]),
                    alarm.isAlarmOn(),
                    offExpected[i]);
    }


    // TEST 6: Invalid input preserves ON state
    std::cout << "\n--- Test 6: Invalid Input - ON State ---" << std::endl;

    alarm.update(800);

    uint8_t previousOnStatus = alarm.getStatus();

    int invalidOnValues[] = {1024, 1025};

    for (size_t i = 0; i < 2; i++) {

        auto result = alarm.update(invalidOnValues[i]);

        bool actual = alarm.isAlarmOn();
        bool preserved = alarm.getStatus() == previousOnStatus;

        bool passed = result == AlarmController::Result::INVALID_READING
                    && actual
                    && preserved;

        std::cout << "Input: " << invalidOnValues[i]
                << " | Actual: " << (actual ? "ON" : "OFF")
                << " | Expected: ON"
                << " | State preserved: " << (preserved ? "YES" : "NO")
                << " | Result: " << (passed ? "PASS" : "FAIL")
                << std::endl;

        assert(passed);
    }


    // TEST 7: Invalid input preserves OFF state
    std::cout << "\n--- Test 7: Invalid Input - OFF State ---" << std::endl;

    alarm.update(750);

    uint8_t previousOffStatus = alarm.getStatus();

    int invalidOffValues[] = {1024, 1025};

    for (size_t i = 0; i < 2; i++) {

        auto result = alarm.update(invalidOffValues[i]);

        bool actual = alarm.isAlarmOn();
        bool preserved = alarm.getStatus() == previousOffStatus;

        bool passed = result == AlarmController::Result::INVALID_READING
                    && !actual
                    && preserved;

        std::cout << "Input: " << invalidOffValues[i]
                << " | Actual: " << (actual ? "ON" : "OFF")
                << " | Expected: OFF"
                << " | State preserved: " << (preserved ? "YES" : "NO")
                << " | Result: " << (passed ? "PASS" : "FAIL")
                << std::endl;

        assert(passed);
    }

    // TEST 8: Valid extremes
    std::cout << "\n--- Test 8: Valid Extremes ---" << std::endl;

    int extremeValues[] = {0, 1023};
    bool extremeExpected[] = {false, true};

    for (size_t i = 0; i < 2; i++) {

        auto extremeResult = alarm.update(extremeValues[i]);

        bool status = alarm.isAlarmOn();

        bool passed =
            status == extremeExpected[i] &&
            extremeResult == AlarmController::Result::OK;

        std::cout << "Input: " << extremeValues[i]
                  << " | Alarm: " << (status ? "ON" : "OFF")
                  << " | Expected: "
                  << (extremeExpected[i] ? "ON" : "OFF")
                  << " | Result: " << (passed ? "PASS" : "FAIL")
                  << std::endl;

        assert(passed);
    }


    // TEST 9: Disabled controller
    std::cout << "\n--- Test 9: Disabled Controller ---" << std::endl;

    alarm.deactivate();

    auto result = alarm.update(1023);

    std::cout << "Input: 1023"
            << " | Controller: "
            << (alarm.isActive() ? "ENABLED" : "DISABLED")
            << " | Alarm: "
            << (alarm.isAlarmOn() ? "TRIGGERED" : "NOT TRIGGERED")
            << " | Update: "
            << (result == AlarmController::Result::OK ? "ACCEPTED" : "REJECTED")
            << std::endl;

    assert(!alarm.isActive());
    assert(!alarm.isAlarmOn());
    assert(result == AlarmController::Result::OK);

    std::cout << "Result: PASS" << std::endl;


    // TEST 10: Controller and Alarm Status Verification
    std::cout << "\n--- Test 10: Controller and Alarm Status ---" << std::endl;


    // Scenario 1: Controller ENABLED, Alarm NOT TRIGGERED
    alarm.activate();
    alarm.update(750);

    std::cout << "\nScenario 1: Normal Monitoring" << std::endl;

    printResult("Controller ENABLED", alarm.isActive(), true);
    printResult("Alarm NOT TRIGGERED", alarm.isAlarmOn(), false);

    std::cout << "Meaning: Monitoring, no alarm." << std::endl;


    // Scenario 2: Controller ENABLED, Alarm TRIGGERED
    alarm.update(800);

    std::cout << "\nScenario 2: Alarm Activated" << std::endl;

    printResult("Controller ENABLED", alarm.isActive(), true);
    printResult("Alarm TRIGGERED", alarm.isAlarmOn(), true);

    std::cout << "Meaning: Monitoring, alarm activated." << std::endl;


    // Scenario 3: Controller DISABLED, Alarm NOT TRIGGERED
    alarm.deactivate();

    std::cout << "\nScenario 3: Controller Switched Off" << std::endl;

    printResult("Controller DISABLED", alarm.isActive(), false);
    printResult("Alarm NOT TRIGGERED", alarm.isAlarmOn(), false);

    std::cout << "Meaning: Controller switched off." << std::endl;


    // FINAL RESULT
    std::cout << "\n========================================" << std::endl;
    std::cout << "   ALL ALARM CONTROLLER TESTS PASSED!" << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}