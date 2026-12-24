#ifndef GAME_ADEBUGDISPLAY_H
#define GAME_ADEBUGDISPLAY_H

#include "game/T2GUIElement.h"

class T2GUITextBox;

// The debug display of the frame rate and the free memory (0x460 bytes,
// AApplication+0xD0): two text elements, one under the other, updated
// every second (frames counted) and every half second (memory). Code in
// game/ADebugDisplay.cpp.
class ADebugDisplay : public T2GUIElement {
public:
    ADebugDisplay();
    virtual ~ADebugDisplay();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // Counts a frame and once a second shows the frames counted.
    void UpdateFPS(TFLOAT a_fDeltaTime);
    // Twice a second shows the global memory block's statistics.
    void UpdateMemInfo(TFLOAT a_fDeltaTime);

    T2GUITextBox *m_pFPSText;     // 0x4C
    T2GUITextBox *m_pMemText;     // 0x50
    TINT m_iFrames;               // 0x54
    TFLOAT m_fFPSTime;            // 0x58: time to the next frame rate update
    TWCHAR m_wszFPS[256];         // 0x5C
    TFLOAT m_fMemTime;            // 0x25C: time to the next memory update
    TWCHAR m_wszMem[256];         // 0x260
};

#endif
