#include <Arduino.h>
#include "RoastController.h"
#include "Simulation.h"
#include "FirstCrackDetector.h"
#include "UserInterface.h"

using namespace roaster;
// SIMULATION ONLY: this firmware never configures or drives power-control pins.
Config config;
RoastController controller(config);
Simulation plant;
FirstCrackDetector detector;
uint32_t lastStep = 0, lastLog = 0;
float lastTemperature = 22, ror = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("# SIMULATION ONLY | s=start x=stop r=reset c=mark crack");
    Serial.println("# a=toggle airflow blockage v=toggle sensor fault p=synthetic pop");
    Serial.println("ms,state,temperature_c,target_c,heater_request,ror_c_min,first_crack");
    lastStep = lastLog = millis();
}

void loop() {
    while (Serial.available()) {
        switch (Serial.read()) {
        case 's': if (controller.start(plant.sample())) detector.reset(); break;
        case 'x': controller.stop(); break;
        case 'r': controller.resetFault(plant.sample()); break;
        case 'c': controller.markFirstCrack(); break;
        case 'p':
            if (controller.state() == State::Roasting && detector.update(0.7f, 0.05f, millis()))
                controller.markFirstCrack();
            break;
        case 'a': plant.blockAirflow = !plant.blockAirflow; break;
        case 'v': plant.sensorValid = !plant.sensorValid; break;
        default: break;
        }
    }
    const uint32_t now = millis();
    if (now - lastStep < 100) return;
    const float dt = (now - lastStep) / 1000.0f;
    lastStep = now;
    const Sample sample = plant.sample();
    const Output output = controller.tick(sample, dt);
    plant.advance(output, dt > 1 ? 0.1f : dt);
    if (now - lastLog >= 1000) {
        const float instantaneous = (sample.temperature - lastTemperature) * 60000.0f / (now - lastLog);
        ror = 0.8f * ror + 0.2f * instantaneous;
        lastLog = now;
        lastTemperature = sample.temperature;
        Serial.printf("%lu,%s,%.2f,%.2f,%.3f,%.2f,%d\n", (unsigned long)now,
            stateName(controller.state()), sample.temperature, config.target,
            output.heaterDuty, ror, controller.firstCrack());
    }
}
