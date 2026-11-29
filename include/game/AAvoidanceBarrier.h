#ifndef GAME_AAVOIDANCEBARRIER_H
#define GAME_AAVOIDANCEBARRIER_H

#include "game/ANTWorldEntity.h"
#include "game/ACameraCollisionEdge.h"

// A world entity that keeps a collision filter at 0x20. It overrides the
// transform slots 12/14 to copy the entity's slot-29 vector into the filter,
// slot 66 to set its second vector and store a magnitude at 0x80, and slot 30
// to return 0. The code is in src/game/AAvoidanceBarrier.cpp.
class AAvoidanceBarrier : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AAvoidanceBarrier();
    virtual ~AAvoidanceBarrier();

    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition);                               // slot 14
    virtual void Unk7F082B04(const TVector4 &a_rcColour);     // slot 66
    virtual TINT Unk7F084648() { return 0; }                  // slot 30

    // Stand-in for a removed inline member: its constants are in this unit's
    // .rodata but no remaining function uses them.
    TFLOAT UnkStripped1(TFLOAT a_fValue) TSTRIPPED;
};



#endif
