#ifndef GAME_AACTORFLYINGDUTCHMANSHIP_H
#define GAME_AACTORFLYINGDUTCHMANSHIP_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimatableObject.h"
#include "game/ATimmyWeapon.h"

// The Flying Dutchman's ship (0x180 bytes, align 16). Its unit also holds the
// six pooled strings below and two named animations made from the game's
// "PowerupData" animatable objects.
class AActorFlyingDutchmanShip : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActorFlyingDutchmanShip();
    virtual ~AActorFlyingDutchmanShip();

    virtual TBOOL StartSeqCommand(TINT a_iType, void *a_pCommand);
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor);
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PostCreate();                    // slot 35
    virtual void UpdateAttachments();                    // slot 55

    TINT m_iShipBone;        // 0x150: bone "ch_ship"
    TINT m_iAnchorBone;        // 0x154: bone "locator_anchor"
    TINT m_iLocator1;        // 0x158: bone "locator01"
    TINT m_iLocator2;        // 0x15C: bone "locator02"
    TINT m_iLocator3;        // 0x160: bone "locator03"
    TINT m_iLocator4;        // 0x164: bone "locator04"
    ANTWorldEntity *m_pDutchman; // 0x168: "FDutchman"
    AAnimatableObject *m_pAnchor; // 0x16C: "DM_anchor"
    AAnimatableObject *m_pSails; // 0x170: "SB_FDM_Sails"
    ANTWorldEntity *m_pShip;    // 0x174: "Dutchmans_ship"
    ANamedAnimation *m_pAnimation;      // 0x178: the named animation
    TUINT8 m_aUnk17C[0x4];        // 0x17C..0x17F
};

#endif
