#ifndef GAME_ADRIPEMITTER_H
#define GAME_ADRIPEMITTER_H

#include "game/ANTWorldEntity.h"
#include "toshi/TPString8.h"

// A world entity (0x100 bytes, alignment 16) that drops a particle system at
// its position from time to time. It reads "InitSpeed", "Gravity",
// "Friction", "MinDripTime", "MaxDripTime", "MinSize", "MaxSize", "StartOn"
// and "Type" in slot 34. The class's main vtable (lbl_80073858, 73 slots)
// differs from ANTWorldEntity's in slots 1, 11, 12, 14, 34 and 43; the
// TObject-side vtable (lbl_80073AA0) has GetClass, Delete and the destructor.
class ADripEmitter : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADripEmitter();
    virtual ~ADripEmitter();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void Unk7F1229B4();

    void *m_pEffect;          // 0xD0
    TFLOAT m_fUnkD4;          // 0xD4
    TFLOAT m_fInitSpeed;      // 0xD8, "InitSpeed"
    TFLOAT m_fGravity;        // 0xDC, "Gravity"
    TFLOAT m_fFriction;       // 0xE0, "Friction"
    TFLOAT m_fMinDripTime;    // 0xE4, "MinDripTime"
    TFLOAT m_fMaxDripTime;    // 0xE8, "MaxDripTime"
    TFLOAT m_fMinSize;        // 0xEC, "MinSize"
    TFLOAT m_fMaxSize;        // 0xF0, "MaxSize"
    TPString8 m_strType;      // 0xF4, "Type"
    TINT m_iType;             // 0xF8
    TBOOL m_bStartOn;         // 0xFC, "StartOn"
};

#endif
