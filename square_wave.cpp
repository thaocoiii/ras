#include <wiringPi.h>
#include <iostream>
#include <signal.h>
#include <stdlib.h>

#define GPIO_PIN 18  // GPIO pin number (BCM numbering)

volatile sig_atomic_t signal_received = 0;

void signal_handler(int signal) {
    signal_received = 1;
}

void togglePin() {
    static bool state = false;
    state = !state;
    digitalWrite(GPIO_PIN, state);
}

int main() {
    // Set up signal handling for clean exit
    signal(SIGINT, signal_handler);

    // Initialize wiringPi
    if (wiringPiSetupGpio() == -1) {
        std::cerr << "Failed to initialize wiringPi." << std::endl;
        return 1;
    }

    // Set the GPIO pin as output
    pinMode(GPIO_PIN, OUTPUT);

    // Calculate the period for 5 kHz signal
    const int frequency = 5000;  // 5 kHz
    const int period_us = 1000000 / frequency;  // Period in microseconds
    const int half_period_us = period_us / 2;

    // Main loop to generate the square wave
    while (!signal_received) {
        togglePin();
        delayMicroseconds(half_period_us);
    }

    // Clean up and exit
    digitalWrite(GPIO_PIN, LOW);
    std::cout << "Exiting..." << std::endl;
    return 0;
}