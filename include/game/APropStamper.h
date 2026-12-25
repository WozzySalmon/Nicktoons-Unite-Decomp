#ifndef GAME_APROPSTAMPER_H
#define GAME_APROPSTAMPER_H

#include "game/AWorldPropAnimated.h"
#include "game/ACollisionHitPool.h"
#include "toshi/T2DynamicVector.h"

class ANamedAnimation;

class APropStamper : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    struct AStamperTarget {
        TBOOL operator==(const AStamperTarget &a_rOther) const { return m_pEntity == a_rOther.m_pEntity; }

        ANTWorldEntity *m_pEntity; // 0x0
        TUINT8 m_aUnk4[0xC];     // 0x4
        TVector4 m_vTargetPosition;       // 0x10
        TFLOAT m_fDelay;         // 0x20
        TUINT8 m_aUnk24[0xC];    // 0x24
    };

    APropStamper();
    virtual ~APropStamper();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    void CreateAnimations();
    TINT GetStamperType(const char *a_pName);
    void UpdateCycle(TFLOAT a_fDeltaTime);
    void ToggleState();
    void UpdateStampBox();

    TINT m_iStamperState;                                        // 0x170
    TINT m_iStamperType;                                        // 0x174
    TFLOAT m_fStampDelay;                                      // 0x178
    TFLOAT m_fStampTime;                                      // 0x17C
    ANamedAnimation *m_pStampAnimation1;                               // 0x180
    ANamedAnimation *m_pStampAnimation2;                               // 0x184
    TUINT8 m_aUnk188[0x8];                                 // 0x188
    TVector4 m_vUnk190;                                    // 0x190
    T2DynamicVector<ANTWorldEntity *> m_oHitEntities;            // 0x1A0
    T2DynamicVector<AStamperTarget> m_oRespawning;                     // 0x1B8
    ACollisionHitPool m_oHitPool;                                 // 0x1D0
    TINT m_iStamperBone;                                         // 0x200
    TUINT8 m_aUnk204[0xC];                                  // 0x204
    TVector4 m_vRespawnPoint;                                     // 0x210
    TFLOAT m_fRespawnDelay;                                       // 0x220
    TFLOAT m_fStampAnimSpeed;                                       // 0x224
    TINT m_iSound;                                         // 0x228
    TFLOAT m_fStampSoundDelay;                                       // 0x22C
    TFLOAT m_fSkippedTime;                                       // 0x230
    TUINT8 m_aUnk234[0xC];                                  // 0x234
};


#endif
