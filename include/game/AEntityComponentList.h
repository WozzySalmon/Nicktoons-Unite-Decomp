#ifndef GAME_AENTITYCOMPONENTLIST_H
#define GAME_AENTITYCOMPONENTLIST_H

#include "game/AMotorComponent.h"
#include "toshi/TClass.h"

class TObject;
class ANTWorldEntity;

class APlayerBehaviour;
class AAIMoveProbe;
class AAINavigator;
class AAISteer;
class AActorComponent;
class AAIBehaviour;

// The entity's component block (0x18 bytes), embedded in ANTWorldEntity at
// 0x9C: ANTWorldEntity's constructor (ANTWorldEntity::GetClass) constructs it in place
// with AEntityComponentList::AEntityComponentList. AddComponent stores a new component in the slot
// of the first of six classes it belongs to, asking SetIfClass for each in turn
// (AMotorComponent, AAIBehaviour, AAIMoveProbe, AAINavigator, AAISteer,
// AActorComponent).
class AEntityComponentList {
public:
    AEntityComponentList();

    void AddComponent(TObject *a_pOwner);
    TBOOL SetIfClass(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut);

    AMotorComponent *GetMotor() const { return m_pMotor; }
    AAIMoveProbe *GetMoveProbe() const { return m_pMoveProbe; }
    AAINavigator *GetNavigator() const { return m_pNavigator; }
    APlayerBehaviour *GetBehaviour() const { return m_pBehaviour; }
    AActorComponent *GetActorComponent() const { return m_pActorComponent; }

    AMotorComponent *m_pMotor;       // 0x0 (entity 0x9C)
    APlayerBehaviour *m_pBehaviour;   // 0x4 (entity 0xA0): the AAIBehaviour
    AAIMoveProbe *m_pMoveProbe;   // 0x8 (entity 0xA4)
    AAINavigator *m_pNavigator;   // 0xC (entity 0xA8)
    AAISteer *m_pSteer;           // 0x10 (entity 0xAC)
    AActorComponent *m_pActorComponent; // 0x14 (entity 0xB0)
};

#endif
