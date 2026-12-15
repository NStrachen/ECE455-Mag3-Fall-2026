# ECE 455 – MAG3: Proton Precession Magnetometer

**University of Wisconsin–Madison | Electrical and Computer Engineering Senior Design | Fall 2026**

## Project Overview

Our team designed and prototyped a proton precession magnetometer (PPM) to measure the Earth's magnetic field. The project was motivated by underwater aircraft wreckage detection in support of the UW Missing in Action Recovery and Identification Project. The intended application was shallow coastal water surveys at depths of up to 100 ft, with a target magnetic field sensitivity of 1 nT or better. These were design goals, not experimentally demonstrated capabilities.

## How It Works

A proton precession magnetometer uses nuclear magnetic resonance to measure magnetic field strength. A polarization coil generates a magnetic field that polarizes proton magnetic moments. When the polarization field is removed, the protons precess in the ambient magnetic field, inducing a weak, decaying AC signal in the sensing coil. The precession frequency is proportional to the magnetic field strength:

`f = (γ / 2π) × B`

For protons, `γ / 2π ≈ 42.577 MHz/T`. A magnetic field of 50 µT corresponds to approximately 2.13 kHz.

## System Design

```mermaid
flowchart TD
    A[Arduino UNO R4] -->|D7| B[Polarization gate driver and MOSFET]
    B --> C[Polarization coil]
    C -. Magnetic coupling .-> D[Sensing coil]
    A -->|D8| E[MOSFET shunt protection]
    D --> E
    E --> F[INA849 amplifier]
    F --> G[High-pass filter]
    G --> H[Low-pass filter]
    H -. Planned .-> I[ADC protection and level shifting]
    I -. Planned .-> J[Frequency and magnetic field calculation]
```

### Hardware

| Component | Purpose |
| --- | --- |
| Polarization coil and switching PCB | Generate and remove the polarization field |
| Sensing coil | Detect the induced voltage |
| Arduino UNO R4 | Coordinate polarization and sensing timing |
| Sensing MOSFET | Shunt unwanted voltage transients during polarization and settling |
| INA849 instrumentation amplifier | Amplify low-amplitude sensing signals |
| High-pass and low-pass filters | Reduce unwanted frequency components |

### Amplifier and Protection Redesign

- Added two 100 nF supply decoupling capacitors to reduce high-frequency noise on the ±12 V amplifier supply rails.
- Added a 47 Ω output isolation resistor to improve stability when driving capacitive loads.
- Added an Arduino-controlled MOSFET shunt to help prevent large polarization transients from reaching the amplifier.
- Used a 100 kΩ series input resistor to limit transient current and a 1 kΩ gate resistor to limit gate charging current and reduce switching interference.
- Selected a 60.4 Ω gain-setting resistor for a nominal amplifier gain of approximately 100 V/V (40 dB).

The INA849 nominal gain is `G = 1 + 6000 Ω / RG`. Actual gain depends on the installed resistor, frequency, loading and linear operating conditions.

## Arduino Control

The Arduino waits for the user to enter `s` in the serial monitor at 115200 baud before starting a cycle.

| Phase | Nominal duration | D7: Polarization | D8: Sensing shunt |
| --- | ---: | --- | --- |
| Idle | Until commanded | LOW | HIGH |
| Polarization | 3000 ms | HIGH | HIGH |
| Settling | 25 ms | LOW | HIGH |
| Measurement window | 3000 ms | LOW | LOW |
| Reset | Until next cycle | LOW | HIGH |

The built-in LED indicates when polarization is enabled. The measurement window releases the sensing shunt; the current control code does not sample the ADC or calculate magnetic field strength.

## Testing and Results

- Verified polarization switching and delayed sensing MOSFET switching using an oscilloscope. One integrated test showed a switching separation of approximately 10 ms; the control code described above uses 25 ms.
- Demonstrated amplification during an earlier bench test: approximately 27 mVpp input and 297 mVpp output, corresponding to an experimental gain of about 11 V/V. This does not establish the gain of the later 60.4 Ω configuration.
- Tested the high-pass and low-pass filter stages separately.
- During subsequent higher-gain testing, the amplifier overheated and was suspected to be damaged. Time constraints prevented replacement and successful final integrated amplification testing.
- The complete proton precession signal acquisition, magnetic field calculation, sensitivity target and underwater performance were not validated.

### Final Oscilloscope Channel Assignments

| Channel | Signal |
| --- | --- |
| CH1 | Amplifier output |
| CH2 | MOSFET input |
| CH3 | Amplifier input |
| CH4 | Polarization control |

## Repository Contents

- [`ECE455-Schematics/`](./ECE455-Schematics/) – Circuit schematics and design files.
- [`Demo_vid.MOV`](./Demo_vid.MOV) – Project demonstration video (if successfully uploaded to the repository).
- `README.md` – Project overview, design documentation and testing results.

## Future Work

- Replace the damaged amplifier and verify stable, linear gain before reconnecting the sensing circuit.
- Improve transient protection and optimize the sensing blanking interval.
- Integrate and characterize the amplifier and filter stages.
- Add ADC input protection, level shifting, sampling and frequency estimation.
- Calibrate magnetic field measurements against a known reference and validate sensitivity and underwater performance.

## Safety and Testing Notes

The polarization coil can generate large inductive transients. Verify voltage ratings, transient suppression, grounding and current limits before energizing the circuit. The bipolar amplifier output must not be connected directly to the Arduino analog input without suitable protection and level shifting.

## Acknowledgments

Developed as part of ECE 455 Senior Design at the University of Wisconsin–Madison, Fall 2026, by the MAG3 team.
