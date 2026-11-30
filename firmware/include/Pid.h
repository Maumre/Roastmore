#pragma once
#include <cmath>

namespace roaster {
inline float clamp(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

// Normalized duty request [0,1]. Gains are for simulation only.
class Pid {
public:
    Pid(float kp, float ki, float kd) : kp_(kp), ki_(ki), kd_(kd) {}
    void reset() { integral_ = 0; previous_ = 0; initialized_ = false; }
    float update(float target, float measured, float dt) {
        if (!std::isfinite(target) || !std::isfinite(measured) ||
            !std::isfinite(dt) || dt <= 0) { reset(); return 0; }
        const float error = target - measured;
        const float derivative = initialized_ ? -(measured - previous_) / dt : 0;
        const float candidate = clamp(integral_ + ki_ * error * dt, -1, 1);
        const float raw = kp_ * error + candidate + kd_ * derivative;
        // Conditional integration prevents windup at saturation.
        if ((raw >= 0 && raw <= 1) || (raw > 1 && error < 0) ||
            (raw < 0 && error > 0)) integral_ = candidate;
        previous_ = measured;
        initialized_ = true;
        return clamp(kp_ * error + integral_ + kd_ * derivative, 0, 1);
    }
private:
    float kp_, ki_, kd_, integral_ = 0, previous_ = 0;
    bool initialized_ = false;
};
}
