#include "Reading.hpp"

Reading::Reading(uint16_t v) : value(v) {}

uint16_t Reading::getValue() const {
    return value;
}

bool Reading::operator==(const Reading& other) const {
    return value == other.value;
}

bool Reading::operator!=(const Reading& other) const {
    return value != other.value;
}