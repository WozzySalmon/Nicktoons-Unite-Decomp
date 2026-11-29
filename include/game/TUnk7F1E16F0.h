#ifndef GAME_TUNK7F1E16F0_H
#define GAME_TUNK7F1E16F0_H

// Placeholder for the 0x10-byte object at AProjectileFlareFalling+0x5C. Its
// own unit is still the original's code, so its other functions keep their
// addresses' names. Its constructor stores an owner pointer, two flags and a
// float; fn_7F1E1740 updates a particle from the owner's vector and
// fn_7F1E18F0 releases it. Its destructor (the original fn_7F1E170C) clears
// the two globals at lbl_80195D68/lbl_80195D6C.
class TUnk7F1E16F0 {
public:
    TUnk7F1E16F0(void *a_pOwner, TUINT32 a_uiFlags, TFLOAT a_fUnk) __asm__("fn_7F1E16F0");
    ~TUnk7F1E16F0();

    void Unk7F1E1740() __asm__("fn_7F1E1740");
    void Unk7F1E18F0() __asm__("fn_7F1E18F0");
    void Unk7F1E187C() __asm__("fn_7F1E187C");
    void Unk7F1E194C(const TVector4 &a_rVec, TFLOAT a_fUnk) __asm__("fn_7F1E194C");

    void *m_pUnk0;
    TUINT32 m_uiUnk4;
    void *m_pUnk8;
    TFLOAT m_fUnkC;
};

#endif
