# Touchscreen concept

The following is a UI wireframe, not an implemented display driver. Actual screen resolution, orientation and library are TBD.

```text
+------------------------------------------------+
| HOME ROASTER                   STATE: ROASTING  |
|                                                |
|  Temperature         Setpoint       Elapsed    |
|  184.3 C             195 C          04:32      |
|                                                |
|  Temperature / time                            |
|  200 |                   ______                |
|  150 |             _____/                      |
|  100 |       _____/                            |
|   25 |______/________________________          |
|                                                |
|  Heat request  52%     RoR +8 C/min             |
|  Airflow       PROVED  First crack: pending    |
|                                                |
|  [ Settings ] [ Mark crack ] [ STOP / COOL ]   |
+------------------------------------------------+
```

## Planned views

- Home / idle: start and settings, explicit readiness status.
- Roast: measured and requested temperatures, trend graph, elapsed time, power request and crack status.
- Settings: setpoint, profile selection, roast duration, permitted airflow adjustment.
- Fault: prominent error description, no automatic restart; explicit reset only after validated prerequisites.
- History: saved roast records and export (future).

An on-screen stop is not a substitute for an independent physical safety shutdown. The current serial console supports only fixed simulated settings and commands, not touch input.
