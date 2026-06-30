#include "stdio.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"

#ifndef PICO_BUZZ_PIN
#define PICO_BUZZ_PIN 4
#endif

void play_tone(uint pin, int frequency_hz, int duration_ms) {
    if (frequency_hz <= 0) {
        gpio_put(pin, 0);
        return;
    }
    
    int period_us = 1000000 / frequency_hz;
    int half_period_us = period_us / 2;
    
    int total_half_periods = (duration_ms * 1000) / half_period_us;
    
    for (int i = 0; i < total_half_periods; i++) {
        gpio_put(pin, i % 2); 
        sleep_us(half_period_us);
    }
    
    gpio_put(pin, 0);
}

int main() {
    stdio_init_all();
    
    gpio_init(PICO_BUZZ_PIN);
    gpio_set_dir(PICO_BUZZ_PIN, GPIO_OUT);
    gpio_put(PICO_BUZZ_PIN, 0);

    while(1) {
       
        play_tone(PICO_BUZZ_PIN, 440, 500);
        
        
        sleep_ms(200);
        
        play_tone(PICO_BUZZ_PIN, 523, 500);
        sleep_ms(200);
    }
}