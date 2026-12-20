#include <avr/io.h>
#include "UnoBoard.hpp"
#include "AlarmController.hpp"
#include "Reading.hpp"

int main() {

    // Initialize hardware.
    led_init();
    adc_init();
    timer_init();
    uart_init();

    // Create controller.
    // Initial state: active, alarm OFF.
    AlarmController controller;

    // Initial LED state: OFF.
    led_set(false);

    while (true) {

        // Wait for next sampling event.
        if (!take_sample_tick()) {
            continue;
        }

        // Start ADC conversion.
        adc_start();

        // Wait for conversion to finish.
        while (!adc_ready()) {
        }

        // Read sensor.
        Reading reading = adc_value();
        
        // Update alarm controller.
        AlarmController::Result result =
            controller.update(reading.getValue());

        // Update LED according to alarm state.
        led_set(controller.isAlarmOn());        

        // Print raw ADC value.
        uart_text("ADC: ");
        uart_number(reading.getValue());

        // Print alarm status.
        uart_text(" | Alarm: ");

        if (result == AlarmController::Result::OK) {
            uart_text(controller.isAlarmOn() ? "ON" : "OFF");
        } else {
            uart_text("INVALID");
        }

        // New serial output line.
        uart_text("\r\n");
    }

    return 0;
}