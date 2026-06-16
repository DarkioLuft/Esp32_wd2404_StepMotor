#include "stepper.h"

StepperController::StepperController()
    : _currentAngle(0.0f),
      _moving(false),
      _continuous(false),
      _cwDirection(true),
      _lastStepTime(0) {}

void StepperController::begin() {
    pinMode(PIN_STEP,   OUTPUT);
    pinMode(PIN_DIR,    OUTPUT);
    pinMode(PIN_ENABLE, OUTPUT);

    digitalWrite(PIN_STEP,   LOW);
    digitalWrite(PIN_DIR,    LOW);

    // WD-2404: ENA ativo em LOW → habilita o driver
    digitalWrite(PIN_ENABLE, LOW);

    Serial.println("[Stepper] Inicializado.");
}

// ─── Passo único não-bloqueante ──────────────────────────────────────────────
void StepperController::_step(bool clockwise) {
    digitalWrite(PIN_DIR, clockwise ? HIGH : LOW);
    delayMicroseconds(2);          // setup time para o driver

    digitalWrite(PIN_STEP, HIGH);
    delayMicroseconds(STEP_DELAY_US);
    digitalWrite(PIN_STEP, LOW);
    delayMicroseconds(STEP_DELAY_US);

    // Atualiza ângulo
    float degPerPulse = 360.0f / (float)PULSES_PER_REV;
    if (clockwise) {
        _currentAngle += degPerPulse;
    } else {
        _currentAngle -= degPerPulse;
    }
    _normalizeAngle();
}

void StepperController::_normalizeAngle() {
    while (_currentAngle <   0.0f) _currentAngle += 360.0f;
    while (_currentAngle >= 360.0f) _currentAngle -= 360.0f;
}

long StepperController::_degreesToPulses(float degrees) const {
    return (long)((degrees / 360.0f) * (float)PULSES_PER_REV + 0.5f);
}

// ─── Movimento relativo (bloqueante) ─────────────────────────────────────────
void StepperController::moveByDegrees(float degrees) {
    if (degrees == 0) return;

    bool cw = (degrees > 0);
    long pulses = _degreesToPulses(fabsf(degrees));

    _moving = true;
    for (long i = 0; i < pulses; i++) {
        // Permite que o watchdog da ESP32 não estoure em movimentos longos
        if (i % 500 == 0) yield();
        _step(cw);
    }
    _moving = false;

    Serial.printf("[Stepper] Moveu %.2f° → ângulo atual: %.2f°\n", degrees, _currentAngle);
}

// ─── Movimento absoluto (bloqueante) ─────────────────────────────────────────
void StepperController::moveToAngle(float targetAngle) {
    // Normaliza alvo
    while (targetAngle <    0.0f) targetAngle += 360.0f;
    while (targetAngle >= 360.0f) targetAngle -= 360.0f;

    float diff = targetAngle - _currentAngle;

    // Escolhe o caminho mais curto
    if (diff >  180.0f) diff -= 360.0f;
    if (diff < -180.0f) diff += 360.0f;

    moveByDegrees(diff);
}

// ─── Movimento contínuo (não-bloqueante, chamar serviceContinuous() no loop) ──
void StepperController::startContinuous(bool clockwise) {
    _cwDirection = clockwise;
    _continuous  = true;
    _lastStepTime = micros();
    Serial.printf("[Stepper] Contínuo %s\n", clockwise ? "HORÁRIO" : "ANTI-HORÁRIO");
}

void StepperController::stopContinuous() {
    _continuous = false;
    Serial.println("[Stepper] Contínuo PARADO");
}

void StepperController::serviceContinuous() {
    if (!_continuous) return;

    unsigned long now = micros();
    unsigned long period = (unsigned long)(STEP_DELAY_US * 2);

    if (now - _lastStepTime >= period) {
        _lastStepTime = now;
        _step(_cwDirection);
    }
}
