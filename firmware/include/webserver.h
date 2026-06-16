#pragma once
#include <ESPAsyncWebServer.h>
#include "stepper.h"

void setupWebServer(AsyncWebServer &server, StepperController &stepper);
