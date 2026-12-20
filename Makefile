# AVR toolchain
AVR_CXX = avr-g++
AVR_OBJCOPY = avr-objcopy
AVR_SIZE = avr-size

# Desktop compiler for host tests
HOST_CXX = g++

# Target configuration
MCU = atmega328p
TARGET = firmware

# AVR compiler settings
CXXFLAGS = -mmcu=$(MCU) -DF_CPU=16000000UL \
           -std=c++17 -Os -Wall -Wextra \
           -fno-exceptions -Isrc

# Host compiler settings
HOST_CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc

# AVR source files
AVR_SOURCES = $(wildcard src/*.cpp)
AVR_OBJECTS = $(patsubst src/%.cpp,build/%.o,$(AVR_SOURCES))

.PHONY: all clean host-test size

# Default target
all: build/$(TARGET).hex size

# Create and compile AVR object files
build/%.o: src/%.cpp src/AlarmController.hpp src/Reading.hpp src/UnoBoard.hpp
	@if not exist build mkdir build
	$(AVR_CXX) $(CXXFLAGS) -c $< -o $@

# Link firmware
build/$(TARGET).elf: $(AVR_OBJECTS)
	$(AVR_CXX) -mmcu=$(MCU) $^ -o $@

# Generate HEX file
build/$(TARGET).hex: build/$(TARGET).elf
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@

# Display memory usage
size: build/$(TARGET).elf
	$(AVR_SIZE) $<

# Run desktop host tests
host-test:
	@if not exist build mkdir build
	$(HOST_CXX) $(HOST_CXXFLAGS) tests/host_tests.cpp src/AlarmController.cpp src/Reading.cpp -o build/host_tests.exe
	build/host_tests.exe

# Remove generated files
clean:
	if exist build rmdir /s /q build