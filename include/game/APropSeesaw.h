#ifndef GAME_APROPSEESAW_H
#define GAME_APROPSEESAW_H

#include "game/AWorldPropAnimated.h"
#include "game/AMotorComponent.h"
#include "game/AAvoidanceBarrier.h"
#include "game/AAINode.h"
#include "toshi/T2SList.h"
#include "toshi/TVector4.h"

class TPString8;
class ANamedAnimation;

// A seesaw (0x1B0 bytes). The two steering nodes at 0x18C/0x190 are joined
// to the manager at AAINetwork::ms_pSingleton; the list at 0x1A0 holds the entities
// standing on the seesaw, and the one at 0x19C holds them again after the
// physics step. m_fTurnSpeed/m_fSeesawPosition are the tilt angle and its speed.
// Its unit is game/APropSeesaw.cpp.
class APropSeesaw : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropSeesaw();
    virtual ~APropSeesaw(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor);
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup);
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void RemoveNetworkNodes(); // slot 37
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    // The lists are placed in raw storage so that their roots are set by
    // APropSeesaw's constructor, in the original's order, rather than by
    // an implicit constructor call before the other members.
    struct SListStorage {
        // Same layout as T2GenericSList's root node, but no constructor:
        // the root is set in APropSeesaw's constructor.
        T2GenericSList::Node *m_pNext;
        T2GenericSList *List() { return (T2GenericSList *)this; }
        const T2GenericSList *List() const { return (const T2GenericSList *)this; }
    };

    // The 0x10-byte entries of the lists at 0x19C and 0x1A0.
    struct SNode : T2GenericSList::Node {
        ANTWorldEntity *m_pEntity; // 0x4
        TFLOAT m_fPosition;            // 0x8
        TFLOAT m_fImpactSpeed;            // 0xC
    };

    void CreateAnimations();
    void GetEndNodes(AAINode **a_ppA, AAINode **a_ppB);

    TFLOAT m_fTurnSpeed;             // 0x170
    TFLOAT m_fSeesawPosition;             // 0x174
    TFLOAT m_fAnimationDuration;             // 0x178
    TFLOAT m_fUnk17C;             // 0x17C
    TFLOAT m_fUnk180;             // 0x180
    ANamedAnimation *m_pSeesawAnimation;      // 0x184
    AAvoidanceBarrier *m_pBarrier; // 0x188
    AAINode *m_pNodeA;      // 0x18C
    AAINode *m_pNodeB;      // 0x190
    TINT m_iNodeABone;               // 0x194
    TINT m_iNodeBBone;               // 0x198
    SListStorage m_oList19C;      // 0x19C
    SListStorage m_oList1A0;      // 0x1A0
    TUINT8 m_aUnk1A4[0xC];        // 0x1A4..0x1AF
};

#endif
