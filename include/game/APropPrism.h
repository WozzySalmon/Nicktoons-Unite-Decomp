#ifndef GAME_APROPRISM_H
#define GAME_APROPRISM_H

#include "game/AWorldPropStatic.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"

class AEntityParams;

// A static prism prop (0x180 bytes). The "PrismType" property names the
// eleven prism models and the beam model, built from "<type>prism",
// "tt_<type>beam" and "tt_<type>on". The prisms turn on when the player is
// close and off again when it moves away. Its code is in
// src/game/APropPrism.cpp.
class APropPrism : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropPrism();
    virtual ~APropPrism();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);     // slot 11
    virtual TINT Unk7F084614();                        // slot 17
    virtual void Unk7F083C50();                        // slot 22
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F084654();                        // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void Unk7F1347CC(TINT a_iUnk);
    void Unk7F134740();

    TRef<AModelInstance> m_arefUnk110[11]; // 0x110
    TRef<AModelInstance> m_refUnk13C;      // 0x13C
    TFLOAT m_fUnk140;                      // 0x140
    TFLOAT m_fUnk144;                      // 0x144
    TUnk7F1F6E64 m_oUnk148;                // 0x148
    TUnk7F1F6E64 m_oUnk15C;                // 0x15C
    TINT m_iUnk170;                        // 0x170
    TINT m_iUnk174;                        // 0x174: sound
    TUINT8 m_aUnk178[8];                   // 0x178..0x17F
};

#endif
