#ifndef GAME_ADEATHZONE_H
#define GAME_ADEATHZONE_H

#include "game/ANTWorldEntity.h"
#include "toshi/TString8.h"
#include "toshi/T2DList.h"

class APlayerEntity;
class TPooledString8;
class TVector4;
class ANTCharEntity;
class AEntityParams;

// An entry in a death zone's list (0x18 bytes), as allocated by
// fn_7F15E834. Its first two words are a T2DList node.
class ADeathZoneEntry : public T2DList<ADeathZoneEntry>::Node {
public:
    ADeathZoneEntry *NextEntry() const { return static_cast<ADeathZoneEntry *>(m_pNext); }
    ANTCharEntity *m_pUnk08; // 0x8
    TFLOAT m_fUnk0C;         // 0xC: remaining time in the zone
    TFLOAT m_fUnk10;         // 0x10
    TINT m_iUnk14;           // 0x14: state
};

// The list is returned in a register pair: the original passes the result's
// address as the hidden first argument (r3) and the list as the second (r4).
struct TDeathZoneNodeRef {
    TDeathZoneNodeRef(ADeathZoneEntry *a_pNode) : m_pNode(a_pNode) {}
    ~TDeathZoneNodeRef() {}

    TBOOL operator!=(const TDeathZoneNodeRef &a_rOther) const { return m_pNode != a_rOther.m_pNode; }

    ADeathZoneEntry *m_pNode;
};

// The circular list at 0x1C0 and the global free list at lbl_80197404. The
// helpers are non-static members: the list itself is their `this`.
class TDeathZoneList : public T2DList<ADeathZoneEntry> {
public:
    TBOOL IsEmpty() const;
    ADeathZoneEntry *PopFront();
    void PushBack(ADeathZoneEntry *a_pNode);
    ADeathZoneEntry *Unk7F15F974();
    void Unk7F15F9A8();
    TDeathZoneNodeRef Begin() const;
    TDeathZoneNodeRef End() const;
    ADeathZoneEntry *Unk7F15FA10();
    TUINT Unk7F15FA18();
};

extern TDeathZoneList s_aADeathZoneFreeList80197404;

// ADeathZone (0x1D0 bytes), as far as the death-zone code shows. Its unit is
// game/ADeathZone.cpp; the overridden slots are the ones in its vtable
// (lbl_80087060) that AHardDeathZone changes.
class ADeathZone : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADeathZone();
    virtual ~ADeathZone(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35

    static void Unk7F15E834();
    static void Unk7F15E88C();

    // r3 is the hidden return slot and r4 this zone.
    TVector4 Unk7F15EED4() const;
    void Unk7F15EFE4();
    void Unk7F15F1B4();
    void Unk7F15F584(ADeathZoneEntry *a_pEntry, TFLOAT a_fDeltaTime);
    void Unk7F15F814();

    TString8 m_astrUnkD0[15];         // 0xD0..0x183: respawn point names
    ANTWorldEntity *m_apUnk184[15];   // 0x184..0x1BF: entities found by name
    TDeathZoneList m_oList;           // 0x1C0
    TINT m_iState1C8;                 // 0x1C8
    TFLOAT m_fUnk1CC;                 // 0x1CC
};

#endif
