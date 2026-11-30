#pragma once
#include "RoastController.h"
namespace roaster {
// Deliberately simplified thermal model; no GPIO, SSR or blower drivers.
class Simulation {
public:
    Sample sample() const { return {temperature_, sensorValid, true, airflow}; }
    void advance(Output output, float dt) {
        airflow = output.blowerRequested && !blockAirflow;
        const float heat = airflow ? 12.0f * output.heaterDuty : 0;
        const float cooling = (output.blowerRequested ? 0.045f : 0.01f) * (temperature_ - 22);
        temperature_ += (heat - cooling) * dt;
    }
    bool sensorValid = true, blockAirflow = false;
private:
    float temperature_ = 22;
    bool airflow = false;
};
}
