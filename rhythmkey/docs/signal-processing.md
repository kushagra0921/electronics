# RHYTHMKEY signal-processing pipeline

The following stages and numeric specifications are supplied project details, not measurements newly taken during this reconstruction.

1. **Sampling:** 4 kHz nominal sample rate.
2. **ADC:** 12-bit conversion.
3. **DC offset removal:** estimate the microphone signal's slowly varying bias and subtract it.
4. **Full-wave rectification:** take the absolute value of the centered signal.
5. **Moving average:** smooth the rectified signal with a 16-sample window.
6. **Adaptive thresholding:** compare the smoothed envelope against a threshold that follows background level.
7. **Peak detection:** identify local envelope peaks that rise above the active threshold.
8. **Refractory interval:** suppress subsequent peak events for 220 ms after a confirmed event.

## Reconstructed implementation notes

- `src/main.cpp` implements these stages with a simple loop-driven sampling schedule.
- The DC estimate, noise-floor tracker, minimum trigger level and release fraction are implementation tuning values. They are not recovered original constants and must be adjusted against recorded microphone data.
- The sketch emits peak events for observation. It does not compare a detected sequence with an enrolled rhythm.

## Authentication details still required

Before adding an access-granted / access-denied decision, document:

- The rhythm enrollment procedure.
- The expected number and order of beats.
- The reference inter-beat intervals.
- The permitted timing tolerance.
- How retries and failed attempts are handled.
- How the physical lock / access actuator is controlled, if present.

Do not claim authentication accuracy, false-accept rate, false-reject rate or timing tolerance until a repeatable test protocol has been run and results recorded.
