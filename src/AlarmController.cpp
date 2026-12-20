#include "AlarmController.hpp"

AlarmController::AlarmController() : status(ACTIVE_MASK) {}

void AlarmController::activate() {
    status |= ACTIVE_MASK;
}

void AlarmController::deactivate() {
    status &= static_cast<uint8_t>(~ACTIVE_MASK);
    status &= static_cast<uint8_t>(~ALARM_MASK);
}

AlarmController::Result AlarmController::update(uint16_t reading) {

    // Reject invalid sensor values.
    if (reading > 1023) {
        return Result::INVALID_READING;
    }

    // Inactive system cannot trigger the alarm.
    if (!isActive()) {
        return Result::OK;
    }

    // Hysteresis.
    if (reading >= ALARM_ON_THRESHOLD) {
        status |= ALARM_MASK;
    }
    else if (reading <= ALARM_OFF_THRESHOLD) {
        status &= static_cast<uint8_t>(~ALARM_MASK);
    }

    // Between 751 and 799, keep previous state.
    return Result::OK;
}

bool AlarmController::isActive() const {
    return (status & ACTIVE_MASK) != 0;
}

bool AlarmController::isAlarmOn() const {
    return (status & ALARM_MASK) != 0;
}

uint8_t AlarmController::getStatus() const {
    return status;
}