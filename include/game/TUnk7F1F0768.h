#ifndef GAME_TUNK7F1F0768_H
#define GAME_TUNK7F1F0768_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// The small "fx_dpshieldghost" effect (8 bytes) the Danny shield keeps three
// of at 0x180. Its functions are in the AShieldBob unit; the names are the
// addresses because no Toshi decomp has them. The model is counted.
class TUnk7F1F0768 {
public:
    TUnk7F1F0768();
    ~TUnk7F1F0768();

    void Unk7F1F0978(const TString8 &a_rName);
    void Unk7F1F0AB0(const TMatrix44 &a_rcMatrix, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void Unk7F1F0B4C(const TVector4 &a_rcVec);
    void Unk7F1F0B9C();
    void Unk7F1F0BC4(TFLOAT a_fDeltaTime);
    TFLOAT Unk7F1F0C58();
    void Unk7F1F0C98(const TVector4 &a_rcVec);

    TRef<AModelInstance> m_pModel0; // 0x0
    TFLOAT m_fUnk4;           // 0x4
};

#endif
