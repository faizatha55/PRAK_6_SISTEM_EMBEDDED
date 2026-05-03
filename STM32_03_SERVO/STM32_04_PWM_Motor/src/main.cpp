#include <Arduino.h>
#include <Servo.h>

/**
 * PROYEK: Kontrol Sudut Motor Servo SG90 via Potensiometer (STM32)
 * --------------------------------------------------
 * Komponen:
 * 1. STM32 (F103C8T6 / Blue Pill)
 * 2. Motor Servo SG90
 * 3. Potensiometer (10k Ohm)
 * * Koneksi Fisik:
 * - Potensiometer: Pin Tengah -> PA0 (ADC1_IN0)
 * - Servo: Kabel Oranye (Sinyal) -> PA1 (PWM/TIM2_CH2)
 * - Servo: Merah -> 5V (Gunakan pin 5V STM32 atau sumber eksternal)
 * - Servo: Cokelat -> GND
 */

// Menggunakan constexpr untuk efisiensi memori (Standar C++)
constexpr int pinPotensio = PA0;    
constexpr int pinServo = PA1;       
constexpr int resolusiADC = 12;     // STM32 ADC: 0 - 4095

// Objek Servo
Servo servoMotor;

void setup() {
    // Inisialisasi Serial (Default UART1: PA9 TX, PA10 RX)
    Serial.begin(115200);
    delay(1000);
    
    // Konfigurasi ADC STM32
    analogReadResolution(resolusiADC);
    
    /**
     * Menghubungkan Servo ke pin PA1.
     * Pulsa standar SG90: 500us (0°) hingga 2400us (180°).
     * Menggunakan library Servo.h jauh lebih presisi daripada analogWrite() manual.
     */
    if (!servoMotor.attach(pinServo, 500, 2400)) {
        Serial.println("Gagal menginisialisasi Servo pada pin ini!");
    }

    Serial.println("\n==============================================");
    Serial.println("   KONTROL SERVO SG90 - STM32 (C++ PRO)      ");
    Serial.println("==============================================");
    Serial.println("Log Sistem:");
}

void loop() {
    // 1. Membaca nilai ADC dari potensiometer (0 - 4095)
    int nilaiADC = analogRead(pinPotensio);
    
    // 2. Mapping nilai ADC ke sudut (0 - 180 derajat)
    int sudut = map(nilaiADC, 0, 4095, 0, 180);
    
    // 3. Menggerakkan Servo
    servoMotor.write(sudut);
    
    // 4. Monitoring ke Serial
    Serial.print("Potensio: ");
    Serial.print(nilaiADC);
    Serial.print(" | Sudut: ");
    Serial.print(sudut);
    Serial.println("°");
    
    // Delay 50ms untuk kestabilan mekanik servo
    delay(50);
}