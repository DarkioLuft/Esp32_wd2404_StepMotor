#pragma once

// ─── WiFi ───────────────────────────────────────────────────────────────────
#define WIFI_SSID     "EngSoftware"
#define WIFI_PASSWORD "software"

// ─── Pinos da ESP32 ─────────────────────────────────────────────────────────
// Os sinais vão via optoacoplador: ESP32 (3.3V) → optoacoplador → WD-2404 (12V)
#define PIN_STEP    18   // STEP — pulso de passo
#define PIN_DIR     19   // DIR  — direção (HIGH = horário, LOW = anti-horário)
#define PIN_ENABLE  21   // ENA  — habilitar driver (LOW = ativo no WD-2404)

// ─── Motor SM-1.8-D12-CS ────────────────────────────────────────────────────
// Passo base: 1.8° por passo completo → 200 passos/volta
#define STEPS_PER_REV       25/2

// Microstepping configurado no WD-2404 (ajuste conforme as chaves DIP do driver)
// Valores comuns: 1, 2, 4, 8, 16, 32
// Para 1/16: 3200 pulsos/volta → maior suavidade
#define MICROSTEP_DIVISOR   16

#define PULSES_PER_REV      (STEPS_PER_REV * MICROSTEP_DIVISOR)  // 3200

// ─── Velocidade ─────────────────────────────────────────────────────────────
// Período do pulso STEP em microssegundos (metade ON, metade OFF)
// Menor = mais rápido. Mínimo seguro ~100 µs (5000 pps) para a maioria dos motores.
// 500 µs → 2000 pps → ~0,625 rot/s → ~37 RPM (com 1/16 step)
#define STEP_DELAY_US       500
