#ifndef GAME_ANTWORLDENTITYSTATICMESH_H
#define GAME_ANTWORLDENTITYSTATICMESH_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk7F059C10.h"

// A world entity with a static mesh (0x100 bytes). Its unit,
// game/Unk7F086C64.cpp, is not decompiled yet; its constructor is
// fn_7F086CFC. Its main vtable is lbl_80055498: the slots below are the ones
// whose function differs from ANTWorldEntity's (tools/vtdecl.py wrote them);
// it adds none.
class ANTWorldEntityStaticMesh : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ANTWorldEntityStaticMesh() __asm__("fn_7F086CFC");
    virtual ~ANTWorldEntityStaticMesh(); // slot 1

    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F086F5C"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F086F7C"); // slot 14
    virtual TINT Unk7F084614() __asm__("fn_7F086F4C"); // slot 17
    virtual void Unk7F08461C(TINT a_iUnk) __asm__("fn_7F086F54"); // slot 18
    virtual void Unk7F083414(void *a_pUnk, TINT a_iCount) __asm__("fn_7F086F9C"); // slot 20
    virtual void Unk7F083C50() __asm__("fn_7F0872A4"); // slot 22
    virtual void Unk7F084620(TFLOAT a_fUnk) __asm__("fn_7F087280"); // slot 23
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F086E60"); // slot 34

    TUnk7F059C10 m_oUnkD0; // 0xD0..0xFF: the member this unit reads
};

#endif
