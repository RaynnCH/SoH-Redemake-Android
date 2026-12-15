#pragma once

// Indicadores visuais do ocarina por microfone. Chame uma vez por frame, DENTRO de um frame do ImGui
// (e.g. in a window's DrawElement). Only draws while the ocarina is in use in game.
//   micEnabled:  "Microphone Ocarina Playback" is on
//   showStreaks: light streaks crossing the screen (only shown if micEnabled)
//   showStatus:  microphone icon at the top of the screen (on/off)
void MicOcarinaOverlay_Draw(bool micEnabled, bool showStreaks, bool showStatus);
