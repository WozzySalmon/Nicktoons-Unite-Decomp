#ifndef GAME_ASTICKEVENTVIEW_H
#define GAME_ASTICKEVENTVIEW_H

class TInputDevice;

// The second argument of AFreeCamera::HandleSticks keeps the input device at 0x10. No Toshi
// decomp names this object.
class AStickEventView {
public:
    TUINT8 m_aUnk0[0x10];   // 0x0
    TInputDevice *m_pDevice; // 0x10
};

#endif
