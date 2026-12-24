#ifndef GAME_APROPDOORELECTRIC_H
#define GAME_APROPDOORELECTRIC_H

#include "game/AWorldPropStatic.h"
#include "game/TUnk7F14152C.h"

// A static prop with three electric beams (0x1B0 bytes). The beams are at
// +0x110, 0x34 bytes apart; m_iUnk1AC says whether the beams have been
// switched on. The code is in src/game/APropDoorElectric.cpp.
class APropDoorElectric : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropDoorElectric();
    virtual ~APropDoorElectric();

    // The slots whose functions differ from AWorldPropStatic's
    // (tools/vtdiff.py lbl_8007BDF8 lbl_8007A528).
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);   // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition);   // slot 14
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void Unk7F141C54();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    static const TFLOAT ms_afBeamOffsets[3]; // the beams' heights
    static const TVector4 ms_vUnk;

    TUnk7F1415D0 m_aUnk110[3]; // 0x110
    TINT m_iUnk1AC;            // 0x1AC
};

#endif
