#ifndef GAME_AMOTORCOMPONENTVIEW_H
#define GAME_AMOTORCOMPONENTVIEW_H

#include "game/AMotorComponent.h"
#include "toshi/TClass.h"

class TObject;
class ANTWorldEntity;

// The motor component a world entity keeps at 0x9C, with the data of the
// ground motor (AGndMotorComponent) other units read directly.
class AMotorComponentView : public AMotorComponent {
public:
    // The ground motor's first two own functions (slots 47 and 48).
    virtual void ClearPush() __asm__("ClearPush__18AGndMotorComponent");
    virtual void SetSkiddingDisabled(TINT a_iDisabled) __asm__("SetSkiddingDisabled__18AGndMotorComponentb");

    TUINT8 m_aUnk18[0xC]; // 0x18..0x23
    TINT m_iUnk24;        // 0x24
    TUINT8 m_aUnk28[0x10]; // 0x28..0x37
    TINT m_iUnk38;        // 0x38: animation mask
    TUINT8 m_aUnk3C[0x44]; // 0x3C..0x7F
    TINT m_iMoveMode;        // 0x80: 2 for an enemy that walks on the wall (AEnemy)
};


class APlayerBehaviour;
class AAIMoveProbe;
class AAINavigator;
class AAISteer;
class AAIBehaviour;

// The entity's component block (0x18 bytes), embedded in ANTWorldEntity at
// 0x9C: ANTWorldEntity's constructor (fn_7F081F8C) constructs it in place
// with fn_7F074A90. AddComponent stores a new component in the slot of the
// first of six classes it belongs to, asking SetIfClass for each in turn
// (AMotorComponent, AAIBehaviour, AAIMoveProbe, AAINavigator, AAISteer,
// AActorComponent). The functions keep the names of their addresses: no
// Toshi decomp has them.
class AEntityComponentList {
public:
    AEntityComponentList();

    void AddComponent(TObject *a_pOwner);
    TBOOL SetIfClass(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut);

    AMotorComponentView *GetMotor() const { return m_pMotor; }
    AAIMoveProbe *GetMoveProbe() const { return m_pMoveProbe; }
    AAINavigator *GetNavigator() const { return m_pNavigator; }
    APlayerBehaviour *GetBehaviour() const { return m_pBehaviour; }
    AAIBehaviour *GetUnk14() const { return m_pActorComponent; }

    AMotorComponentView *m_pMotor;       // 0x0 (entity 0x9C)
    APlayerBehaviour *m_pBehaviour;   // 0x4 (entity 0xA0): the AAIBehaviour
    AAIMoveProbe *m_pMoveProbe;   // 0x8 (entity 0xA4)
    AAINavigator *m_pNavigator;   // 0xC (entity 0xA8)
    AAISteer *m_pSteer;           // 0x10 (entity 0xAC)
    // 0x14 (entity 0xB0): AddComponent stores an AActorComponent here, but the
    // AI code reads it as an AAIBehaviour (m_iUnk10, AAIBehaviour::StartAlert).
    AAIBehaviour *m_pActorComponent;
};

#endif
