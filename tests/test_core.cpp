#include <cassert>
#include <cmath>
#include <iostream>
#include "Pid.h"
#include "RoastController.h"
#include "FirstCrackDetector.h"
#include "Simulation.h"
using namespace roaster;

void proveAirflow(RoastController& c, Sample s) {
    s.airflowOk = true;
    for (int i = 0; i < 4; ++i) assert(c.tick(s, 0.5f).heaterDuty == 0);
    assert(c.state() == State::Roasting);
}
int main() {
    Pid p(0.1f, 0.01f, 0.01f);
    assert(p.update(100, 0, 0.1f) == 1);
    assert(p.update(100, 110, 0.1f) == 0);
    assert(p.update(100, NAN, 0.1f) == 0);
    const Sample cold{22, true, true, false};
    const Sample flowing{22, true, true, true};
    RoastController c;
    assert(c.tick(cold, 0.5f).heaterDuty == 0);
    assert(c.start(cold));
    assert(c.tick(cold, 0.5f).heaterDuty == 0);
    proveAirflow(c, flowing);
    assert(c.tick(flowing, 0.5f).heaterDuty > 0);
    c.markFirstCrack(); assert(c.firstCrack());
    assert(c.tick(cold, 0.5f).heaterDuty == 0 && c.state() == State::Fault);
    assert(!c.start(cold)); assert(c.resetFault(cold));
    assert(c.start(cold)); assert(!c.firstCrack());
    proveAirflow(c, flowing);
    assert(c.tick({250, true, true, true}, 0.5f).heaterDuty == 0 && c.state() == State::Fault);
    assert(!c.resetFault({100, true, true, true}));
    assert(c.resetFault(cold));
    assert(c.start(cold)); proveAirflow(c, flowing);
    assert(c.tick({22, true, false, true}, 0.5f).heaterDuty == 0 && c.state() == State::Fault);
    assert(c.resetFault(cold)); assert(c.start(cold)); proveAirflow(c, flowing);
    c.stop(); assert(c.tick({100,true,true,true}, 0.5f).heaterDuty == 0);
    assert(c.state() == State::Cooling);
    assert(!c.tick(flowing, 0.5f).blowerRequested && c.state() == State::Complete);
    RoastController timeout; assert(timeout.start(cold));
    for (int i = 0; i < 20; ++i) assert(timeout.tick(cold, 0.5f).heaterDuty == 0);
    assert(timeout.state() == State::Fault);
    RoastController timing; assert(timing.start(cold));
    assert(timing.tick(flowing, 1.5f).heaterDuty == 0 && timing.state() == State::Fault);
    FirstCrackDetector d;
    for (unsigned i = 0; i < 10; ++i) assert(!d.update(0.2f, 0.1f, i*100));
    for (unsigned i = 0; i < 3; ++i) assert(!d.update(0.7f, 0.05f, 1000+i*200));
    assert(d.update(0.7f, 0.05f, 1600)); d.reset();
    assert(!d.update(0.7f, 0.05f, 1800));
    RoastController full; Simulation sim; assert(full.start(sim.sample()));
    float maxTemp = 0;
    for (int i = 0; i < 7000 && full.state() != State::Complete; ++i) {
        auto out = full.tick(sim.sample(), 0.1f);
        assert(out.heaterDuty >= 0 && out.heaterDuty <= 1);
        sim.advance(out, 0.1f);
        maxTemp = std::fmax(maxTemp, sim.sample().temperature);
        assert(full.state() != State::Fault);
    }
    assert(full.state() == State::Complete && maxTemp > 180 && maxTemp < 230);
    std::cout << "All core tests passed. Simulated peak temperature: " << maxTemp << " C\n";
}
