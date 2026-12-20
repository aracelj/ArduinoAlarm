#ifndef COURSE_READING_HPP
#define COURSE_READING_HPP

#include <stdint.h>

struct Reading {
    uint16_t raw;

    // Equality operator
    bool operator==(const Reading& other) const {
        return raw == other.raw;
    }

    // Inequality operator
    bool operator!=(const Reading& other) const {
        return raw != other.raw;
    }
};

#endif