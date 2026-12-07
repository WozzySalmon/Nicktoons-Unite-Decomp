#ifndef GAME_TUNK7F053798_H
#define GAME_TUNK7F053798_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class TUnk7F054400;
class TUnk7F054460;

// The 0x20-byte camera description filled by fn_7F053E48.
class TUnk7F053E80 {
public:
    TUnk7F053E80() {}
    void Unk7F053E48(TINT a_iUnk18, TFLOAT a_fUnk10, const TVector4 &a_rVec,
                     TUINT8 a_ucUnk14, TUINT8 a_ucUnk15, TUINT8 a_ucUnk16);
    // Blends the record's colour (0x14) with the global colour at
    // lbl_80195864 + 0x1C by the distance a_fDistance: all the record's
    // colour up to half its range (0x10), fading to the global colour at
    // the full range. a_rPos isn't used.
    void Unk7F053E80(const TVector4 &a_rPos, TFLOAT a_fDistance, TUINT8 &a_ruRed, TUINT8 &a_ruGreen,
                     TUINT8 &a_ruBlue);
    void Unk7F054054(const TVector4 &a_rVec, TFLOAT a_fUnk, TUINT8 &a_ruc0, TUINT8 &a_ruc1,
                     TUINT8 &a_ruc2, TVector4 &a_rOut);

    TVector4 m_vec00;   // 0x0
    TFLOAT m_fUnk10;    // 0x10
    TUINT8 m_aUnk14[4]; // 0x14
    TINT m_iUnk18;      // 0x18
    TUINT8 m_aUnk1C[4]; // 0x1C
};

// The split-screen viewfinder (0x24 bytes), whose one instance is in
// lbl_80195844. It is made by the model manager (fn_7F05EF50) and deleted
// through fn_7F053870.
class TUnk7F05ABDC;
class TUnk7F053798 : public TSingleton<TUnk7F053798> {
public:
    TUnk7F053798(TINT a_iUnk04, TINT a_iUnk08);
    void Unk7F053870(TINT a_iUnk);
    void Unk7F0538E4(TINT a_iUnk, TFLOAT a_fUnk, const TVector4 &a_rVec,
                     TUINT8 a_ucUnk1, TUINT8 a_ucUnk2, TUINT8 a_ucUnk3);
    void Unk7F05392C();
    void Unk7F05393C();
    void Unk7F053968(class AModelInstance *a_pObject);
    static void Unk7F053CF8(TUnk7F05ABDC *a_pModel);
    void Unk7F054400(TUnk7F054400 *a_pObject);
    void Unk7F054764(TUnk7F054400 *a_pObject);

    TINT m_iUnk04;      // 0x4
    TINT m_iUnk08;      // 0x8
    TINT m_iUnk0C;      // 0xC
    TVector4 *m_pUnk10; // 0x10
    TUnk7F054460 *m_pUnk14; // 0x14
    TFLOAT m_fUnk18;    // 0x18
    TUnk7F053E80 *m_pUnk1C; // 0x1C
    TINT m_iUnk20;      // 0x20
};

#endif
