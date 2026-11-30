# Hardware design (planning)

See [component register](bom.csv) for the initial BOM. No parts have been ordered or qualified by this repository.

The proposed fluid-bed arrangement moves air from a blower through a heating unit and a roasting chamber. Whether airflow also provides sufficient bean agitation remains to be demonstrated. A filter/chaff collector and safe exhaust are required.

## Open design questions

- Batch size and roasting chamber geometry.
- Blower pressure/flow characteristic against the actual chamber restriction.
- Heater power and supply, thermal limits and SSR type, mounting and cooling.
- Sensor type and location (inlet air, exhaust air or bean temperature).
- Independent airflow measurement; a blower command is not evidence of airflow.
- Display dimensions, microphone type and isolation from blower vibration/noise.
- Independent overtemperature protection and a heater disconnect path effective even with a failed-closed SSR.
- Electrical enclosure, insulation, grounding/protection, food-contact materials and chaff management.

No mains wiring instructions or electrical ratings are provided. The assembled hardware requires competent design and review, including protection independent of the firmware. Validate the fault-specific blower/cooling response before using a heater.
