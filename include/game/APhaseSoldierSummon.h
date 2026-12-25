#ifndef GAME_APHASESOLDIERSUMMON_H
#define GAME_APHASESOLDIERSUMMON_H

#include "game/AModelInstance.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AGroundParticle.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class AParticleSystemGeneric;
// The summon helper owned by APhaseSoldier at +0x410. Its unit
// is game/APhaseSoldierSummon.cpp; its constructor is APhaseSoldierSummon::APhaseSoldierSummon and
// its destructor APhaseSoldierSummon::~APhaseSoldierSummon. The state word at 0x150 drives the
// summon phases; 0x158 is its owner. Only the fields and calls APhaseSoldier needs are declared
// here.
class ANTWorldEntity;
class ANamedAnimation;

// The world entity that summons the phase soldiers (0x1F0 bytes), built at
// APhaseSoldier+0x410. The vtable at 0x8009C170 overrides parent slots
// 1/11/14/18/22 and adds four slots; the asm of 7F1E7180 shows the parent is
// ANTWorldEntityAnimated, so main's placeholder base/declarations are wrong.
class APhaseSoldierSummon : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    APhaseSoldierSummon(ANTWorldEntity *a_pOwner);
    virtual ~APhaseSoldierSummon();

    virtual void Tick(TFLOAT a_fDeltaTime);              // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition);     // slot 14
    virtual void SetVisible(TINT a_iVisible);                      // slot 18
    virtual void PreRenderUpdate();                                 // slot 22
    virtual void StartSummon();                                       // slot 81
    virtual void StopSummon();                                       // slot 82
    virtual TINT IsSummoning();                                       // slot 83
    virtual TBOOL IsActive();                                      // slot 84

    void CreateAnimations();
    void Stop();
    void SetEffectOpacity(TFLOAT a_fOpacity);

    TINT m_iPhase;                   // 0x150: summon phase
    TFLOAT m_fTime;                 // 0x154
    ANTWorldEntity *m_pSoldier;        // 0x158: the summoning soldier
    TRef<AModelInstance> m_pModel; // 0x15C
    ANamedAnimation *m_pSummonAnimation;          // 0x160
    TUINT8 m_aUnk164[0xC];            // 0x164..0x16F
    AGroundParticle m_oGroundParticle;           // 0x170
    AParticleSystemGeneric *m_pEffect1;                  // 0x1E0
    AParticleSystemGeneric *m_pEffect2;                  // 0x1E4
    AParticleSystemGeneric *m_pEffect3;                  // 0x1E8
    TUINT8 m_aUnk1EC[4];              // 0x1EC..0x1EF
};

inline TINT APhaseSoldierSummon::IsSummoning() { return (TUINT)(m_iPhase - 1) < 2; }
inline TBOOL APhaseSoldierSummon::IsActive() { return m_iPhase != 0; }

#endif
