#include <Arduino.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Konfigurasi LCD: Alamat 0x27 (umumnya), 16 kolom, 2 baris
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int LED_PIN = 2;    
const int ADC_PIN = 4;    
const int MAX_SAFE_PWM = 45; 

void setup() {
    Serial.begin(115200);
    
    // Inisialisasi LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("ESP32 PWM-ADC");
    lcd.setCursor(0, 1);
    lcd.print("System Ready...");
    delay(2000);
    lcd.clear();

    // Konfigurasi PWM
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcAttach(LED_PIN, 5000, 8); 
    #else
        ledcSetup(0, 5000, 8);
        ledcAttachPin(LED_PIN, 0);
    #endif

    analogReadResolution(12);
}

void loop() {
    int adcValue = analogRead(ADC_PIN);
    int pwmValue = map(adcValue, 0, 4095, 0, MAX_SAFE_PWM);
    
    // Output ke LED
    #if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        ledcWrite(LED_PIN, pwmValue);
    #else
        ledcWrite(0, pwmValue);
    #endif

    // Tampilkan di LCD
    lcd.setCursor(0, 0);
    lcd.print("ADC Val: ");
    lcd.print(adcValue);
    lcd.print("    "); // Spasi tambahan untuk menghapus sisa angka lama

    lcd.setCursor(0, 1);
    lcd.print("PWM Out: ");
    lcd.print(pwmValue);
    lcd.print("    ");

    // Monitor di Serial
    Serial.printf("ADC: %4d | PWM: %3d\n", adcValue, pwmValue);
    
    delay(100); // Delay sedikit lebih lama agar LCD tidak berkedip (flicker)
}