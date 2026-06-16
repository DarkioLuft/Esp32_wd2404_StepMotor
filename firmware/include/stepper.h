#pragma once
#include <Arduino.h>
#include "config.h"

class StepperController {
public:
    StepperController();
    void begin();

    // Move um número de graus (+/- relativo à posição atual)
    void moveByDegrees(float degrees);

    // Move para um ângulo absoluto (0–360)
    void moveToAngle(float targetAngle);

    // Movimento contínuo (chamado repetidamente no loop)
    void startContinuous(bool clockwise);
    void stopContinuous();
    void serviceContinuous();   // chamar no loop() quando em modo contínuo

    // Estado
    float  getCurrentAngle()  const { return _currentAngle; }
    bool   isMoving()         const { return _moving || _continuous; }
    bool   isContinuous()     const { return _continuous; }

private:
    float _currentAngle;   // ângulo atual em graus (0–359.999)
    bool  _moving;
    bool  _continuous;
    bool  _cwDirection;    // true = horário

    unsigned long _lastStepTime;   // para movimento contínuo não-bloqueante

    void _step(bool clockwise);
    void _normalizeAngle();
    long _degreesToPulses(float degrees) const;
};
