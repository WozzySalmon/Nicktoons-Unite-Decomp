#ifndef GAME_APROPSEESAW_H
#define GAME_APROPSEESAW_H

#include "game/AWorldPropAnimated.h"
#include "game/AMotorComponent.h"
#include "game/AAvoidanceBarrier.h"
#include "game/TUnk7F1B4744.h"
#include "toshi/T2SList.h"
#include "toshi/TVector4.h"

class TUnk7F022F6C;

// A seesaw (0x1B0 bytes). The two steering nodes at 0x18C/0x190 are joined
// to the manager at lbl_80195C58; the list at 0x1A0 holds the entities
// standing on the seesaw, and the one at 0x19C holds them again after the
// physics step. m_fUnk170/m_fUnk174 are the tilt angle and its speed.
// Its unit is game/APropSeesaw.cpp.
class APropSeesaw : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropSeesaw();
    virtual ~APropSeesaw(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor);
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3);
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F084658(); // slot 37
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66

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
        TFLOAT m_fUnk8;            // 0x8
        TFLOAT m_fUnkC;            // 0xC
    };

    void Unk7F15BD04();
    void Unk7F15BEA0(TUnk7F1B4744 **a_ppA, TUnk7F1B4744 **a_ppB);

    TFLOAT m_fUnk170;             // 0x170
    TFLOAT m_fUnk174;             // 0x174
    TFLOAT m_fUnk178;             // 0x178
    TFLOAT m_fUnk17C;             // 0x17C
    TFLOAT m_fUnk180;             // 0x180
    TUnk7F022F6C *m_pUnk184;      // 0x184
    AAvoidanceBarrier *m_pUnk188; // 0x188
    TUnk7F1B4744 *m_pUnk18C;      // 0x18C
    TUnk7F1B4744 *m_pUnk190;      // 0x190
    TINT m_iUnk194;               // 0x194
    TINT m_iUnk198;               // 0x198
    SListStorage m_oList19C;      // 0x19C
    SListStorage m_oList1A0;      // 0x1A0
    TUINT8 m_aUnk1A4[0xC];        // 0x1A4..0x1AF
};

#endif
