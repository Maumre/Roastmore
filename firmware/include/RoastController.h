#pragma once
#include "Pid.h"

namespace roaster {
enum class State { Idle, AirflowCheck, Roasting, Cooling, Complete, Fault };
inline const char* stateName(State s) {
    switch (s) {
        case State::Idle: return "idle";
        case State::AirflowCheck: return "airflow_check";
        case State::Roasting: return "roasting";
        case State::Cooling: return "cooling";
        case State::Complete: return "complete";
        case State::Fault: return "fault";
    }
    return "unknown";
}
struct Sample { float temperature; bool sensorValid; bool fresh; bool airflowOk; };
struct Output { float heaterDuty; bool blowerRequested; };
struct Config {
    // Illustrative simulator parameters, NOT safe hardware operating limits.
    float target = 195, maxTemperature = 230, cooledTemperature = 40;
    float duration = 480, airflowProof = 2, airflowTimeout = 10;
};
class RoastController {
public:
    explicit RoastController(Config config = Config()) : config_(config) {}
    State state() const { return state_; }
    bool firstCrack() const { return firstCrack_; }
    float elapsed() const { return elapsed_; }
    bool start(const Sample& s) {
        if ((state_ != State::Idle && state_ != State::Complete) || !valid(s) ||
            s.temperature > config_.cooledTemperature) return false;
        elapsed_ = proof_ = stageTime_ = 0; firstCrack_ = false; pid_.reset();
        state_ = State::AirflowCheck; return true;
    }
    void stop() {
        if (state_ == State::Roasting || state_ == State::AirflowCheck) {
            state_ = State::Cooling; pid_.reset();
        }
    }
    bool resetFault(const Sample& s) {
        if (state_ != State::Fault || !valid(s) || s.temperature > config_.cooledTemperature) return false;
        state_ = State::Idle; pid_.reset(); return true;
    }
    void markFirstCrack() { if (state_ == State::Roasting) firstCrack_ = true; }
    Output tick(const Sample& s, float dt) {
        if (!valid(s) || !std::isfinite(dt) || dt <= 0 || dt > 1.0f) return fault();
        switch (state_) {
        case State::Idle: case State::Complete: return {0, false};
        case State::Fault: return {0, false}; // Physical cooling policy remains TBD.
        case State::AirflowCheck:
            stageTime_ += dt;
            proof_ = s.airflowOk ? proof_ + dt : 0;
            if (proof_ >= config_.airflowProof) { state_ = State::Roasting; pid_.reset(); }
            else if (stageTime_ >= config_.airflowTimeout) return fault();
            return {0, true};
        case State::Roasting:
            if (!s.airflowOk) return fault();
            elapsed_ += dt;
            if (elapsed_ >= config_.duration) { stop(); return {0, true}; }
            return {pid_.update(config_.target, s.temperature, dt), true};
        case State::Cooling:
            if (!s.airflowOk) return fault();
            if (s.temperature <= config_.cooledTemperature) { state_ = State::Complete; return {0, false}; }
            return {0, true};
        }
        return fault();
    }
private:
    bool valid(const Sample& s) const {
        return s.sensorValid && s.fresh && std::isfinite(s.temperature) &&
               s.temperature >= -20 && s.temperature < config_.maxTemperature;
    }
    Output fault() { state_ = State::Fault; pid_.reset(); return {0, false}; }
    Config config_;
    State state_ = State::Idle;
    Pid pid_{0.025f, 0.003f, 0.01f};
    float elapsed_ = 0, proof_ = 0, stageTime_ = 0;
    bool firstCrack_ = false;
};
}
