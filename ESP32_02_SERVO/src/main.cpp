/*
 * Program ESP32 Servo Control dengan Potensiometer
 * Mengatur sudut Servo (0-180 derajat) menggunakan nilai ADC
 * * PIN YANG DIGUNAKAN:
 * - GPIO 18 (SERVO_PIN) : Output PWM untuk Data Servo (Orange/Kuning)
 * - GPIO 4  (ADC_PIN)   : Input Analog untuk Potensiometer (Tengah)
 */

#include <Arduino.h>

// Definisi Pin
const int SERVO_PIN = 18; 
const int ADC_PIN = 4;    

// Konfigurasi PWM untuk Servo
const int freq = 50;           // Frekuensi Servo standar adalah 50Hz
const int resolution = 12;     // Menggunakan resolusi 12-bit (0-4095) agar lebih presisi

// Nilai Pulse Width untuk Servo standar (0 - 180 derajat)
// Biasanya Servo bekerja pada 0.5ms hingga 2.5ms
// Dalam resolusi 12-bit pada 50Hz: 0.5ms = ~102, 2.5ms = ~512
const int minPulse = 102; 
const int maxPulse = 512;

void setup() {
    Serial.begin(115200);

    // Setup PWM untuk Servo
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcAttach(SERVO_PIN, freq, resolution);
    #else
        ledcSetup(0, freq, resolution);
        ledcAttachPin(SERVO_PIN, 0);
    #endif

    analogReadResolution(12);
    Serial.println("Servo Control Ready!");
}

void loop() {
    // Baca nilai potensiometer (0-4095)
    int adcValue = analogRead(ADC_PIN);
    
    // Map nilai ADC ke rentang Pulse Width Servo (minPulse - maxPulse)
    int servoDuty = map(adcValue, 0, 4095, minPulse, maxPulse);
    
    // Map nilai ADC ke Sudut (0 - 180) hanya untuk tampilan Serial
    int angle = map(adcValue, 0, 4095, 0, 180);

    // Tulis nilai ke Servo
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcWrite(SERVO_PIN, servoDuty);
    #else
        ledcWrite(0, servoDuty);
    #endif

    // Tampilkan data ke Serial Monitor
    Serial.printf("ADC: %4d | Sudut: %3d | Duty: %d\n", adcValue, angle, servoDuty);
    
    delay(15); // Delay kecil untuk stabilitas servo
}