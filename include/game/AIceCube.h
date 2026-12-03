#ifndef GAME_AICECUBE_H
#define GAME_AICECUBE_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/TUnk7F1E4F50.h"
#include "toshi/TRef.h"

class AModelInstance;

// A temporary ice cube (0x250 bytes). It attaches to a world entity, grows
// a water-pool model, then fades and shatters into ice-shred projectiles.
// Its primary vtable is lbl_800A1FF8; the TObject table is lbl_800A2240.
class AIceCube : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    AIceCube();
    virtual ~AIceCube();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TFLOAT Unk7F082CE0(); // slot 36
    virtual TBOOL Unk7F084694(); // slot 47
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66

    void Unk7F1FC59C(ANTWorldEntity *a_pEntity);
    void Unk7F1FC89C();
    void Unk7F1FC928();
    void Unk7F1FCF00();
    void Unk7F1FCF6C();
    void Unk7F1FD024();
    void Unk7F1FD130();
    TBOOL IsInUse() TSTRIPPED;

    TUnk7F1E4F50 m_oUnk100; // 0x100
    TUnk7F1E4F50 m_oUnk144; // 0x144
    TUnk7F1E4F50 m_oUnk188; // 0x188
    TUnk7F1E4F50 m_oUnk1CC; // 0x1CC
    ANTWorldEntity *m_pUnk210; // 0x210
    TUINT8 m_aUnk214[0xC];    // 0x214..0x21F
    TVector4 m_vUnk220;       // 0x220
    TINT m_iUnk230;           // 0x230: -1 idle, 0 growing, 1 waiting, 2 fading
    TFLOAT m_fUnk234;         // 0x234
    TRef<AModelInstance> m_pUnk238; // 0x238
    TUINT8 m_aUnk23C[0x4];    // 0x23C
    TVector4 m_vUnk240;       // 0x240
};

inline TBOOL AIceCube::IsInUse()
{
    return m_iUnk230 != -1;
}

#endif
