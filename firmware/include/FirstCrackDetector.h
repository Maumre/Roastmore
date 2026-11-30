#pragma once
#include <cmath>
#include <cstdint>

namespace roaster {
// Experimental feature-level detector, not raw microphone processing.
// Input: normalized peak and RMS per audio frame, monotonic timestamp in ms.
class FirstCrackDetector {
public:
    void reset() { count_ = 0; last_ = first_ = 0; detected_ = false; }
    bool update(float peak, float rms, uint32_t now) {
        if (detected_) return true;
        if (!std::isfinite(peak) || !std::isfinite(rms) || rms < 0 || peak > 1 || peak < rms) return false;
        if (count_ && now - first_ > 5000) count_ = 0;
        if (peak >= 0.35f && peak >= 4 * (rms + 0.001f) &&
            (!count_ || now - last_ >= 150)) {
            if (!count_) first_ = now;
            last_ = now;
            if (++count_ >= 4) detected_ = true;
        }
        return detected_;
    }
private:
    unsigned count_ = 0;
    uint32_t last_ = 0, first_ = 0;
    bool detected_ = false;
};
}
