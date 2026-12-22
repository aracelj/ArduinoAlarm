#include <avr/io.h>

#include "UnoBoard.hpp"
#include "AlarmController.hpp"
#include "Reading.hpp"

int main() {

    // Initialize hardware peripherals.
    led_init();
    adc_init();
    timer_init();
    uart_init();

    // Create alarm controller.
    // Initial state: Active, Alarm OFF.
    AlarmController controller;

    // Initialize LED to OFF.
    led_set(false);

    while (true) {

        // Wait for the next sampling event.
        if (!take_sample_tick()) {
            continue;
        }

        // Start ADC conversion.
        adc_start();

        // Wait until ADC conversion is complete.
        while (!adc_ready()) {
        }

        // Obtain sensor reading.
        Reading reading = adc_value();
        uint16_t adcValue = reading.getValue();

        // Update alarm controller using ADC reading.
        AlarmController::Result result =
            controller.update(adcValue);

        // Update LED according to alarm state.
        led_set(controller.isAlarmOn());

        // Display ADC reading.
        uart_text("ADC: ");
        uart_number(adcValue);

        // Display controller status.
        uart_text(" | Active: ");
        uart_text(controller.isActive() ? "ON" : "OFF");

        // Display alarm status.
        uart_text(" | Alarm: ");

        if (result == AlarmController::Result::INVALID_READING) {
            uart_text("INVALID");
        }
        else {
            uart_text(controller.isAlarmOn() ? "ON" : "OFF");
        }

        // Send newline to serial monitor.
        uart_text("\r\n");
    }

    return 0;
}