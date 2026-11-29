#ifndef GAME_TUNK7F01FFD8_H
#define GAME_TUNK7F01FFD8_H

class TInputDevice;

// The second argument of fn_7F01FFD8 keeps the input device at 0x10. No
// Toshi decomp names this object, so it keeps the address of the function
// that reads it.
class TUnk7F01FFD8 {
public:
    TUINT8 m_aUnk0[0x10];   // 0x0
    TInputDevice *m_pDevice; // 0x10
};

#endif
