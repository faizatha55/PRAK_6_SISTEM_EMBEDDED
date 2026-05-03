#include <Arduino.h>

/**
 * PROYEK: Kontrol Brightness LED melalui DAC ESP32
 * -----------------------------------------------
 * Komponen:
 * 1. ESP32 (GPIO25 adalah DAC1)
 * 2. LED (Anoda ke GPIO25)
 * 3. Resistor 220-330 Ohm (Katoda LED ke Resistor, lalu ke GND)
 */

// Menggunakan constexpr sebagai standar C++ untuk definisi konstanta
constexpr int dacPin = 25;     // GPIO25 untuk DAC1 (Built-in)
constexpr int maxVal = 255;    // Resolusi DAC ESP32 adalah 8-bit (0-255)

int currentBrightness = 0;

/**
 * Menampilkan status nilai DAC dan estimasi tegangan ke Serial Monitor
 */
void displayStatus() {
    // Menghitung estimasi tegangan output (Vout = (val / 255) * 3.3V)
    float voltage = (static_cast<float>(currentBrightness) * 3.3f) / 255.0f;
    
    Serial.print(">>> Status - Nilai DAC: ");
    Serial.print(currentBrightness);
    Serial.print(" | Estimasi Tegangan: ");
    Serial.print(voltage, 2);
    Serial.println(" V");
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    // Konfigurasi pin sebagai output
    pinMode(dacPin, OUTPUT);
    
    Serial.println("\n==========================================");
    Serial.println("   KONTROL BRIGHTNESS LED (ESP32 DAC)     ");
    Serial.println("==========================================");
    Serial.println("Skema:");
    Serial.println("[GPIO25] -- [LED +] | [LED -] -- [R 220] -- [GND]");
    Serial.println("\nInstruksi:");
    Serial.println("- Masukkan angka 0-255 untuk set terang");
    Serial.println("- Ketik 'u' untuk Ramp Up (Meredup ke Terang)");
    Serial.println("- Ketik 'd' untuk Ramp Down (Terang ke Redup)");
    Serial.println("- Ketik 'p' untuk Pulse (Efek Bernapas)");
    Serial.println("------------------------------------------");
}

/**
 * Efek transisi dari gelap ke terang secara perlahan
 */
void rampUp() {
    Serial.println("\n[Action] Memulai Ramp Up...");
    for (int i = 0; i <= maxVal; ++i) {
        currentBrightness = i;
        dacWrite(dacPin, currentBrightness);
        if (i % 25 == 0) Serial.print("."); 
        delay(15);
    }
    Serial.println(" Selesai!");
    displayStatus();
}

/**
 * Efek transisi dari terang ke gelap secara perlahan
 */
void rampDown() {
    Serial.println("\n[Action] Memulai Ramp Down...");
    for (int i = maxVal; i >= 0; --i) {
        currentBrightness = i;
        dacWrite(dacPin, currentBrightness);
        if (i % 25 == 0) Serial.print(".");
        delay(15);
    }
    Serial.println(" Selesai!");
    displayStatus();
}

/**
 * Efek bernapas (fading in and out)
 */
void pulseEffect() {
    Serial.println("\n[Action] Efek Pulse (3x)...");
    for (int cycle = 0; cycle < 3; ++cycle) {
        for (int i = 0; i <= maxVal; ++i) {
            dacWrite(dacPin, i);
            delay(5);
        }
        for (int i = maxVal; i >= 0; --i) {
            dacWrite(dacPin, i);
            delay(5);
        }
    }
    dacWrite(dacPin, currentBrightness); // Kembalikan ke nilai sebelumnya
    Serial.println(" Selesai!");
}

void loop() {
    if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n');
        input.trim();
        input.toLowerCase();

        if (input == "u") {
            rampUp();
        } 
        else if (input == "d") {
            rampDown();
        }
        else if (input == "p") {
            pulseEffect();
        }
        else {
            // Validasi apakah input adalah angka untuk kecerahan
            if (input.length() > 0 && isDigit(input[0])) {
                int val = input.toInt();
                if (val >= 0 && val <= 255) {
                    currentBrightness = val;
                    dacWrite(dacPin, currentBrightness);
                    Serial.print("[OK] ");
                    displayStatus();
                } else {
                    Serial.println("[Error] Masukkan nilai antara 0 - 255");
                }
            } else {
                Serial.println("[Error] Input tidak dikenal! Gunakan 0-255, 'u', 'd', atau 'p'");
            }
        }
    }
}