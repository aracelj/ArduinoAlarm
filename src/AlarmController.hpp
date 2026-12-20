#ifndef ALARM_CONTROLLER_H
#define ALARM_CONTROLLER_H

#include <stdint.h>

class AlarmController {
private:
    static const uint16_t ALARM_ON_THRESHOLD = 800;
    static const uint16_t ALARM_OFF_THRESHOLD = 750;

    static const uint8_t ACTIVE_MASK = 0x01;
    static const uint8_t ALARM_MASK  = 0x02;

    uint8_t status;

public:
    enum class Result : uint8_t {
        OK,
        INVALID_READING
    };

    AlarmController();

    void activate();
    void deactivate();

    Result update(uint16_t reading);

    bool isActive() const;
    bool isAlarmOn() const;

    uint8_t getStatus() const;
};

#endif