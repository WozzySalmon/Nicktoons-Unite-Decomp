#ifndef GAME_AFXTORCH_H
#define GAME_AFXTORCH_H

#include "game/AParticleManager.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

class AParticleSystemGeneric;
class AEntityParams;

// A world entity (0xF0 bytes, alignment 16) that makes a flame and a smoke
// particle effect at its position while it is switched on, and plays a
// positional fire sound. The property names below are the strings its slot 34
// reads; the members without a name are addressed by offset.
class AFxTorch : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AFxTorch();
    virtual ~AFxTorch();

    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void PreRenderUpdate(); // slot 22
    virtual TINT IsVisible(); // slot 17

    // Helpers in this unit.
    void StartEffects();
    void StopEffects();
    void SetFireSound(TINT a_iOn);

    TRef<AModelInstance> m_pModel;  // 0xD0, "GlowModel", counted pointer
    AParticleSystemGeneric *m_pFireEffect;            // 0xD4, "FireType"
    AParticleSystemGeneric *m_pSmokeEffect;           // 0xD8, "SmokeType"
    TPString8 m_strFireType;        // 0xDC, "FireType"
    TPString8 m_strSmokeType;       // 0xE0, "SmokeType"
    TINT m_iStartOn;                // 0xE4, "StartOn"
    TFLOAT m_fSmokeOffset;          // 0xE8, "SmokeOffset"
    TINT m_iSound;                  // 0xEC
};

#endif
