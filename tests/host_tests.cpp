#include "AlarmController.hpp"
#include "Reading.hpp"

#include <cassert>
#include <iostream>

int main() {

    AlarmController alarm;

    // Test 1: Initial state
    assert(alarm.isActive());
    assert(!alarm.isAlarmOn());

    // Test 2: Basic hysteresis
    alarm.update(749);
    assert(!alarm.isAlarmOn());

    alarm.update(750);
    assert(!alarm.isAlarmOn());

    alarm.update(799);
    assert(!alarm.isAlarmOn());

    alarm.update(800);
    assert(alarm.isAlarmOn());

    // Test 3: Retain previous ON state
    alarm.update(799);
    assert(alarm.isAlarmOn());

    alarm.update(751);
    assert(alarm.isAlarmOn());

    alarm.update(750);
    assert(!alarm.isAlarmOn());

    // Test 4: Invalid input preserves ON state
    alarm.update(800);
    assert(alarm.isAlarmOn());

    uint8_t previous = alarm.getStatus();

    AlarmController::Result result = alarm.update(1024);

    assert(result == AlarmController::Result::INVALID_READING);
    assert(alarm.getStatus() == previous);

    // Invalid input preserves OFF state
    alarm.update(750);
    assert(!alarm.isAlarmOn());

    previous = alarm.getStatus();

    result = alarm.update(1024);

    assert(result == AlarmController::Result::INVALID_READING);
    assert(alarm.getStatus() == previous);
    assert(!alarm.isAlarmOn());

    // Test 5: Valid extremes
    alarm.update(0);
    assert(!alarm.isAlarmOn());

    alarm.update(1023);
    assert(alarm.isAlarmOn());

    // Test 6: Deactivation
    alarm.deactivate();

    assert(!alarm.isActive());
    assert(!alarm.isAlarmOn());
    assert(alarm.getStatus() == 0);

    // Cannot trigger while inactive
    alarm.update(1023);
    assert(!alarm.isAlarmOn());

    // Reactivation
    alarm.activate();
    alarm.update(1023);

    assert(alarm.isActive());
    assert(alarm.isAlarmOn());

    // Test 7: Reading operator overloading
    Reading a(800);
    Reading b(800);
    Reading c(750);

    assert(a == b);
    assert(a != c);

    // Test 8: Status byte and bitwise operations
    AlarmController statusTest;

    // Initial status: Active, alarm OFF
    assert(statusTest.getStatus() == 0x01);
    assert((statusTest.getStatus() & 0xFC) == 0);

    // Alarm ON: Active + Alarm
    statusTest.update(800);
    assert(statusTest.getStatus() == 0x03);
    assert((statusTest.getStatus() & 0xFC) == 0);

    // Alarm OFF: Active only
    statusTest.update(750);
    assert(statusTest.getStatus() == 0x01);
    assert((statusTest.getStatus() & 0xFC) == 0);

    // Deactivation: Both bits cleared
    statusTest.deactivate();
    assert(statusTest.getStatus() == 0x00);
    assert((statusTest.getStatus() & 0xFC) == 0);

    // Reactivation: Active only
    statusTest.activate();
    assert(statusTest.getStatus() == 0x01);
    assert((statusTest.getStatus() & 0xFC) == 0);


    std::cout << "All host tests passed!" << std::endl;

    return 0;
}