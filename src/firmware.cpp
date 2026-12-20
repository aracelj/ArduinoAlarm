#include <avr/io.h>
#include "UnoBoard.hpp"
#include "AlarmController.hpp"

int main() {

    // Initialize hardware.
    led_init();
    adc_init();
    timer_init();
    uart_init();

    // Create controller.
    AlarmController controller;

    // Start with alarm inactive.
    controller.deactivate();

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
        
        uart_text("ADC: ");
        uart_number(reading.getValue());
        uart_text("\r\n");

        // Update alarm controller.
        // Exact method signature will be confirmed
        // after inspecting AlarmController.hpp.

        // Update LED.
        // Exact status method will be confirmed.

        // Print raw value and status using USART.
    }

    return 0;
}