# Open Source Home Roaster

An open-source DIY coffee roaster based on hot-air roasting, designed for home use. The goal is to build an affordable, modular and reproducible machine with adjustable roasting profiles, real-time temperature control and automatic first-crack detection.

> **Project status:** Early development / concept phase. Hardware, firmware and safety systems are not yet validated. This repository does not currently provide a ready-to-build or safe-to-operate appliance.

## Project goals

- Roast coffee using a controlled stream of hot air.
- Adjust roasting parameters using a touchscreen interface.
- Measure and monitor temperature throughout the roast.
- Regulate heating power automatically using a solid-state relay (SSR).
- Detect first crack acoustically using a microphone.
- Support repeatable roast profiles and a modular hardware design.
- Document the design, firmware and build process for the open-source community.

## System architecture

```mermaid
flowchart LR
    A[Blower] --> B[Air heater]
    B --> C[Roasting chamber]
    C --> D[Exhaust / chaff collection]
    T[Temperature sensor] --> M[Microcontroller]
    MIC[Microphone] --> M
    UI[Touchscreen] <--> M
    M --> SSR[Solid-state relay]
    SSR --> B
    M -. Planned speed control .-> A
    S[Independent safety system] -. Heater shutdown .-> B
```

The blower supplies airflow through the heating element and into the roasting chamber. A microcontroller reads the temperature sensor, calculates the required heating power and controls the heater through an SSR. The microphone provides acoustic information for first-crack detection, while the touchscreen serves as the user interface.

The diagram is conceptual and does not represent an electrical wiring plan.

## Hardware

| Component | Purpose | Selection |
| --- | --- | --- |
| Blower | Generates airflow through the roasting chamber | TBD |
| Air heating element | Heats the incoming air | TBD |
| Solid-state relay (SSR) | Switches heater power | TBD; matched to heater and supply |
| Microcontroller | Temperature control, signal processing and interface | TBD; ESP32 is a candidate |
| Touchscreen | Settings, live data and roast control | TBD |
| Temperature sensor | Temperature measurement and feedback | TBD; thermocouple is a candidate |
| Microphone | Acoustic first-crack detection | TBD |
| Roasting chamber | Contains the coffee beans during roasting | TBD |
| Chaff collection | Separates loose coffee chaff from exhaust airflow | TBD |
| Independent safety system | Prevents unsafe heater operation | TBD |

## Firmware and control

### Temperature control

The planned controller compares the measured temperature with a target temperature and adjusts heater output through the SSR. A PID controller is a candidate for closed-loop control. The final control strategy will depend on the selected heater, SSR, sensor and thermal response of the machine.

Planned functionality:

- Adjustable temperature setpoints and time-dependent roast profiles.
- Live temperature and heater output display.
- Temperature logging and rate of rise (RoR, in °C/min).
- Sensor fault detection and safe heater shutdown.
- Independent airflow monitoring before heating is enabled.

Sensor position is an open design decision. Inlet-air temperature, exhaust-air temperature and bean temperature are different measurements and must not be treated as interchangeable. Additional sensors may be added after initial testing.

### Airflow control

The blower must provide adequate airflow for roasting and cooling. Adjustable blower speed is a proposed feature, subject to the blower and driver selection. Minimum safe airflow must be verified before and during heater operation.

### Acoustic first-crack detection

The microphone will capture the characteristic popping sounds produced by coffee beans during first crack. The proposed approach is to filter background noise, identify short acoustic impulses and evaluate their frequency over time.

The detection algorithm will be tested against manually annotated roasts and recordings of blower noise. The user should be able to confirm or mark first crack manually. Acoustic detection is not a safety function and will not be the sole trigger for heater shutdown.

### Touchscreen interface

Planned interface features:

- Target temperature and roast duration settings.
- Roast start, stop and cooling controls.
- Live temperature, elapsed time and heating output.
- Airflow adjustment, if supported by the hardware.
- Temperature graph and rate of rise.
- First-crack indication and manual event marking.
- Saved roast profiles and roast history (future feature).
- Fault and warning messages.

## Roast workflow

1. **Idle / self-check:** Verify sensor readings, safety conditions and system readiness.
2. **Airflow / preheat:** Establish sufficient airflow before enabling heat; preheat if the final design requires it.
3. **Roasting:** Follow the selected temperature profile while monitoring temperature and airflow.
4. **First crack:** Detect or manually mark first crack and monitor the development phase.
5. **Cooling:** Switch off the heater and maintain appropriate cooling airflow until a validated safe condition is reached.
6. **Complete:** Save roast data and return to idle.

A fault state must override the normal roast workflow and disable heating. The appropriate blower response depends on the type of fault.

## Safety requirements

A hot-air coffee roaster combines high temperatures, potentially hazardous electrical power, combustible coffee chaff and moving air. Safety is a core design requirement, not an optional firmware feature.

The design must include:

- Independent overtemperature protection capable of interrupting heater power without relying on the microcontroller or SSR.
- A heater power-disconnection path that remains effective if the SSR fails closed.
- Verified airflow interlock to prevent heating with insufficient airflow.
- Fail-safe heater shutdown on sensor faults, controller faults or power interruptions, with no automatic restart of heating after a fault.
- Appropriate electrical protection, earthing where required, insulation, enclosure and component temperature ratings.
- Safe chaff collection, heat-resistant materials, ventilation and protection against contact with hot surfaces.
- A validated cooling procedure and an accessible stop function.

The prototype must be supervised during operation. Electrical and thermal protection must be designed, reviewed and tested by appropriately qualified persons before heater operation. No electrical ratings, temperature limits or safety certifications have been established yet.

## Proposed repository structure

```text
.
├── README.md
├── firmware/        # Controller, user interface and detection algorithms
├── hardware/        # Schematics, component selection and bill of materials
├── cad/             # Mechanical design and printable parts
├── docs/            # Build instructions, architecture and safety documentation
├── tests/           # Control, sensor and safety test procedures
└── data/            # Roast profiles and anonymized test recordings
```

These directories are proposed and may not exist yet.

## Development roadmap

- [ ] Define target batch size and roasting chamber concept.
- [ ] Select blower, heater, temperature sensor and controller.
- [ ] Design the independent electrical and thermal safety systems.
- [ ] Test temperature measurement and airflow without heating.
- [ ] Implement and validate heater control and fault shutdown.
- [ ] Develop the touchscreen interface.
- [ ] Build and test the roasting chamber and chaff collection.
- [ ] Implement roast profiles and temperature logging.
- [ ] Collect acoustic data and develop first-crack detection.
- [ ] Validate the complete system, including failure scenarios.
- [ ] Publish CAD files, schematics, bill of materials and build instructions.

## Contributing

Ideas, design feedback, test results and contributions are welcome. Please document proposed hardware changes, assumptions and relevant safety considerations in an issue or pull request. Never treat untested designs as validated solutions.

## License

The project is intended to be open source. The software, hardware and documentation licenses have not yet been selected. A license must be added before the repository can grant open-source reuse rights.
