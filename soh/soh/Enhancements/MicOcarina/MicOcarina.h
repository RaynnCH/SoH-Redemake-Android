#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Chame todo frame enquanto o ocarina (ou o painel de config) estiver ativo.
// Opens the microphone on demand and closes it by itself after ~3 s without being called.
//   octaveShift: -3..3  (shifts the register; fixes "my D came out as high D")
//   sensitivity: 0..100 (maior = capta sons mais fracos)
//   tuningCents: -50..50 (instrument tuning in hundredths of a semitone)
void MicOcarina_Poll(int octaveShift, int sensitivity, int tuningCents);

// Nota detectada agora: 0=D4(A) 1=F4(C-baixo) 2=A4(C-direita) 3=B4(C-esquerda) 4=D5(C-cima), -1=nenhuma
int MicOcarina_GetNote(void);

// Last detected frequency in Hz (0 if none). Useful for calibration.
float MicOcarina_GetDebugHz(void);

// MIDI note (fractional, tuning and octave already applied) of the last detected frequency; 0 if none.
float MicOcarina_GetDebugMidi(void);

// Captured sound level: 0 = silence (below the sensitivity threshold), 0.25..1 = sound present.
// Used by the visual indicator; always 0 while the microphone is closed.
float MicOcarina_GetLevel(void);

// Tolerant mode: instead of ignoring sounds outside D/F/A/B (C, E, G and sharps/flats), map each one
// to the nearest valid note. Helps with voice and guitar. Can be called at any time.
void MicOcarina_SetTolerant(int enabled);

// Shuts everything down (also registered via atexit).
void MicOcarina_Stop(void);

// Explicit product state for the pill/settings calibration:
// 0 off, 1 waiting for permission, 2 permission denied, 3 device failed to
// open, 4 listening (quiet), 5 hearing sound.
int MicOcarina_GetState(void);

#ifdef __cplusplus
}
#endif
