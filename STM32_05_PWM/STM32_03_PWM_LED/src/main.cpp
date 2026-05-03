#include <Arduino.h>

// ==========================================
// Program: PWM LED Control via Potentiometer
// Microcontroller: STM32 Bluepill F103C8
// ==========================================

// Pin Configuration
#define LED_PIN PA0              // PWM Output untuk LED
#define ADC_PIN PA1              // ADC Input dari Potentiometer

// Constants
#define ADC_MAX 4095             // 12-bit ADC maximum value
#define PWM_MAX 255              // 8-bit PWM maximum value
#define VREF 3.3                 // Reference voltage (3.3V)
#define UPDATE_DELAY 100         // Delay dalam milidetik

// Variables
uint16_t adc_value = 0;          // Nilai ADC raw dari potentiometer
uint16_t pwm_value = 0;          // Nilai PWM untuk mengontrol LED
float voltage = 0.0;             // Tegangan input (0-3.3V)
float brightness_percent = 0.0;  // Persentase brightness LED (0-100%)
static unsigned long last_update = 0;  // Untuk timing display

// ==========================================
// SETUP Function
// ==========================================
void setup() {
    // Initialize Serial Communication
    Serial.begin(115200);
    delay(2000);
    
    // Configure GPIO Pins
    pinMode(LED_PIN, OUTPUT);
    pinMode(ADC_PIN, INPUT_ANALOG);
    
    // Display Header Information
    Serial.println("\n");
    Serial.println("=========================================");
    Serial.println("   PWM LED Control via Potentiometer");
    Serial.println("   STM32 Bluepill F103C8");
    Serial.println("=========================================");
    Serial.println("");
    Serial.println("HARDWARE CONFIGURATION:");
    Serial.println("  - Potentiometer Input  : PA1 (ADC)");
    Serial.println("  - LED Output           : PA0 (PWM)");
    Serial.println("  - ADC Resolution       : 12-bit (0-4095)");
    Serial.println("  - PWM Resolution       : 8-bit (0-255)");
    Serial.println("  - Reference Voltage    : 3.3V");
    Serial.println("  - Update Rate          : 10 Hz (100ms)");
    Serial.println("");
    Serial.println("INSTRUCTIONS:");
    Serial.println("  - Putarkan potentiometer untuk mengubah brightness LED");
    Serial.println("  - Lihat perubahan nilai di Serial Monitor");
    Serial.println("");
    Serial.println("=========================================");
    Serial.println("");
    Serial.println("   ADC Value  |  Voltage  | PWM | Brightness | LED Status");
    Serial.println("--------------------------------------------------------------");
    
    last_update = millis();
}

// ==========================================
// LOOP Function
// ==========================================
void loop() {
    // Read ADC value from Potentiometer (PA1)
    adc_value = analogRead(ADC_PIN);
    
    // Convert ADC value (0-4095) to PWM value (0-255)
    // Formula: pwm = (adc / 4095) * 255
    pwm_value = map(adc_value, 0, ADC_MAX, 0, PWM_MAX);
    
    // Calculate voltage from ADC value
    // Formula: voltage = (adc / 4095) * 3.3
    voltage = (adc_value / (float)ADC_MAX) * VREF;
    
    // Calculate brightness percentage
    // Formula: brightness = (pwm / 255) * 100
    brightness_percent = (pwm_value / (float)PWM_MAX) * 100.0;
    
    // Write PWM signal to LED (PA0)
    analogWrite(LED_PIN, pwm_value);
    
    // Display ADC and PWM values on Serial Monitor
    Serial.printf("  %4d/4095  |  %1.2fV    | %3d | %6.1f%%   |", 
                  adc_value, 
                  voltage, 
                  pwm_value, 
                  brightness_percent);
    
    // Display visual status bar
    Serial.printf(" [");
    for (int i = 0; i < 10; i++) {
        if (i < (brightness_percent / 10.0)) {
            Serial.print("█");
        } else {
            Serial.print("░");
        }
    }
    Serial.println("]");
    
    // Delay untuk update rate
    delay(UPDATE_DELAY);
}
