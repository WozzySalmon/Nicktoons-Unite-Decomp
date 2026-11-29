#ifndef GAME_ADEATHZONE_H
#define GAME_ADEATHZONE_H

#include "game/ANTWorldEntity.h"
#include "toshi/TString8.h"

class APlayerEntity;
class TPooledString8;
class TVector4;

class TDeathZoneNode;

// The iterator is returned in a register pair: the original passes its address
// as the hidden first argument (r3) and the list as the second (r4).
struct TDeathZoneNodeRef {
    TDeathZoneNode *m_pNode;
};

// The circular list of entities in a death zone. Its node is the TObject
// subobject of an entity (at 0x18); the next link is at the node's 0x4. The
// functions are out of line in game/Unk7F15E5FC.cpp.
class TDeathZoneList {
public:
    static TBOOL IsEmpty(const TDeathZoneList *a_pList) __asm__("fn_7F15F900");
    static class TDeathZoneNode *PopFront(TDeathZoneList *a_pList) __asm__("fn_7F15F914");
    static void PushBack(TDeathZoneList *a_pList, class TDeathZoneNode *a_pNode) __asm__("fn_7F15F948");
    static TDeathZoneNodeRef Begin(const TDeathZoneList *a_pList) __asm__("fn_7F15F9F8");
    static TDeathZoneNodeRef End(const TDeathZoneList *a_pList) __asm__("fn_7F15FA08");

    void *m_pUnk00; // 0x0: the head
    void *m_pUnk04; // 0x4: the tail
};

// A node is the TObject subobject of an entity in the zone, followed by the
// list link and the entry's own data.
class TDeathZoneNode : public TObject {
public:
    TDeathZoneNode *m_pNext; // 0x4
    class ANTWorldEntity *m_pUnk08; // 0x8: the entity
    TFLOAT m_fUnk0C;                 // 0xC: remaining time
    TFLOAT m_fUnk10;                 // 0x10
    TINT m_iUnk14;                   // 0x14: state
    TUINT8 m_aUnk18[0x84];           // 0x18..0x9B
    TPooledString8 *m_pName9C;       // 0x9C: the entity's pooled name
};

// ADeathZone (0x1D0 bytes), as far as the death-zone code shows. Its unit is
// game/Unk7F15E5FC.cpp; the slots overridden here are the ones in its
// vtable (lbl_80087060) that AHardDeathZone changes.
class ADeathZone : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADeathZone() __asm__("fn_7F15E694");
    virtual ~ADeathZone(); // slot 1: fn_7F15E760

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F15F224"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F15F818"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F15F88C"); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F15EA80"); // slot 32
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F15E8B0"); // slot 34
    virtual void Unk7F084654() __asm__("fn_7F15E9C0"); // slot 35

    static TBOOL IsEmpty(const TDeathZoneList *a_pList) { return TDeathZoneList::IsEmpty(a_pList); }
    static TDeathZoneNode *PopFront(TDeathZoneList *a_pList) { return TDeathZoneList::PopFront(a_pList); }
    static void PushBack(TDeathZoneList *a_pList, TDeathZoneNode *a_pNode) { TDeathZoneList::PushBack(a_pList, a_pNode); }
    static TDeathZoneNodeRef Begin(const TDeathZoneList *a_pList) { return TDeathZoneList::Begin(a_pList); }
    static TDeathZoneNodeRef End(const TDeathZoneList *a_pList) { return TDeathZoneList::End(a_pList); }
    static void Unk7F15EED4(TVector4 *a_pOut, const ADeathZone *a_pZone) __asm__("fn_7F15EED4");
    void Unk7F15EFE4() __asm__("fn_7F15EFE4");
    void Unk7F15F814() __asm__("fn_7F15F814");

    TUINT8 m_aUnkD0[0xD0];          // 0xD0..0x19F: 15 pooled strings
    TUINT8 m_aUnk1A0[0x20];         // 0x1A0..0x1BF: 15 results
    TDeathZoneList m_oList;        // 0x1C0
    TINT m_iState1C8;              // 0x1C8
    TFLOAT m_fUnk1CC;              // 0x1CC
};

#endif
