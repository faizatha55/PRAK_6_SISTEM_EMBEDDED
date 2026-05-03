/*
 * Program ESP32 PWM LED Control - Safe Mode (Tanpa Resistor)
 * Membatasi output PWM agar LED eksternal tidak terbakar
 */

#include <Arduino.h>

const int LED_PIN = 2;    // GPIO2 (Gunakan LED internal atau eksternal)
const int ADC_PIN = 4;    // GPIO4 untuk Potensiometer

// Batas maksimal PWM untuk keamanan (0-255)
// Nilai 40-50 biasanya cukup aman agar LED tidak menarik arus berlebih
const int MAX_SAFE_PWM = 45; 

void setup() {
    Serial.begin(115200);
    
    // Konfigurasi PWM
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcAttach(LED_PIN, 5000, 8); 
    #else
        ledcSetup(0, 5000, 8);
        ledcAttachPin(LED_PIN, 0);
    #endif

    analogReadResolution(12);
    Serial.println("System Started - SAFE MODE ACTIVE");
}

void loop() {
    int adcValue = analogRead(ADC_PIN);
    
    // Membatasi rentang output dari 0 sampai MAX_SAFE_PWM saja
    int pwmValue = map(adcValue, 0, 4095, 0, MAX_SAFE_PWM);
    
    // Tulis nilai ke LED
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcWrite(LED_PIN, pwmValue);
    #else
        ledcWrite(0, pwmValue);
    #endif

    // Monitor nilai
    Serial.printf("ADC: %4d | PWM Safe: %3d (Limited)\n", adcValue, pwmValue);
    
    delay(20);
}