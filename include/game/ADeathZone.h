#ifndef GAME_ADEATHZONE_H
#define GAME_ADEATHZONE_H

#include "game/ANTWorldEntity.h"
#include "toshi/TString8.h"
#include "toshi/T2DList.h"

class TPString8;
class APlayerEntity;
class TPooledString8;
class TVector4;
class ANTCharEntity;
class AEntityParams;

// An entry in a death zone's list (0x18 bytes), as allocated by
// ADeathZone::CreateVictims. Its first two words are a T2DList node.
class ADeathZoneEntry : public T2DList<ADeathZoneEntry>::Node {
public:
    ADeathZoneEntry *NextEntry() const { return static_cast<ADeathZoneEntry *>(m_pNext); }
    ANTCharEntity *m_pVictim; // 0x8
    TFLOAT m_fTimeLeft;         // 0xC: remaining time in the zone
    TFLOAT m_fSinkTime;         // 0x10
    TINT m_iState;           // 0x14: state
};

// The list is returned in a register pair: the original passes the result's
// address as the hidden first argument (r3) and the list as the second (r4).
struct TDeathZoneNodeRef {
    TDeathZoneNodeRef(ADeathZoneEntry *a_pNode) : m_pNode(a_pNode) {}
    ~TDeathZoneNodeRef() {}

    TBOOL operator!=(const TDeathZoneNodeRef &a_rOther) const { return m_pNode != a_rOther.m_pNode; }

    ADeathZoneEntry *m_pNode;
};

// The circular list at 0x1C0 and the global free list at s_aADeathZoneFreeList80197404. The
// helpers are non-static members: the list itself is their `this`.
class TDeathZoneList : public T2DList<ADeathZoneEntry> {
public:
    TBOOL IsEmpty() const;
    ADeathZoneEntry *PopFront();
    void PushBack(ADeathZoneEntry *a_pNode);
    ADeathZoneEntry *PopBack();
    void DeleteAll();
    TDeathZoneNodeRef Begin() const;
    TDeathZoneNodeRef End() const;
    ADeathZoneEntry *Front();
    TUINT Size();
};

extern TDeathZoneList s_aADeathZoneFreeList80197404;

// ADeathZone (0x1D0 bytes), as far as the death-zone code shows. Its unit is
// game/ADeathZone.cpp; the overridden slots are the ones in its vtable
// (_vt.10ADeathZone) that AHardDeathZone changes.
class ADeathZone : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ADeathZone();
    virtual ~ADeathZone(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35

    static void CreateVictims();
    static void DeleteVictims();

    // r3 is the hidden return slot and r4 this zone.
    TVector4 GetClosestRespawnPoint() const;
    void RemovePlayers();
    void RemoveAllVictims();
    void UpdateVictim(ADeathZoneEntry *a_pEntry, TFLOAT a_fDeltaTime);
    void Unk7F15F814();

    TString8 m_astrRespawnPoints[15];         // 0xD0..0x183: respawn point names
    ANTWorldEntity *m_apRespawnPoints[15];   // 0x184..0x1BF: entities found by name
    TDeathZoneList m_oList;           // 0x1C0
    TINT m_iState1C8;                 // 0x1C8
    TFLOAT m_fDamageTime;                 // 0x1CC
};

#endif
