#ifndef GAME_ABARRIER_H
#define GAME_ABARRIER_H

#include "game/ANTWorldEntity.h"

// A world entity that reads its collision box from "AABBDimensions" and its
// collision mask from "CollisionMask", then copies them into the collision
// filter at ANTWorldEntity+0x20. vtdiff.py _vt.8ABarrier _vt.14ANTWorldEntity shows
// four overrides: slots 1 (destructor), 12, 14 and 34, all with the names of
// ANTWorldEntity's slots. The class adds no data of its own (size 0xD0).
class ABarrier : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ABarrier();
    virtual ~ABarrier();

    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34

    // Stand-ins for members whose code the original linker removed: their
    // empty string and -1.0f are the leftovers in this unit's .rodata.
    const TCHAR *UnkStripped1() TSTRIPPED;
    static TFLOAT UnkStripped2() TSTRIPPED;
};

inline const TCHAR *ABarrier::UnkStripped1()
{
    return "";
}

#endif
