# Firmware architecture

The ESP32/Arduino target is provisional. The C++ core is independent of Arduino and is testable on a desktop computer.

```mermaid
flowchart TD
  UI[Serial console / future touchscreen] --> CTRL[Roast controller]
  SAMPLE[Simulated temperature and airflow] --> CTRL
  AUDIO[Synthetic peak and RMS features] --> FC[First-crack heuristic]
  FC --> CTRL
  CTRL --> PID[PID controller]
  PID --> REQ[Normalized heater request]
  CTRL --> SIM[Thermal simulator]
  REQ --> SIM
  SIM --> SAMPLE
  CTRL --> LOG[CSV telemetry]
```

## Modules

- `Pid.h`: normalized PID output, derivative on measurement and conditional integration.
- `RoastController.h`: explicit state transitions, airflow proof, fault latch, cooling and manual crack event.
- `Simulation.h`: simplified first-order thermal plant.
- `FirstCrackDetector.h`: counts transient candidates over a time window using peak/RMS ratio. No actual microphone capture or frequency filtering yet.
- `UserInterface.h`: abstract interface and telemetry schema for a future display adapter.
- `main.cpp`: serial commands and CSV telemetry, with no power actuator GPIO.

```mermaid
stateDiagram-v2
  [*] --> Idle
  Idle --> AirflowCheck: explicit start
  AirflowCheck --> Roasting: airflow proved
  AirflowCheck --> Cooling: stop
  Roasting --> Cooling: timeout or stop
  Cooling --> Complete: cooled
  Complete --> AirflowCheck: explicit start
  AirflowCheck --> Fault: timeout or invalid sample
  Roasting --> Fault: invalid sample or airflow loss
  Cooling --> Fault: invalid sample or airflow loss
  Idle --> Fault: invalid sample
  Complete --> Fault: invalid sample
  Fault --> Idle: explicit reset and cool valid sample
```

First crack is a latched event, not a safety state or a command to change heater output. Fault outputs in simulation are zero heat and no blower request; a real machine needs a validated, fault-specific cooling and disconnection policy. Software must not be the only protective layer.

## Next implementation stages

1. Select the controller and display hardware; implement display and serial-independent command handling.
2. Add low-voltage sensor acquisition and measured freshness/diagnostics.
3. Record real microphone audio with the unheated blower running; calculate audio features and evaluate false detections.
4. Design and independently verify heater-disconnection and airflow safety functions before integrating any power outputs.
5. Implement actuator drivers only after the hardware safety review; use a switching strategy compatible with the selected SSR and supply.
