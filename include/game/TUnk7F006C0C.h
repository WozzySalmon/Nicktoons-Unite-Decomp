#ifndef GAME_TUNK7F006C0C_H
#define GAME_TUNK7F006C0C_H

// A holder of two owned buffers and a string (0x24 bytes). Only the function
// its address names is used here; no code in this unit stores a vtable of it.
class TUnk7F006C0C {
public:
    void Unk00(TINT a_iFlag) __asm__("fn_7F006C0C");

    TUINT8 m_aUnk00[0x18];
    void *m_pUnk18;
    void *m_pUnk1C;
    const TCHAR *m_pUnk20;
};

#endif
