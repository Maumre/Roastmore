# Test strategy

## Native software tests

Run `bash tests/run.sh` from the repository root. Tests use synthetic data only.

Current coverage:

- PID saturation and invalid numeric readings.
- Idle and airflow-proof states never request heat.
- Airflow loss, excessive temperature, stale data and excessive loop delay latch a simulated fault.
- No restart without explicit reset; reset requires a cool, valid reading.
- Manual first-crack mark and reset for a new roast.
- Cooling and a full simulated roast cycle.
- Synthetic acoustic impulse sequence versus background features.

GitHub Actions is configured to run the native tests and compile the ESP32 simulation. The workflow itself has not yet been executed on GitHub.

## Planned hardware validation (not completed)

- Calibrate temperature sensing and assess location bias and response time.
- Characterize blower pressure, airflow and blocked-flow behavior without heater power.
- Record and label acoustic samples from the blower and actual roasts; measure false positives and missed detections.
- Have appropriately qualified persons design and verify independent safety protections, including overtemperature cutoff, airflow proof, heater disconnect despite an SSR fault, power interruption and safe restart behavior.
- Validate cooling, chaff management, surface temperatures and component ratings before any supervised roast.

Passing the software tests does not establish safe operation of a real machine.
