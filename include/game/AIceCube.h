#ifndef GAME_AICECUBE_H
#define GAME_AICECUBE_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/AKeyframedValue.h"
#include "toshi/TRef.h"

class TPString8;
class AModelInstance;

// A temporary ice cube (0x250 bytes). It attaches to a world entity, grows
// a water-pool model, then fades and shatters into ice-shred projectiles.
// Its primary vtable is _vt.8AIceCube; the TObject table is _vt.8AIceCube.7TObject.
class AIceCube : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    AIceCube();
    virtual ~AIceCube();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual TBOOL IsAttackableProp(); // slot 47
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    void Freeze(ANTWorldEntity *a_pEntity);
    void Shatter();
    void HitNearbyEntities();
    void ReleaseEntity();
    void Reset();
    void Explode();
    void SpawnShards();
    TBOOL IsInUse() TSTRIPPED;

    AKeyframedValue m_oCubeGrow; // 0x100
    AKeyframedValue m_oCubeFade; // 0x144
    AKeyframedValue m_oPoolGrow; // 0x188
    AKeyframedValue m_oPoolFade; // 0x1CC
    ANTWorldEntity *m_pFrozen; // 0x210
    TUINT8 m_aUnk214[0xC];    // 0x214..0x21F
    TVector4 m_vCubeSize;       // 0x220
    TINT m_iPhase;           // 0x230: -1 idle, 0 growing, 1 waiting, 2 fading
    TFLOAT m_fFrozenTime;         // 0x234
    TRef<AModelInstance> m_pWaterPool; // 0x238
    TUINT8 m_aUnk23C[0x4];    // 0x23C
    TVector4 m_vFullScale;       // 0x240
};

inline TBOOL AIceCube::IsInUse()
{
    return m_iPhase != -1;
}

#endif
