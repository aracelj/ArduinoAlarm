#ifndef COURSE_READING_HPP
#define COURSE_READING_HPP

#include <stdint.h>

class Reading {
private:
    uint16_t value;

public:
    explicit Reading(uint16_t v);

    uint16_t getValue() const;

    bool operator==(const Reading& other) const;
    bool operator!=(const Reading& other) const;
};

#endif