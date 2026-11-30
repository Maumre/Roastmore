#pragma once
#include "RoastController.h"
namespace roaster {
// Future touchscreen adapter consumes telemetry and emits explicit commands.
// No display controller or pin mapping has been chosen.
struct Telemetry {
    State state;
    float temperature, target, elapsed, heaterDuty, rateOfRise;
    bool firstCrack;
};
enum class Command { None, Start, Stop, ResetFault, MarkFirstCrack };
class UserInterface {
public:
    virtual ~UserInterface() = default;
    virtual Command poll() = 0;
    virtual void render(const Telemetry& data) = 0;
};
}
