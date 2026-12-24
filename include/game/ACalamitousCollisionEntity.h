#ifndef GAME_ACALAMITOUSCOLLISIONENTITY_H
#define GAME_ACALAMITOUSCOLLISIONENTITY_H

#include "game/ACameraCollisionEdge.h"
#include "game/ANTWorldEntity.h"

// A world entity (0xd0 bytes, no data of its own). Its constructor builds a
// 0x50-byte ACollisionObject collision filter at 0x20 and passes it the TObject
// at 0x18; slot 14 copies the vector from slot 29 into the filter at 0x10,
// and slot 66 copies its argument into the filter at 0x20. The main vtable
// differs from ANTWorldEntity's in slots 1, 14 and 66.
class ACalamitousCollisionEntity : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ACalamitousCollisionEntity();
    virtual ~ACalamitousCollisionEntity();
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    // Stand-ins for removed inline functions: their empty string and -1.0f
    // stay in .rodata; the TSTRIPPED code is dropped by the build.
    const TCHAR *UnkStripped1() TSTRIPPED;
    static TFLOAT UnkStripped2() TSTRIPPED;
};

inline const TCHAR *ACalamitousCollisionEntity::UnkStripped1()
{
    return "";
}

#endif
