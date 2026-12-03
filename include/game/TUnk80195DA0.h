#ifndef GAME_TUNK80195DA0_H
#define GAME_TUNK80195DA0_H

#include "toshi/Defines.h"

class AIceCube;
class ANTWorldEntity;
class TUnk80195DA0;

// The empty first base that stores the object in lbl_80195DA0 before the
// vtable pointer is set.
class TUnk80195DA0Singleton {
public:
    TUnk80195DA0Singleton();
    ~TUnk80195DA0Singleton();
};

// The ice cubes of the freeze ray (0x18 bytes, code in
// game/Unk7F1FD52C.cpp): four AIceCube entities made up front and handed
// out to the entities the ray hits.
class TUnk80195DA0 : public TUnk80195DA0Singleton {
public:
    TUnk80195DA0() __asm__("fn_7F1FD52C");
    virtual ~TUnk80195DA0(); // fn_7F1FD6E4

    // Freezes a_pEntity: gives it a free cube, or grows the one it has.
    void Unk7F1FD598(ANTWorldEntity *a_pEntity) __asm__("fn_7F1FD598");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F1FD618");
    // The first cube not in use (TNULL if all four are).
    AIceCube *FindFreeCube() __asm__("fn_7F1FD67C");
    // The cube a_pEntity is frozen in (TNULL if none).
    AIceCube *FindCube(ANTWorldEntity *a_pEntity) __asm__("fn_7F1FD6B8");

    static TUnk80195DA0 *ms_pSingleton __asm__("lbl_80195DA0");

    AIceCube *m_apCubes[4]; // 0x4
};

inline TUnk80195DA0Singleton::TUnk80195DA0Singleton()
{
    TUnk80195DA0::ms_pSingleton = static_cast<TUnk80195DA0 *>(this);
}

inline TUnk80195DA0Singleton::~TUnk80195DA0Singleton()
{
    TUnk80195DA0::ms_pSingleton = TNULL;
}

#endif
