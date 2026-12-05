
// ANTCharEntity: the character entity base class (the player entities, the
// enemies and the other characters derive from it).
#include <new>
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F19D954.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnkRecordArray.h"
#include "game/AModelInstance.h"
#include "game/TUnk80195D48.h"
#include "game/TUnk80195D88.h"
#include "game/AHudElement.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "game/TUnk7F02496C.h"
#include "toshi/TSkeleton.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F0154C0.h"
#include "game/TUnk7F14BA28.h"
#include "game/TUnk80197CFC.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TUtil.h"
#include "game/APropTramp.h"
#include "game/APropTrampPlatform.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGndMotorComponent.h"
#include "game/AActorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AAIPath.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/APlayerInputComponent.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ABarHudElement.h"
#include "game/TUnk80195960.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk8004FF50Deleter.h"

// The shared 0.0f in .sdata2, reached through r13.
extern TFLOAT lbl_80197CDC;

TDEFINE_CLASS_NORUNTIME(ANTCharEntity, ANTWorldEntityAnimated, 0x10000, 1);

extern const TINT lbl_80197CF8;
extern TFLOAT lbl_801984EC;
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984D0;
extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);
extern TPString8 lbl_80196FC0 __asm__("lbl_80196FC0");
extern TPString8 lbl_80196FF0 __asm__("lbl_80196FF0");
extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern TPString8 lbl_801971EC __asm__("lbl_801971EC");
extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");
extern TPString8 lbl_801970D8 __asm__("lbl_801970D8");
extern TPString8 lbl_801970DC __asm__("lbl_801970DC");
extern TPString8 lbl_801970E0 __asm__("lbl_801970E0");
extern TPString8 lbl_801970EC __asm__("lbl_801970EC");
extern TPString8 lbl_801970F0 __asm__("lbl_801970F0");
extern TPString8 lbl_801970F4 __asm__("lbl_801970F4");
extern TPString8 lbl_80197104 __asm__("lbl_80197104");
extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");
// Two global pooled strings with their text (another unit builds them).
// The animation names the knock-down handling plays (slot 140, fn_7F07C2F0).
TPString8Static s_strANTCharEntityRestart("restart");
TPString8Static s_strANTCharEntityKnockDown("knockDown");
extern TPString8 lbl_801970CC __asm__("lbl_801970CC");
extern TPString8 lbl_80197108 __asm__("lbl_80197108");
extern TPString8 lbl_801970D4 __asm__("lbl_801970D4");
extern TFLOAT lbl_801959C0 __asm__("lbl_801959C0");
extern TFLOAT lbl_801959C4 __asm__("lbl_801959C4");
extern TFLOAT lbl_801959C8 __asm__("lbl_801959C8");
extern TPString8 lbl_80196F44 __asm__("lbl_80196F44");

// The array of plain vectors (up to 10) the ground search callback below
// keeps (the vectors start at 0x10); the array of hit records is in
// game/TUnkRecordArray.h.
class TUnkVectorArray {
public:
    TUnkVectorArray() : m_iCount(0) {}
    void Clear() __asm__("fn_7F0788F4");
    TINT GetCount() __asm__("fn_7F0788A4");
    TINT GetCapacity() __asm__("fn_7F0788AC");
    void Add(const TVector4 &a_rcVector) __asm__("fn_7F0788B4");
    TVector4 &operator[](TINT a_iIndex) { TVector4 *pVectors = m_aVectors; return pVectors[a_iIndex]; }

    TINT m_iCount;                                       // 0x0
    TVector4 m_aVectors[10] __attribute__((aligned(16))); // 0x10
};

// The three collision callbacks of the move (fn_7F0777E4) and the slide
// (fn_7F078188). Each adds the hits it is told about to a hit array
// (slot 5, with no normal and no group). They have no constructor of their
// own: the users set m_pHits after the declaration (a constructor with an
// argument, though inlined, is also emitted out of line, which the
// original doesn't have).
//
// Vtable lbl_800543D8: slot 1 accepts the polygons whose normal points
// down less than lbl_801981D0, slot 6 keeps the group hit.
class TUnk800543D8 : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);
    virtual void Unk6(const TPString8 &a_rName);
    virtual ~TUnk800543D8() {}

    TPString8 m_strGroup;     // 0x4
    TUnkRecordArray *m_pHits; // 0x8
};

// Vtable lbl_80054388: only collects the hits.
class TUnk80054388 : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);
    virtual ~TUnk80054388() {}

    TUnkRecordArray *m_pHits; // 0x4
};

// Vtable lbl_80054338: slot 1 keeps the normal of every polygon hit (up to
// 10), slot 6 the group.
class TUnk80054338 : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);
    virtual void Unk6(const TPString8 &a_rName);
    virtual ~TUnk80054338() {}

    TUnkVectorArray m_oNormals; // 0x10
    TPString8 m_strGroup;       // 0xC0
    TUnkRecordArray *m_pHits;   // 0xC4
};

void TUnk800543D8::Unk6(const TPString8 &a_rName) { m_strGroup = a_rName; }

TBOOL TUnk800543D8::Unk5(TUnk7F068444 *a_pHit)
{
    if (m_pHits)
        m_pHits->Unk7F077F10(a_pHit, TVector4::VEC_ZERO, TPString8());
    return TFALSE;
}

TBOOL TUnk800543D8::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    return -a_rcNormal.y < g_fUnk801981D0;
}

TBOOL TUnk80054388::Unk5(TUnk7F068444 *a_pHit)
{
    if (m_pHits)
        m_pHits->Unk7F077F10(a_pHit, TVector4::VEC_ZERO, TPString8());
    return TFALSE;
}

void ANTCharEntity::Unk7F078B88(const TVector4 &a_rcCentre, TVector4 &a_rOut)
{
    a_rOut = a_rcCentre;
    a_rOut.y += Unk7F084640()->y;
}

TBOOL TUnk80054338::Unk1(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
{
    if (m_oNormals.GetCount() < m_oNormals.GetCapacity())
        m_oNormals.Add(a_rcNormal);
    return TFALSE;
}

void TUnk80054338::Unk6(const TPString8 &a_rName) { m_strGroup = a_rName; }

TBOOL TUnk80054338::Unk5(TUnk7F068444 *a_pHit)
{
    if (m_pHits)
        m_pHits->Unk7F077F10(a_pHit, TVector4::VEC_ZERO, TPString8());
    return TFALSE;
}

void TUnkRecordArray::Clear()
{
    for (TINT i = 0; i < m_iCount; i++) {
        TUnkRecord oEmpty;
        m_aRecords[i] = oEmpty;
    }
    m_iCount = 0;
}

TINT TUnkRecordArray::GetCount() { return m_iCount; }
TINT TUnkRecordArray::GetCapacity() { return 5; }

void TUnkRecordArray::Add(const TUnkRecord &a_rcRecord)
{
    m_aRecords[m_iCount] = a_rcRecord;
    m_iCount++;
}

void TUnkVectorArray::Clear()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_aVectors[i] = TVector4();
    m_iCount = 0;
}

TINT TUnkVectorArray::GetCount() { return m_iCount; }
TINT TUnkVectorArray::GetCapacity() { return 10; }

void TUnkVectorArray::Add(const TVector4 &a_rcVector)
{
    m_aVectors[m_iCount] = a_rcVector;
    m_iCount++;
}

// The character-state tests (other units call them by their addresses).
TBOOL Unk7F0776EC(TINT a_iState) __asm__("fn_7F0776EC");
TBOOL Unk7F077700(TINT a_iState) __asm__("fn_7F077700");
TBOOL Unk7F077714(TINT a_iState) __asm__("fn_7F077714");
TBOOL Unk7F0777D0(TINT a_iState) __asm__("fn_7F0777D0");
TBOOL Unk7F07768C(TINT a_iState) __asm__("fn_7F07768C");
TBOOL Unk7F077728(TINT a_iState) __asm__("fn_7F077728");
TINT Unk7F077784(TINT a_iState) __asm__("fn_7F077784");

TBOOL Unk7F0776EC(TINT a_iState) { return a_iState >= 1 && a_iState <= 0x38; }
TBOOL Unk7F077700(TINT a_iState) { return a_iState >= 0x3B && a_iState <= 0x65; }
TBOOL Unk7F077714(TINT a_iState) { return a_iState >= 0x68 && a_iState <= 0x6F; }
TBOOL Unk7F0777D0(TINT a_iState) { return a_iState >= 0x77 && a_iState <= 0x82; }

TBOOL Unk7F07768C(TINT a_iState)
{
    TBOOL bResult = 0;
    if (Unk7F0776EC(a_iState) || Unk7F077700(a_iState) || Unk7F077714(a_iState))
        bResult = 1;
    return bResult;
}

TBOOL Unk7F077728(TINT a_iState)
{
    if (a_iState == 0x62)
        return 0;
    if (!Unk7F07768C(a_iState))
        return 0;
    TBOOL bResult = 1;
    if (a_iState == 0x5B)
        bResult = 0;
    return bResult;
}

TINT Unk7F077784(TINT a_iState)
{
    if (!Unk7F07768C(a_iState))
        return 0;
    TINT iResult = 1;
    if (a_iState == 0x5B)
        iResult = 2;
    return iResult;
}

// The tuning-table lookup: a character state's id selects a word of the
// table at +4 of the tuning-data singleton (the table's layout is unknown).
TINT Unk7F0768D4(TINT a_iState) __asm__("fn_7F0768D4");

TINT Unk7F0768D4(TINT a_iState)
{
    TINT *aiTable = TUnk8019599C::ms_pSingleton->m_piUnk04;
    switch (a_iState) {
    case 0x1:
        return aiTable[0x8 / 4];
    case 0x2:
        return aiTable[0xC / 4];
    case 0x3:
        return aiTable[0x10 / 4];
    case 0x4:
        return aiTable[0x44 / 4];
    case 0x5:
        return aiTable[0x44 / 4];
    case 0x8:
        return aiTable[0xC4 / 4];
    case 0x9:
        return aiTable[0xC8 / 4];
    case 0xA:
        return aiTable[0xCC / 4];
    case 0xB:
        return aiTable[0xD0 / 4];
    case 0xC:
        return aiTable[0xD4 / 4];
    case 0xD:
        return aiTable[0xD8 / 4];
    case 0x6:
        return aiTable[0xDC / 4];
    case 0x7:
        return aiTable[0xE0 / 4];
    case 0xE:
        return aiTable[0x14 / 4];
    case 0xF:
        return aiTable[0x18 / 4];
    case 0x12:
        return aiTable[0x1C / 4];
    case 0x13:
        return aiTable[0x20 / 4];
    case 0x14:
        return aiTable[0x24 / 4];
    case 0x15:
        return aiTable[0x28 / 4];
    case 0x20:
        return aiTable[0x3C / 4];
    case 0x21:
        return aiTable[0x40 / 4];
    case 0x23:
        return aiTable[0x5C / 4];
    case 0x22:
        return aiTable[0x48 / 4];
    case 0x24:
        return aiTable[0x9C / 4];
    case 0x25:
        return aiTable[0xA0 / 4];
    case 0x27:
        return aiTable[0xA4 / 4];
    case 0x26:
        return aiTable[0xA4 / 4];
    case 0x16:
        return aiTable[0x2C / 4];
    case 0x17:
        return aiTable[0x30 / 4];
    case 0x18:
        return aiTable[0x34 / 4];
    case 0x19:
        return aiTable[0x38 / 4];
    case 0x1B:
        return aiTable[0xBC / 4];
    case 0x1C:
        return aiTable[0xBC / 4];
    case 0x1A:
        return aiTable[0xBC / 4];
    case 0x2C:
        return aiTable[0x6C / 4];
    case 0x2D:
        return aiTable[0x70 / 4];
    case 0x2E:
        return aiTable[0x74 / 4];
    case 0x2F:
        return aiTable[0xA8 / 4];
    case 0x30:
        return aiTable[0xAC / 4];
    case 0x31:
        return aiTable[0xF8 / 4];
    case 0x32:
        return aiTable[0xFC / 4];
    case 0x1E:
        return aiTable[0x10C / 4];
    case 0x1F:
        return aiTable[0x10C / 4];
    case 0x1D:
        return aiTable[0x10C / 4];
    case 0x34:
        return aiTable[0x12C / 4];
    case 0x35:
        return aiTable[0x130 / 4];
    case 0x33:
        return aiTable[0x174 / 4];
    case 0x36:
        return aiTable[0x134 / 4];
    case 0x37:
        return aiTable[0x138 / 4];
    case 0x28:
        return aiTable[0x4C / 4];
    case 0x29:
        return aiTable[0x50 / 4];
    case 0x2A:
        return aiTable[0x54 / 4];
    case 0x2B:
        return aiTable[0x58 / 4];
    case 0x38:
        return aiTable[0x11C / 4];
    case 0x6F:
        return aiTable[0x94 / 4];
    case 0x87:
        return aiTable[0x98 / 4];
    case 0x59:
        return aiTable[0x100 / 4];
    case 0x68:
        return aiTable[0xE8 / 4];
    case 0x58:
        return aiTable[0xE4 / 4];
    case 0x6B:
        return aiTable[0xEC / 4];
    case 0x6C:
        return aiTable[0xF0 / 4];
    case 0x6D:
        return aiTable[0xF4 / 4];
    case 0x3B:
        return aiTable[0x60 / 4];
    case 0x3C:
        return aiTable[0x64 / 4];
    case 0x3D:
        return aiTable[0x68 / 4];
    case 0x3E:
        return aiTable[0x4 / 4];
    case 0x3F:
        return aiTable[0x78 / 4];
    case 0x40:
        return aiTable[0x7C / 4];
    case 0x41:
        return aiTable[0x80 / 4];
    case 0x42:
        return aiTable[0x84 / 4];
    case 0x4C:
        return aiTable[0x120 / 4];
    case 0x4D:
        return aiTable[0x124 / 4];
    case 0x4E:
        return aiTable[0x128 / 4];
    case 0x43:
        return aiTable[0xB0 / 4];
    case 0x44:
        return aiTable[0xB4 / 4];
    case 0x45:
        return aiTable[0xB8 / 4];
    case 0x46:
        return aiTable[0x88 / 4];
    case 0x47:
        return aiTable[0x8C / 4];
    case 0x48:
        return aiTable[0x90 / 4];
    case 0x49:
        return aiTable[0x110 / 4];
    case 0x4A:
        return aiTable[0x114 / 4];
    case 0x4B:
        return aiTable[0x118 / 4];
    case 0x4F:
        return aiTable[0x13C / 4];
    case 0x50:
        return aiTable[0x104 / 4];
    case 0x51:
        return aiTable[0x108 / 4];
    case 0x54:
        return aiTable[0x148 / 4];
    case 0x55:
        return aiTable[0x14C / 4];
    case 0x56:
        return aiTable[0x150 / 4];
    case 0x57:
        return aiTable[0x154 / 4];
    case 0x52:
        return aiTable[0x140 / 4];
    case 0x53:
        return aiTable[0x144 / 4];
    case 0x5A:
        return aiTable[0x158 / 4];
    case 0x5B:
        return aiTable[0x15C / 4];
    case 0x5E:
        return aiTable[0x160 / 4];
    case 0x5F:
        return aiTable[0x164 / 4];
    case 0x60:
        return aiTable[0x168 / 4];
    case 0x61:
        return aiTable[0x16C / 4];
    case 0x62:
        return aiTable[0x170 / 4];
    case 0x64:
        return aiTable[0x17C / 4];
    case 0x63:
        return aiTable[0x178 / 4];
    default:
        return 0;
    }
}

TINT Unk7F076FD0(TINT a_iState) __asm__("fn_7F076FD0");

TINT Unk7F076FD0(TINT a_iState)
{
    switch (a_iState) {
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
        return 0;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        return 1;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        return 2;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
        return 3;
    case 0x28:
        return 0;
    case 0x29:
        return 1;
    case 0x2A:
        return 3;
    case 0x2B:
        return 2;
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
        return 3;
    case 0x6F:
        return 2;
    default:
        return 5;
    }
}

TINT Unk7F077050(TINT a_iState) __asm__("fn_7F077050");

TINT Unk7F077050(TINT a_iState)
{
    TINT *aiTable = *reinterpret_cast<TINT **>(TUnk8019599C::ms_pSingleton->m_aUnk10);
    switch (a_iState) {
    case 0x1:
        return aiTable[0x4 / 4];
    case 0x2:
        return aiTable[0x8 / 4];
    case 0x3:
        return aiTable[0xC / 4];
    case 0x5:
        return aiTable[0x3C / 4];
    case 0x4:
        return aiTable[0x3C / 4];
    case 0x8:
        return aiTable[0xB4 / 4];
    case 0x9:
        return aiTable[0xB8 / 4];
    case 0xA:
        return aiTable[0xBC / 4];
    case 0xB:
        return aiTable[0xC0 / 4];
    case 0xC:
        return aiTable[0xC4 / 4];
    case 0xD:
        return aiTable[0xC8 / 4];
    case 0xE:
        return aiTable[0x14 / 4];
    case 0xF:
        return aiTable[0x18 / 4];
    case 0x12:
        return aiTable[0x1C / 4];
    case 0x13:
        return aiTable[0x20 / 4];
    case 0x14:
        return aiTable[0x24 / 4];
    case 0x15:
        return aiTable[0x28 / 4];
    case 0x18:
        return aiTable[0x2C / 4];
    case 0x16:
        return aiTable[0x2C / 4];
    case 0x17:
        return aiTable[0x30 / 4];
    case 0x19:
        return aiTable[0x30 / 4];
    case 0x1A:
        return aiTable[0xAC / 4];
    case 0x1C:
        return aiTable[0xAC / 4];
    case 0x1B:
        return aiTable[0xAC / 4];
    case 0x2C:
        return aiTable[0x64 / 4];
    case 0x2D:
        return aiTable[0x68 / 4];
    case 0x2E:
        return aiTable[0x6C / 4];
    case 0x2F:
        return aiTable[0xE0 / 4];
    case 0x30:
        return aiTable[0xE4 / 4];
    case 0x31:
        return aiTable[0xD8 / 4];
    case 0x32:
        return aiTable[0xDC / 4];
    case 0x33:
        return aiTable[0x13C / 4];
    case 0x20:
        return aiTable[0x34 / 4];
    case 0x21:
        return aiTable[0x38 / 4];
    case 0x22:
        return aiTable[0x40 / 4];
    case 0x23:
        return aiTable[0x54 / 4];
    case 0x24:
        return aiTable[0xA0 / 4];
    case 0x25:
        return aiTable[0xA4 / 4];
    case 0x26:
        return aiTable[0xA8 / 4];
    case 0x27:
        return aiTable[0xA8 / 4];
    case 0x28:
        return aiTable[0x44 / 4];
    case 0x29:
        return aiTable[0x48 / 4];
    case 0x2A:
        return aiTable[0x4C / 4];
    case 0x2B:
        return aiTable[0x50 / 4];
    case 0x36:
        return aiTable[0x154 / 4];
    case 0x37:
        return aiTable[0x158 / 4];
    case 0x6F:
        return aiTable[0x98 / 4];
    case 0x59:
        return aiTable[0xE8 / 4];
    case 0x6B:
        return aiTable[0xFC / 4];
    case 0x6C:
        return aiTable[0x100 / 4];
    case 0x6D:
        return aiTable[0x104 / 4];
    case 0x3B:
        return aiTable[0x58 / 4];
    case 0x3C:
        return aiTable[0x5C / 4];
    case 0x3D:
        return aiTable[0x60 / 4];
    case 0x3E:
        return aiTable[0x0 / 4];
    case 0x3F:
        return aiTable[0x70 / 4];
    case 0x40:
        return aiTable[0x74 / 4];
    case 0x41:
        return aiTable[0x78 / 4];
    case 0x42:
        return aiTable[0x7C / 4];
    case 0x4C:
        return aiTable[0x80 / 4];
    case 0x4D:
        return aiTable[0x84 / 4];
    case 0x4E:
        return aiTable[0x88 / 4];
    case 0x43:
        return aiTable[0xCC / 4];
    case 0x44:
        return aiTable[0xD0 / 4];
    case 0x45:
        return aiTable[0xD4 / 4];
    case 0x46:
        return aiTable[0x8C / 4];
    case 0x47:
        return aiTable[0x90 / 4];
    case 0x48:
        return aiTable[0x94 / 4];
    case 0x49:
        return aiTable[0x108 / 4];
    case 0x4A:
        return aiTable[0x10C / 4];
    case 0x4F:
        return aiTable[0x118 / 4];
    case 0x50:
        return aiTable[0x11C / 4];
    case 0x51:
        return aiTable[0x120 / 4];
    case 0x52:
        return aiTable[0x124 / 4];
    case 0x53:
        return aiTable[0x128 / 4];
    case 0x54:
        return aiTable[0x12C / 4];
    case 0x55:
        return aiTable[0x130 / 4];
    case 0x56:
        return aiTable[0x134 / 4];
    case 0x57:
        return aiTable[0x138 / 4];
    case 0x5E:
        return aiTable[0x140 / 4];
    case 0x5F:
        return aiTable[0x144 / 4];
    case 0x60:
        return aiTable[0x148 / 4];
    case 0x61:
        return aiTable[0x14C / 4];
    case 0x62:
        return aiTable[0x150 / 4];
    case 0x5A:
        return aiTable[0xEC / 4];
    case 0x5B:
        return aiTable[0xF0 / 4];
    case 0x5C:
        return aiTable[0xF4 / 4];
    case 0x5D:
        return aiTable[0xF8 / 4];
    case 0x64:
        return aiTable[0x10 / 4];
    default:
        return 0;
    }
}

void TUnkRecordArray::Unk7F077F10(TUnk7F068444 *a_pHit, const TVector4 &a_rcNormal, const TPString8 &a_rcGroup)
{
    if (GetCount() < GetCapacity()) {
        for (TINT i = 0; i < GetCount(); i++) {
            if (m_aRecords[i].m_pHit == a_pHit)
                return;
        }
        TUnkRecord oRecord = { a_pHit, a_rcNormal, a_rcGroup };
        Add(oRecord);
    }
}

// Pushes a_rvMove out along a_vNormal: by its part into the surface plus
// the collision pushback (the vertical pushback on a ceiling-like face; a
// face that leans down is made vertical first), scaled by a_fScale.
void Unk7F07802C(TVector4 &a_rvMove, TVector4 a_vNormal, TFLOAT a_fScale)
{
    TVector4 vDir = a_rvMove;
    vDir.Normalise();
    TFLOAT fPush = -a_vNormal.Unk7F299154(vDir);
    if (!(-a_vNormal.y >= g_fUnk801981D0)) {
        if (!(a_vNormal.y >= 0.0f)) {
            a_vNormal.y = 0.0f;
            a_vNormal.Normalise();
        }
        fPush += g_cvCollisionPushback.m_fValue;
    } else {
        fPush += g_cvCollisionVerticalPushback.m_fValue;
    }
    a_rvMove.Add(a_vNormal * fPush * a_fScale);
}

// The collision's skin and step constants.
extern const TFLOAT g_fUnk801981D4 __asm__("lbl_801981D4");
extern const TFLOAT g_fUnk801984E0 __asm__("lbl_801984E0");
extern TFLOAT g_fUnk801959A8 __asm__("lbl_801959A8");

TBOOL ANTCharEntity::Unk7F078188(const TVector4 &a_rcStart, TVector4 &a_rvMove, TUnkRecordArray *a_pHits)
{
    TVector4 vOriginal = a_rvMove;
    TUnk80054338 oFilter;
    oFilter.m_pHits = a_pHits;
    TFLOAT fDist;
    TVector4 vDir;
    TVector4 vNormal;
    TINT iUnk;
    for (TINT i = 0; i <= 3; i++) {
        TFLOAT fLength = a_rvMove.Magnitude();
        if (fLength <= 0.0f)
            return TFALSE;
        vDir = a_rvMove;
        fDist = fLength;
        vDir.Divide(fLength);
        oFilter.m_oNormals.Clear();
        TUnk7F068444 *pHit = (TUnk7F068444 *)TUnk801958E8::GetSingleton()->Unk7F063110(
            a_rcStart, *Unk7F084640(), vDir, &fDist, &vNormal, 0.0f, &iUnk, m_pUnk20, &oFilter, 0, m_iUnk24, 4);
        if (pHit == TNULL)
            return TTRUE;
        if (oFilter.m_oNormals.GetCount() > 0) {
            TVector4 vMoveDir = a_rvMove;
            TBOOL bAllUp = TTRUE;
            vMoveDir.Normalise();
            for (TINT j = 0; j < oFilter.m_oNormals.GetCount(); j++) {
                TVector4 &rNormal = oFilter.m_oNormals[j];
                if (!(-rNormal.y >= g_fUnk801981D0) && rNormal.Unk7F299154(vMoveDir) < 0.0f) {
                    bAllUp = TFALSE;
                    break;
                }
            }
            if (bAllUp == TTRUE) {
                Unk7F07802C(a_rvMove, TVector4::VEC_NEGY, fLength - fDist);
            } else {
                for (TINT k = 0; k < oFilter.m_oNormals.GetCount(); k++) {
                    TVector4 &rNormal = oFilter.m_oNormals[k];
                    if (!(-rNormal.y > g_fUnk801981D0) && !(rNormal.Unk7F299154(vMoveDir) >= 0.0f))
                        Unk7F07802C(a_rvMove, rNormal, fLength - fDist);
                }
            }
        } else {
            Unk7F07802C(a_rvMove, vNormal, fLength - fDist);
        }
        if (!(a_rvMove.Unk7F299154(vOriginal) > g_cvCollisionOscillateDot.m_fValue))
            return TFALSE;
        if (a_pHits)
            a_pHits->Unk7F077F10(pHit, vNormal, oFilter.m_strGroup);
    }
    TFLOAT fLength = a_rvMove.Magnitude();
    if (!(fLength > 0.0f))
        return TFALSE;
    vDir = a_rvMove;
    fDist = fLength;
    vDir.Divide(fLength);
    return TUnk801958E8::GetSingleton()->Unk7F063110(a_rcStart, *Unk7F084640(), vDir, &fDist, &vNormal, 0.0f, &iUnk,
                                                     m_pUnk20, &oFilter, 0, m_iUnk24, 4) == TNULL;
}

TVector4 ANTCharEntity::Unk7F0777E4(TVector4 a_vMove, TVector4 &a_rvPosition, TUnkRecordArray *a_pHits)
{
    TVector4 vMove = a_vMove;
    TVector4 vStart = Unk7F0847A8();
    TVector4 vEnd;
    TVector4 vDir;
    TVector4 vNormal;
    vEnd = vStart + a_vMove;
    vDir = vEnd - vStart;
    TFLOAT fLength = vDir.Magnitude();
    TFLOAT fSlope = 0.0f;
    if (!(fLength > fSlope)) {
        Unk7F078B88(vStart, a_rvPosition);
        return a_vMove;
    }
    TFLOAT fDist = fLength;
    vDir.Divide(fLength);
    TINT iUnk;
    TFLOAT fRadius = Unk7F084634();
    TUnk80054388 oHitFilter;
    oHitFilter.m_pHits = a_pHits;
    TUnk7F068444 *pHit = (TUnk7F068444 *)TUnk801958E8::GetSingleton()->Unk7F063110(
        vStart, *Unk7F084640(), vDir, &fDist, &vNormal, fRadius, &iUnk, m_pUnk20, &oHitFilter, 0, m_iUnk24, 4);
    if (pHit == TNULL) {
        Unk7F078B88(vEnd, a_rvPosition);
        return a_vMove;
    }
    TVector4 vSavedStart = vStart;
    TVector4 vSavedEnd = vEnd;
    if (!(vNormal.y > -g_fUnk801981D0)) {
        TFLOAT fUp = -vNormal.y;
        if (!(fUp >= 1.0f))
            fSlope = (1.0f - fUp) / (1.0f - g_fUnk801981D0);
        fRadius = Unk7F084634() + fSlope * g_fUnk801984E0;
    } else {
        fRadius = Unk7F084634();
    }
    fRadius += g_fUnk801981D4;
    vStart.y -= fRadius;
    vEnd.y -= fRadius;
    fDist = fLength;
    pHit = (TUnk7F068444 *)TUnk801958E8::GetSingleton()->Unk7F063110(
        vStart, *Unk7F084640(), vDir, &fDist, &vNormal, 0.0f, &iUnk, m_pUnk20, TNULL, 0, m_iUnk24, 4);
    if (pHit == TNULL) {
        TUnk800543D8 oGroundFilter;
        oGroundFilter.m_pHits = a_pHits;
        fRadius += g_fUnk801959A8;
        pHit = (TUnk7F068444 *)TUnk801958E8::GetSingleton()->Unk7F063110(
            vEnd, *Unk7F084640(), TVector4::VEC_POSY, &fRadius, &vNormal, 0.0f, &iUnk, m_pUnk20, &oGroundFilter, 0,
            m_iUnk24, 4);
        if (pHit != TNULL) {
            vEnd.y += fRadius - g_cvCollisionVerticalPushback.m_fValue;
            Unk7F07802C(vMove, vNormal, g_cvCollisionVerticalPushback.m_fValue);
            Unk7F078B88(vEnd, a_rvPosition);
            if (a_pHits)
                a_pHits->Unk7F077F10(pHit, vNormal, oGroundFilter.m_strGroup);
            return vMove;
        }
    }
    vStart = vSavedStart;
    vEnd = vSavedEnd;
    if (Unk7F078188(vStart, vMove, a_pHits)) {
        Unk7F078B88(vStart + vMove, a_rvPosition);
        return vMove;
    }
    Unk7F078B88(Unk7F0847A8(), a_rvPosition);
    if (a_pHits)
        a_pHits->Clear();
    return TVector4::VEC_ZERO;
}

ANTCharEntity::ANTCharEntity(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
    , m_fUnk150(0.6f)
    , m_fUnk154(0.8f)
    , m_fUnk158(2.0f)
    , m_fUnk15C(3.0f)
    , m_fUnk160(0.0f)
    , m_iUnk164(1)
    , m_fUnk168(lbl_801984EC)
    , m_pUnk16C(TNULL)
    , m_pUnk170(TNULL)
    , m_iUnk174(-1)
    , m_fUnk178(0.0f)
    , m_iUnk17C(0x64)
    , m_iUnk180(0x64)
    , m_pUnk184(TNULL)
    , m_iUnk188(0)
    , m_pUnk224(TNULL)
    , m_fUnk228(0.0f)
    , m_iUnk22C(0)
    , m_fUnk230(0.0f)
    , m_fUnk234(0.0f)
    , m_fUnk238(1.0f)
    , m_fUnk23C(1.0f)
    , m_fUnk240(1.0f)
    , m_vUnk250(TVector4::VEC_ZERO)
    , m_fUnk260(0.0f)
    , m_iUnk284(1)
    , m_iUnk288(0)
    , m_iUnk28C(3)
    , m_fUnk290(0.01f)
    , m_iUnk294(0)
    , m_fUnk2A8(10.0f)
    , m_fUnk2AC(0.0f)
    , m_iUnk2B0(0)
    , m_iUnk2B4(0)
    , m_pUnk2B8(TNULL)
    , m_iUnk2BC(0)
    , m_fUnk2C8(0.0f)
    , m_iUnk2CC(0)
    , m_vUnk2D0(TVector4::VEC_ZERO)
{
    TUtil::MemClear(m_apUnk298, 8);
    TUtil::MemClear(m_apUnk2A0, 8);
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), lbl_80197CF8);

    TINT iSet;
    {
        TRef<AModelInstance> oModel1(m_pAnimD0->GetModelRef());
        iSet = oModel1->m_pUnk18->m_iUnk44;
    }
    if (iSet != 0) {
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        {
            TRef<AModelInstance> oModel2(m_pAnimD0->GetModelRef());
            pList->Unk7F067E24((TUnk7F067434 *)iSet, (TUnk7F0674F8 *)oModel2->m_pUnk04);
        }
        m_pUnk20->m_pList = pList;
    }
    m_fUnk80 = 0.4f;
    ANTCharEntity::Unk7F082B04(TVector4(0.1f, 0.4f, 0.1f, 1.0f));
    m_oUnk84.Set(0, TTRUE);
    m_oUnk84.Set(1, TTRUE);
    m_oUnk84.Set(2, TTRUE);
    m_oUnk84.Set(4, TTRUE);
    m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F07B314, 0);
    ANTCharEntity::Unk7F07C2F0(m_iUnk88);
    m_iUnk24 = TUnk80197CFC::ms_iFlags | 8;
    TBOOL bTuning = TUnk7F14BA28::ms_pSingleton != TNULL;
    if (bTuning == 1)
        m_fUnk2A8 = TUnk7F14BA28::ms_pSingleton->Unk7F14BEE8(6);
    {
        TRef<AModelInstance> oModel3(m_pAnimD0->GetModelRef());
        m_iUnk2C0 = oModel3->Unk7F05C16C(TString8("c_spine"));
    }
    {
        TRef<AModelInstance> oModel4(m_pAnimD0->GetModelRef());
        oModel4->Unk7F05D0AC();
    }
}

TBOOL ANTCharEntity::Unk7F080388() { return m_iUnk284; }
TINT ANTCharEntity::Unk7F084688() { return m_iUnk180 + m_iUnk294 <= 0; }
TINT ANTCharEntity::Unk7F0803B0() { return m_iUnk22C; }
void *ANTCharEntity::Unk7F0803B8() { return m_pUnk224; }
TFLOAT ANTCharEntity::Unk7F0803C0() { return 1.5f; }
TINT ANTCharEntity::Unk7F0803CC() { return m_iUnk164; }
TINT ANTCharEntity::Unk7F0803D4() { return 0; }
TBOOL ANTCharEntity::Unk7F0803DC(TINT a_iState) { m_iUnk174 = a_iState; return 1; }
TINT ANTCharEntity::Unk7F08466C() { return m_fUnk240 != m_fUnk23C; }
TINT ANTCharEntity::Unk7F084674() { return m_fUnk240 != 1.0f && !Unk7F08466C(); }
TINT ANTCharEntity::Unk7F08045C() { return 0; }
TBOOL ANTCharEntity::Unk7F080464() { return 0; }
TBOOL ANTCharEntity::Unk7F08046C() { return 0; }
TINT ANTCharEntity::Unk7F080474() { return 0; }
void ANTCharEntity::Unk7F08047C(TFLOAT a_fUnk) { m_fUnk228 = a_fUnk; }
TINT ANTCharEntity::Unk7F080484() { return 0; }
void ANTCharEntity::Unk7F08048C() {}
void ANTCharEntity::Unk7F080490(TINT) {}
TFLOAT ANTCharEntity::Unk7F080494() { return -1.0f; }
TBOOL ANTCharEntity::Unk7F0804A0() { return 1; }
TINT ANTCharEntity::Unk7F0804A8() { return m_iUnk2C4; }
void ANTCharEntity::Unk7F0804B0(TINT a_iUnk) { m_iUnk2C4 = a_iUnk; }
TINT ANTCharEntity::Unk7F0804B8() { return 1; }
void ANTCharEntity::Unk7F0804C0() {}
void ANTCharEntity::Unk7F0804C4() { m_fUnk178 = lbl_80197CDC; }
TFLOAT ANTCharEntity::Unk7F0804E0() { return 0.001f; }
TFLOAT ANTCharEntity::Unk7F0804EC() { return 0.001f; }
TFLOAT ANTCharEntity::Unk7F0804F8() { return 0.05f; }
TVector4 ANTCharEntity::Unk7F080504() { return TVector4(1.0f, -1.0f, -1.0f, 1.0f); }
TINT ANTCharEntity::Unk7F0846AC() { return 0; }
void ANTCharEntity::Unk7F080534(AAnimationBreakpoint *, void *) {}
void ANTCharEntity::Unk7F080538(AAnimationBreakpoint *, void *) {}
void ANTCharEntity::Unk7F084798(TINT, TINT, TINT) {}
TBOOL ANTCharEntity::Unk7F084680() { return 1; }
TINT ANTCharEntity::Unk7F080548() { return 0; }
// The word at 0x24 of the object at 0xC of the tuning-data singleton: the
// other units read it as a float (ADannyBehaviour), this one as a word.
void *ANTCharEntity::Unk7F0804D0()
{
    return *reinterpret_cast<void **>(&TUnk8019599C::ms_pSingleton->m_pUnk0C->m_fUnk24);
}

// A trail kept per weapon swing: two lists of position nodes (0x2A0) and two
// state blocks (0x298), all freed by the destructor.
class TUnkTrailNode : public T2GenericSList::Node {
public:
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    TUINT8 m_aUnk24[0xC];
};

// The state block of a trail (0x30 bytes, cleared when made).
struct TUnkTrailState {
    TINT m_iOn;          // 0x0
    TFLOAT m_fTimer;     // 0x4: counts down to the next sample
    TUINT8 m_aUnk08[8];  // 0x8
    TVector4 m_vUnk10;   // 0x10: the weighted mean of the steps between the samples
    TVector4 m_vUnk20;   // 0x20: the last one long enough, flattened
};

// Per trail: the time between two samples and the weight lost per step.
static const TFLOAT s_aTrailTimes[2][2] = { { 0.25f, 0.0f }, { 0.1f, 0.05f } };

ANTCharEntity::~ANTCharEntity()
{
    for (TINT i = 0; i <= 1; i++) {
        if (m_apUnk2A0[i] != TNULL) {
            m_apUnk2A0[i]->DeleteAll();
            if (m_apUnk2A0[i] != TNULL)
                delete m_apUnk2A0[i];
        }
        if (m_apUnk298[i] != TNULL)
            delete (TUINT8 *)m_apUnk298[i];
    }
    m_oListener210.Disconnect();
    if (m_pUnk20->m_pList != TNULL)
        m_pUnk20->m_pList->Unk7F067DFC(3);
    if (m_pUnk20 != TNULL)
        delete m_pUnk20;
    if (m_pUnk184 != TNULL) {
        TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(m_pUnk184);
        if (m_pUnk184 != TNULL)
            delete m_pUnk184;
    }
}

void *ANTCharEntity::Unk7F079730()
{
    AAIBehaviour *pBehaviour = (AAIBehaviour *)AAIBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ANTCharEntity::Unk7F0797A4()
{
    AAISchedule *pSchedule = (AAISchedule *)AAISchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void *ANTCharEntity::Unk7F079814()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->Unk10(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pMotor);
    return pMotor;
}

void *ANTCharEntity::Unk7F079888()
{
    AActorComponent *pActor = (AActorComponent *)AActorComponent::ms_oClass.CreateObject();
    pActor->Unk10(this);
    pActor->m_pUnk0C = this;
    pActor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pActor);
    pActor->SetUnk10(0);
    return pActor;
}

void ANTCharEntity::Unk7F079494()
{
    Unk7F079814();
    Unk7F079888();
}

void ANTCharEntity::Unk7F0794EC()
{
    APlayerInputComponent *pInput = (APlayerInputComponent *)APlayerInputComponent::ms_oClass.CreateObject();
    static_cast<ANTEntityComponent *>(pInput)->Unk10(this);
    pInput->m_pUnk0C = this;
    pInput->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pInput);
    pInput->m_pUnk18 = m_oComponents.m_pMotor;
}

void ANTCharEntity::Unk7F079564()
{
    m_pUnk170 = Unk7F079730();
    AAIPathFinder *pPathFinder = (AAIPathFinder *)AAIPathFinder::ms_oClass.CreateObject();
    pPathFinder->Unk10(this);
    pPathFinder->m_pUnk0C = this;
    pPathFinder->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pPathFinder);
    AAIPath *pPath = (AAIPath *)AAIPath::ms_oClass.CreateObject();
    pPath->Unk10(this);
    pPath->m_pUnk0C = this;
    pPath->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pPath);
    AAIMoveProbe *pProbe = (AAIMoveProbe *)AAIMoveProbe::ms_oClass.CreateObject();
    pProbe->Unk10(this);
    pProbe->m_pUnk0C = this;
    pProbe->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pProbe);
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->Unk10(this);
    pNavigator->m_pUnk0C = this;
    pNavigator->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pNavigator);
    AAISteer *pSteer = (AAISteer *)AAISteer::ms_oClass.CreateObject();
    pSteer->Unk10(this);
    pSteer->m_pUnk0C = this;
    pSteer->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSteer);
    Unk7F0797A4();
}

void ANTCharEntity::Unk7F079918(TINT a_iForce)
{
    if (a_iForce != 0 || m_oComponents.m_pMotor->Unk15() != 0)
        Unk7F084810(2, -1.0f);
}

void ANTCharEntity::Unk7F079990(TFLOAT a_fDeltaTime)
{
    TINT iState = Unk7F084624();
    // A local, not a literal: the original compares >= 0x16 (cmpwi 0x16;
    // bge), which GCC would fold into > 0x15 for a literal.
    TINT iFirst = 0x16;
    if (iState > 6) {
        if (iState <= 0x17) {
            if (iState >= iFirst || iState == 0x14)
                Unk7F079A08();
        }
    }
}

void ANTCharEntity::Unk7F079A08()
{
    TVector4 oVelocity;
    switch (Unk7F084624()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->Unk17(oVelocity);
        if (m_oComponents.m_pMotor->Unk14(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->Unk15() != 0) {
            if (!(oVelocity.y < 0.0f)) {
                m_pAnimD0->KillAllAnimations();
                Unk7F084810(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

// The original copies the position into a parameter on the stack before
// storing it: a by-value setter.
static inline void SetRespawn(ANTCharEntity *a_pChar, TVector4 a_vPosition) { a_pChar->m_vUnk2D0 = a_vPosition; }

static inline void SetCentre(TUnk7F068444 *a_pCollision, TVector4 a_vCentre) { a_pCollision->m_vUnk10 = a_vCentre; }

// Slot 11: the character's update.
void ANTCharEntity::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TVector4 vOld = m_vTranslation;
    if (!(m_fUnk2C8 <= 0.0f)) {
        m_fUnk2C8 -= a_fDeltaTime;
        if (!(m_fUnk2C8 > 0.0f)) {
            {
                TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                oModel->m_vUnk50 = TVector4::VEC_ZERO;
            }
            m_fUnk2C8 = 0.0f;
        }
    } else if (m_iUnk2CC == 0) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_vUnk50 = TVector4::VEC_ZERO;
    }
    if (Unk7F084624() == 4) {
        ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
        return;
    }
    if (!(m_fUnk178 <= 0.0f))
        m_fUnk178 -= a_fDeltaTime;
    if (Unk7F080388())
        Unk7F079990(a_fDeltaTime);
    Unk7F07C86C(a_fDeltaTime);
    SetCentre(m_pUnk20, Unk7F0847A8());
    Unk7F07BFF8(a_fDeltaTime);
    Unk7F07A364(a_fDeltaTime);
    if (m_iUnk188 == 1) {
        if (m_iUnk180 < m_iUnk17C / 4)
            static_cast<ABarHudElement *>(m_pUnk184)->Unk7F016218(1);
        else if (static_cast<ABarHudElement *>(m_pUnk184)->m_iUnk20 == 1)
            static_cast<ABarHudElement *>(m_pUnk184)->Unk7F016218(0);
    }
    if (!m_oComponents.m_pMotor->Unk15()) {
        if (!(m_fUnk228 <= 0.0f)) {
            m_fUnk228 -= a_fDeltaTime;
        } else {
            m_oComponents.m_pMotor->Unk39(0);
            if (Unk7F084624() != 0x92 && Unk7F084624() != 0x85 && Unk7F084624() != 0x8A)
                m_oComponents.m_pMotor->Unk37(0);
        }
    }
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    m_fUnk168 += a_fDeltaTime;
    if (Unk7F0803D4()) {
        m_fUnk168 = 0.0f;
        if (Unk7F0804A0() == 1)
            Unk7F0804B0(1);
    }
    for (TINT i = 0; i <= 1; i++) {
        if (m_apUnk298[i] != TNULL && m_apUnk298[i]->m_iOn != 0)
            Unk7F07EC88(i, a_fDeltaTime);
    }
    if (Unk7F080388()) {
        TUnk80195960 *pCamera = TUnk80195960::ms_pSingleton;
        if (pCamera->m_iUnk160 == 2) {
            const TVector4 *pCentre = pCamera->Unk7F073004();
            TFLOAT fRadius = pCamera->Unk7F07300C();
            TFLOAT fOld = TVector4::DistanceXZ(*pCentre, vOld);
            TFLOAT fNew = TVector4::DistanceXZ(*pCentre, GetTranslation());
            if (!(fOld >= fRadius)) {
                if (!(fNew < fRadius)) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::Unk7F084118(vPosition);
                }
                if (!(fRadius - TVector4::DistanceXZ(*pCentre, GetTranslation()) > 0.1f)) {
                    TVector4 vDirection = GetTranslation() - *pCentre;
                    vDirection.NormaliseXZ();
                    pCamera->Unk7F0730D4(vDirection);
                }
            } else {
                if (!(fNew <= fOld)) {
                    TVector4 vPosition(vOld.x, GetTranslation().y, vOld.z, 1.0f);
                    ANTWorldEntityAnimated::Unk7F084118(vPosition);
                }
                TVector4 vDirection = GetTranslation() - *pCentre;
                vDirection.NormaliseXZ();
                pCamera->Unk7F0730D4(vDirection);
            }
        }
    }
    TUnk7F074AB4 *pMotor = m_oComponents.GetMotor();
    if (pMotor->Unk15() && pMotor->Unk16()) {
        if (m_oComponents.GetMoveProbe()->IsStandablePosition(Unk7F0847A8(), g_fUnk80195A9C, 0, 2.0f)) {
            Unk7F0840F0(m_vUnk2D0);
            m_vUnk2D0.y -= 0.2f;
            if (m_iUnk2B4 != 0) {
                SetRespawn(reinterpret_cast<ANTCharEntity *>(m_pUnk2B8), m_vUnk2D0);
            }
        }
    }
}

void ANTCharEntity::Unk7F083C50()
{
    ANTWorldEntity::Unk7F083C50();
}

TBOOL ANTCharEntity::Unk7F07B170()
{
    TINT iState = Unk7F084624();
    switch (iState) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16:
        return 0;
    }
    return 1;
}

// Turns the motor towards the entity at 0x16C, unless the motor already
// moves away from it (its direction on XZ points the other way).
void ANTCharEntity::Unk7F07B1D0()
{
    if (m_pUnk16C) {
        TVector4 vFacing = m_pUnk16C->GetTranslation() - GetTranslation();
        vFacing.NormaliseXZ();
        TVector4 vVelocity;
        m_oComponents.m_pMotor->Unk17(vVelocity);
        TVector4 vDirection = vVelocity;
        vDirection.NormaliseXZ();
        if (vVelocity.MagnitudeSqXZ() != 0.0f && vDirection.x * vFacing.x + vDirection.z * vFacing.z <= 0.0f)
            return;
        m_oComponents.m_pMotor->Unk25(vFacing);
    }
}

TBOOL ANTCharEntity::Unk7F07B314(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<ANTCharEntity *>(a_pCaller)->Unk7F07B334(static_cast<AAnimationBreakpoint *>(a_pOwner),
                                                                static_cast<TUnk7F19D954Data *>(a_pData));
}

TBOOL ANTCharEntity::Unk7F07B334(AAnimationBreakpoint *a_pBreakpoint, TUnk7F19D954Data *a_pList)
{
    for (TINT i = 0, iCount = a_pList->GetCount(); i < iCount; i++) {
        TUnk7F19D954Entry *pEntry = &a_pList->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            Unk7F080538(a_pBreakpoint, pEntry);
            break;
        case 1:
            Unk7F07BB8C(a_pBreakpoint, pEntry);
            break;
        case 2:
            Unk7F080534(a_pBreakpoint, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

// The entity whose TObject (at 0x18) a_pUnk points to.
static inline ANTWorldEntity *SenderEntity(void *a_pUnk) { return (ANTWorldEntity *)((TUINT8 *)a_pUnk - 0x18); }

// Slot 33: a hit of kind a_iId from a_pUnk (the sender's TObject, 0x18 into
// its entity) at *a_pOut. 0x8B hands the character to the sender and 0x8C
// gives it back; otherwise a character that slot 81 says is not under AI
// passes the hit to its behaviour, and the others flinch, take the
// knockback (slot 98) and lose health.
void ANTCharEntity::Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    switch (a_iId) {
    case 0x8B:
        if (Unk7F080484()) {
            m_pAnimD0->KillAllAnimations();
            m_oComponents.GetMotor()->Unk37(0);
            Unk7F07FC00(1, reinterpret_cast<TObject *>(SenderEntity(a_pUnk)));
            Unk7F084810(2, -1.0f);
            return;
        }
        break;
    case 0x8C:
        Unk7F07FC00(0, TNULL);
        return;
    }
    if (!Unk7F080388()) {
        m_oComponents.m_pBehaviour->Unk7F1B88AC((TObject *)a_pUnk, a_iId, *a_pOut);
        return;
    }
    if (Unk7F07EA70() == 1)
        return;
    if (!(m_fUnk178 > 0.0f) && (Unk7F077700(a_iId) == 1 || Unk7F077714(a_iId) == 1) && !Unk7F084688() &&
        Unk7F084624() != 0x85 && Unk7F084624() != 0x86 && (!Unk7F08045C() || Unk7F077728(a_iId) == 0)) {
        Unk7F07FAF0();
        TVector4 vDir = *a_pOut - GetTranslation();
        vDir.NormaliseXZ();
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FC0, Unk7F0847A8(), vDir, TTRUE);
        TUnk80195D48::ms_pSingleton->Unk7F1D9870(this);
        if (a_pOut != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC4 != 0)
                    Unk7F07DD00(SenderEntity(a_pUnk)->m_iUnkC4, &(GetTranslation() - *a_pOut));
            } else {
                Unk7F07DD00(Unk7F077050(a_iId), &(GetTranslation() - *a_pOut));
            }
        } else if (SenderEntity(a_pUnk) != TNULL) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC4 != 0)
                    Unk7F07DD00(SenderEntity(a_pUnk)->m_iUnkC4, &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            } else {
                Unk7F07DD00(Unk7F077050(a_iId), &(GetTranslation() - SenderEntity(a_pUnk)->GetTranslation()));
            }
        }
        Unk7F084798((TINT)a_pUnk, a_iId, (TINT)a_pOut);
        TINT iDamage = 0;
        if (!Unk7F0803B0()) {
            if (a_iId == 0x69) {
                if (SenderEntity(a_pUnk)->m_iUnkC8 > 0)
                    iDamage = -SenderEntity(a_pUnk)->m_iUnkC8;
            } else {
                iDamage = -Unk7F0768D4(a_iId);
            }
        }
        switch (Unk7F077784(a_iId)) {
        case 1:
            Unk7F07DA44(iDamage);
            break;
        case 2:
            if (IsA(&APlayerEntity::ms_oClass))
                static_cast<APlayerEntity *>(this)->Unk7F0A0190(iDamage);
            break;
        case 0:
            break;
        }
    } else if (Unk7F08045C() == 1 && (Unk7F077700(a_iId) == 1 || Unk7F077714(a_iId) == 1) &&
               IsA(&APlayerEntity::ms_oClass)) {
        APlayerEntity *pPlayer = static_cast<APlayerEntity *>(this);
        if (!pPlayer->HasUnk2F4()) {
            TINT iDamage = a_iId == 0x69 ? -SenderEntity(a_pUnk)->m_iUnkC8 : -Unk7F0768D4(a_iId);
            pPlayer->Unk7F0A0190((TINT)(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk88 * (TFLOAT)iDamage));
        }
    }
    if (Unk7F084624() == 0x85 && a_iId == 0x68) {
        Unk7F084810(0x86, -1.0f);
        Unk7F084810(2, -1.0f);
        Unk7F07DA44(-Unk7F0768D4(0x68));
    }
}

void ANTCharEntity::Unk7F07F624()
{
    m_oListener210.Disconnect();
    m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F07B314, 0);
}

void ANTCharEntity::Unk7F07CB10(TFLOAT a_fScale)
{
    TFLOAT fCurrent = m_fUnk240;
    if (a_fScale != fCurrent) {
        TBOOL bGrow = a_fScale > fCurrent;
        m_fUnk238 = fCurrent;
        m_fUnk260 = 0.0f;
        m_fUnk23C = a_fScale;
        if (bGrow) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                m_pUnk20->m_vUnk20 = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                ANTWorldEntity::Unk7F082B04(vScaled);
            }
            Unk7F0827A0();
        }
    }
}

void ANTCharEntity::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    if (m_fUnk240 != m_fUnk23C) {
        m_fUnk260 += a_fDeltaTime;
        if (!(m_fUnk260 < 1.0f))
            m_fUnk240 = m_fUnk23C;
        else
            m_fUnk240 = m_fUnk240 - (m_fUnk238 - m_fUnk23C) * a_fDeltaTime;
        if (!(m_fUnk23C >= m_fUnk238)) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                m_pUnk20->m_vUnk20 = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                ANTWorldEntity::Unk7F082B04(vScaled);
            }
            Unk7F0827A0();
        }
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    }
    if (Unk7F084674() != 0) {
        if (!(m_fUnk230 >= 0.0f)) {
            if (Unk7F07CC04() != 0) {
                Unk7F07CB10(1.0f);
                return;
            }
        }
        m_fUnk230 = m_fUnk230 - a_fDeltaTime;
    }
}

// Gives the character to the player (a_iMode 1: the AI components stop,
// the input component starts) or to the AI (0).
void ANTCharEntity::Unk7F07A5C4(TINT a_iMode)
{
    if (a_iMode != 0 && FindComponent<APlayerInputComponent>() == TNULL)
        return;
    if (a_iMode == 0 && FindComponent<AAISchedule>() == TNULL)
        return;
    if (a_iMode == 1) {
        FindComponent<AAISchedule>()->SetUnk10(0);
        FindComponent<AAIBehaviour>()->SetUnk10(0);
        FindComponent<AAINavigator>()->SetUnk10(0);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetUnk10(1);
    } else {
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        if (FindComponent<APlayerInputComponent>())
            FindComponent<APlayerInputComponent>()->SetUnk10(0);
        if (!Unk7F084688())
            Unk7F082720();
    }
    m_fUnk160 = 0.0f;
    m_iUnk284 = a_iMode;
    if (!Unk7F084688())
        Unk7F084810(2, -1.0f);
}

TINT ANTCharEntity::Unk7F07CC04()
{
    TVector4 vStart = m_vTranslation;
    TVector4 *pExtent = &m_vUnk250;
    TUnk8004FF50Deleter oFilter;
    vStart.y -= pExtent->y;
    return TUnk801958E8::ms_pSingleton->Unk7F062DA0(vStart, pExtent, m_pUnk20, &oFilter, 0, -0xB1, 0x27) == TNULL;
}

// The scripted sequence instructions (slot 5): 0 places the character, 2
// walks it to a position (through its actor component), 1 turns it.
TBOOL ANTCharEntity::Unk5(TINT a_iType, void *a_pInstruction)
{
    if (!Unk8())
        return TFALSE;
    switch (a_iType) {
    case 0: {
        ASSeq::PlaceInstruction *pPlace = (ASSeq::PlaceInstruction *)a_pInstruction;
        TVector4 vPos(pPlace->m_fX, pPlace->m_fY, pPlace->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        Unk7F083FF4(TMatrix44::IDENTITY);
        Unk7F084118(vPos);
        m_vUnk2D0 = vPos;
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
        TMatrix44 mTransform = Unk7F083F24();
        mTransform.Unk7F2932B8(pPlace->m_fYaw * 0.017453294f);
        Unk7F083FF4(mTransform);
        m_oComponents.m_pMotor->Unk25(Unk7F084050());
        m_iUnk30 = a_iType;
        break;
    }
    case 2: {
        ASSeq::WalkInstruction *pWalk = (ASSeq::WalkInstruction *)a_pInstruction;
        TVector4 vPos(pWalk->m_fX, pWalk->m_fY, pWalk->m_fZ, 1.0f);
        vPos.Multiply(-1.0f);
        vPos.x = -vPos.x;
        FindComponent<AActorComponent>()->Unk11(vPos.x, vPos.y, vPos.z, pWalk->m_iUnk18 == 1);
        m_iUnk30 = 1;
        break;
    }
    case 1: {
        ASSeq::TurnInstruction *pTurn = (ASSeq::TurnInstruction *)a_pInstruction;
        ((AActorComponent *)m_oComponents.m_pUnk14)->Unk12(pTurn->m_fAngle, pTurn->m_fTime);
        m_iUnk30 = 2;
        break;
    }
    default:
        return ANTWorldEntityAnimated::Unk5(a_iType, a_pInstruction);
    }
    return TTRUE;
}

void ANTCharEntity::Unk7F084794()
{
    if (Unk7F084624() == 6)
        Unk7F079918(1);
}

void ANTCharEntity::Unk7F07DA44(TINT a_iUnk)
{
    m_iUnk294 += a_iUnk;
    m_fUnk178 = 0.75f;
}

TVector4 ANTCharEntity::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (!(a_rcVec.y <= 0.0f)) {
        ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(a_pMotor->m_pUnk0C);
        TVector4 vDir = pOwner->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        return vDir;
    }
    return TVector4::VEC_ZERO;
}

TBOOL ANTCharEntity::Unk7F07DB44(TINT a_iUnk)
{
    m_fUnk2AC = a_iUnk == 1 ? m_fUnk2A8 : 0.0f;
    if (m_iUnk22C == 1 && a_iUnk == 0) {
        m_iUnk22C = a_iUnk;
        return 1;
    }
    m_iUnk22C = a_iUnk;
    return 0;
}

TBOOL ANTCharEntity::Unk7F07DB8C()
{
    if (m_pUnk2B8 != TNULL)
        return reinterpret_cast<ANTCharEntity *>(m_pUnk2B8)->Unk7F07DB8C();
    return 0;
}

TINT ANTCharEntity::Unk7F07EB70(TINT) { return -1; }

TBOOL ANTCharEntity::Unk7F07EB78(const TVector4 &a_rcStart, const TVector4 &a_rcGoal)
{
    TFLOAT fDx = a_rcGoal.x - a_rcStart.x;
    TFLOAT fDz = a_rcGoal.z - a_rcStart.z;
    TFLOAT fDistSq = fDx * fDx + fDz * fDz;
    if (fDistSq > 6.25f || !(fDistSq >= 0.09f))
        return 0;
    return TMath::Abs(a_rcStart.y - a_rcGoal.y) <= 1.7f;
}

TBOOL ANTCharEntity::Unk7F07EBF0(ANTWorldEntity *a_pOther)
{
    if (a_pOther->IsA(&APropTramp::ms_oClass) || a_pOther->IsA(&APropTrampPlatform::ms_oClass))
        return 0;
    return 1;
}

// Samples trail a_iIndex: when its timer runs out, the oldest node takes
// the current position and time and goes to the front, and the trail's
// direction becomes the weighted mean of the steps between the samples.
void ANTCharEntity::Unk7F07EC88(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    TUnkTrailState *pState = m_apUnk298[a_iIndex];
    pState->m_fTimer -= a_fDeltaTime;
    if (pState->m_fTimer > 0.0f)
        return;
    pState->m_fTimer = s_aTrailTimes[a_iIndex][0];
    TINT iCount = 0;
    TUnkTrailNode *pNode = static_cast<TUnkTrailNode *>(m_apUnk2A0[a_iIndex]->PopBack());
    pNode->m_vUnk10 = m_vTranslation;
    pNode->m_fUnk20 = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
    pNode->InsertAfter(&m_apUnk2A0[a_iIndex]->m_oRoot);
    T2SList<TUnkTrailNode>::Iterator it = m_apUnk2A0[a_iIndex]->Begin();
    T2SList<TUnkTrailNode>::Iterator itPrev = m_apUnk2A0[a_iIndex]->Begin();
    T2SList<TUnkTrailNode>::Iterator itEnd = m_apUnk2A0[a_iIndex]->End();
    it++;
    pState->m_vUnk10 = TVector4::VEC_ZERO;
    TFLOAT fWeight = 1.0f;
    while (it != itEnd) {
        TVector4 vStep;
        vStep = itPrev->m_vUnk10 - it->m_vUnk10;
        if (!(vStep.MagnitudeSq() <= 0.01f)) {
            pState->m_vUnk10.Add((itPrev->m_vUnk10 - it->m_vUnk10) * fWeight);
            fWeight -= s_aTrailTimes[a_iIndex][1];
            fWeight = TMath::Max(0.0f, fWeight);
            iCount++;
        }
        it++;
        itPrev++;
    }
    if (iCount != 0) {
        pState->m_vUnk10.Divide(iCount);
        if (!(pState->m_vUnk10.MagnitudeSqXZ() <= 0.01f)) {
            pState->m_vUnk20 = pState->m_vUnk10;
            pState->m_vUnk20.y = 0.0f;
        }
    }
}

// Slot 103: points the character along the offset to its target (0x270)
// and gives the motor a jump of type a_iType (the state at 0x280 when 0):
// the offset's direction scaled by the type's speed ratio, with the type's
// upward speed.
void ANTCharEntity::Unk7F07F1A4(TINT a_iType)
{
    TVector4 vJump = m_vUnk270;
    vJump.Normalise();
    TINT iType;
    if (a_iType != 0)
        iType = a_iType;
    else
        iType = m_iUnk280;
    switch (iType) {
    case 1:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk00 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00);
        vJump.y = 0.0f;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00, -15.0f);
        break;
    case 4:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk0C / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk0C);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk28;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk0C, -15.0f);
        break;
    case 5:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk10 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk10);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk2C;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk10, -15.0f);
        break;
    case 6:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk14 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk14);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk30;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk14, -15.0f);
        break;
    case 7:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk18 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk18);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk34;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk18, -15.0f);
        break;
    case 8:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk1C / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk1C);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk38;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk1C, -15.0f);
        break;
    case 9:
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk20 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk20);
        vJump.y = -TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk3C;
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk20, -15.0f);
        break;
    default:
        return;
    }
    TVector4 vFacing;
    vFacing.Set(m_vUnk270.AsVector3());
    vFacing.Negate3();
    vFacing.w = 1.0f;
    vFacing.NormaliseXZ();
    m_oComponents.m_pMotor->Unk25(vFacing);
    m_oComponents.m_pMotor->Unk43(0);
    m_oComponents.m_pMotor->Unk7F0BB174(0);
    m_oComponents.m_pMotor->Unk39(0);
}

// Slot 112: a_iOn 1 hands the character to a_pOther (0x2B4/0x2B8) and
// stops its schedule, behaviour, navigator and motor; 0 gives it back.
void ANTCharEntity::Unk7F07FC00(TINT a_iOn, TObject *a_pOther)
{
    if (!Unk7F080484())
        return;
    if (a_iOn == 1) {
        m_iUnk2B4 = a_iOn;
        m_pUnk2B8 = a_pOther;
        FindComponent<AAISchedule>()->SetUnk10(0);
        FindComponent<AAIBehaviour>()->SetUnk10(0);
        FindComponent<AAINavigator>()->SetUnk10(0);
        FindComponent<AMotorComponent>()->Unk19(10.0f);
        Unk7F082720();
    } else {
        m_iUnk2B4 = 0;
        m_pUnk2B8 = TNULL;
        FindComponent<AAISchedule>()->SetUnk10(1);
        FindComponent<AAIBehaviour>()->SetUnk10(1);
        FindComponent<AAINavigator>()->SetUnk10(1);
        FindComponent<AMotorComponent>()->Unk19(0.0f);
        Unk7F082720();
    }
}

void ANTCharEntity::Unk7F07F5BC(TINT a_iUnk)
{
    if (m_pUnk224 != (void *)a_iUnk) {
        if (Unk7F084614() != 0)
            TUnk80195D48::ms_pSingleton->Unk7F1D9818(this);
    }
    m_pUnk224 = (void *)a_iUnk;
}

TFLOAT ANTCharEntity::Unk7F07FA60()
{
    return Unk7F084640()->y * 3.0f;
}

TINT ANTCharEntity::Unk7F07DBD4(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget)
{
    if (a_iState >= 7 && a_iState <= 9) {
        if (Unk7F08046C() == 0)
            a_iState -= 3;
    }
    if (a_iState >= 4 && a_iState <= 6) {
        if (Unk7F080464() == 0)
            a_iState = 1;
    }
    if (a_iSet != 0) {
        m_iUnk280 = a_iState;
        if (a_pTarget != TNULL)
            m_vUnk270 = *a_pTarget - GetTranslation();
    }
    return a_iState;
}

// Slot 98: starts the move of state a_iState towards a_pTarget (flattened;
// the facing when it is zero): the jumps 1-3 give the motor their speed
// along it, the others go to slot 102.
void ANTCharEntity::Unk7F07DD00(TINT a_iState, const TVector4 *a_pTarget)
{
    if (!Unk7F0804B8())
        return;
    TVector4 vTarget = *a_pTarget;
    vTarget.y = 0.0f;
    if (vTarget.MagnitudeSq() == 0.0f)
        vTarget = Unk7F084050();
    TINT iState = Unk7F07DBD4(a_iState, 1, &vTarget);
    switch (iState) {
    case 1: {
        m_iUnk280 = iState;
        m_vUnk270 = vTarget;
        Unk7F07E24C();
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk00 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00);
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk00, -15.0f);
        m_oComponents.m_pMotor->Unk7F0BB174(0);
        break;
    }
    case 2: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk04 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk04);
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk04, -15.0f);
        m_oComponents.m_pMotor->Unk7F0BB154(vJump * 0.1f, 0.0f, -15.0f);
        m_oComponents.m_pMotor->Unk7F0BB174(0);
        Unk7F07E374(vJump);
        break;
    }
    case 3: {
        TVector4 vJump = vTarget;
        vJump.y = 0.0f;
        vJump.Normalise();
        vJump.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk14->m_fUnk08 / TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk08);
        m_oComponents.m_pMotor->Unk7F0BB154(vJump, TUnk8019599C::ms_pSingleton->m_pUnk18->m_fUnk08, -15.0f);
        m_oComponents.m_pMotor->Unk7F0BB154(vJump * 0.1f, 0.0f, -15.0f);
        TVector4 vFacing;
        vFacing = vJump;
        vFacing.Negate3();
        vFacing.NormaliseXZ();
        m_oComponents.m_pMotor->Unk25(vFacing);
        m_oComponents.m_pMotor->Unk7F0BB174(0);
        Unk7F07E49C(vJump);
        break;
    }
    case 4:
        Unk7F07E5C4(4, vTarget);
        break;
    case 5:
        Unk7F07E5C4(5, vTarget);
        break;
    case 6:
        Unk7F07E5C4(6, vTarget);
        break;
    case 7:
        Unk7F07E5C4(7, vTarget);
        break;
    case 8:
        Unk7F07E5C4(8, vTarget);
        break;
    case 9:
        Unk7F07E5C4(9, vTarget);
        break;
    }
}

void ANTCharEntity::Unk7F07E24C()
{
    if (Unk7F080388() == 1) {
        Unk7F084810(3, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(4);
}

void ANTCharEntity::Unk7F07E374(const TVector4 &a_rcDirection)
{
    if (Unk7F080388() == 1) {
        Unk7F084810(0x81, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(5);
}

void ANTCharEntity::Unk7F07E49C(const TVector4 &a_rcDirection)
{
    if (Unk7F080388() == 1) {
        Unk7F084810(0xB, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(6);
}

void ANTCharEntity::Unk7F07E5C4(TINT a_iState, const TVector4 &a_rcTarget)
{
    m_iUnk280 = a_iState;
    m_vUnk270 = a_rcTarget;
    if (Unk7F080388() == 1) {
        switch (a_iState) {
        case 4:
        case 7:
            Unk7F084810(0xC, -1.0f);
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            Unk7F084810(0xD, -1.0f);
            break;
        }
    } else {
        switch (a_iState) {
        case 4:
        case 7:
            FindComponent<AAISchedule>()->Unk7F1C1548(9);
            break;
        case 5:
        case 8:
            FindComponent<AAISchedule>()->Unk7F1C1548(0xA);
            break;
        case 6:
        case 9:
            FindComponent<AAISchedule>()->Unk7F1C1548(0xB);
            break;
        }
    }
}

TFLOAT ANTCharEntity::Unk7F07E8F8()
{
    TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
    TVector4 vPosition = GetTranslation();
    TVector4 vDelta = vPosition - vCamera;
    return vDelta.Magnitude();
}

TVector4 ANTCharEntity::Unk7F07E9D4()
{
    return GetTranslation() - TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
}

TBOOL ANTCharEntity::Unk7F07EA70()
{
    if (Unk7F084624() == 3 || Unk7F084624() == 0x81 || Unk7F084624() == 0xB || Unk7F084624() == 0xC
        || Unk7F084624() == 0xD)
        return 1;
    return m_oComponents.m_pMotor->Unk31() > 0.0f;
}

TFLOAT ANTCharEntity::Unk7F07FAA4() { return 8.0f; }
TFLOAT ANTCharEntity::Unk7F07FAB0() { return 16.0f; }

TBOOL ANTCharEntity::Unk7F07FABC()
{
    return m_oComponents.m_pNavigator->GetNumWaypointsLeft() <= 1;
}

// By value: the call's result is built straight into the parameter.
static inline void SetModelScale(AModelInstance *a_pModel, TVector4 a_vScale) { a_pModel->m_vUnk50 = a_vScale; }

void ANTCharEntity::Unk7F07FAF0()
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        SetModelScale(oModel, Unk7F080504());
    }
    m_fUnk2C8 = 0.2f;
}

void ANTCharEntity::Unk7F080240()
{
    Unk7F084118(m_vUnk2D0);
    m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
}

void ANTCharEntity::Unk7F082814(TBOOL a_bOn)
{
    ANTWorldEntity::Unk7F082814(a_bOn);
    TBOOL bFlag;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        if (!(oModel->m_uiUnk14 & 8))
            bFlag = 0;
        else
            bFlag = 1;
    }
    if (bFlag) {
        if (a_bOn != 0)
            TUnk80195D88::ms_pSingleton->Unk7F1F85B4(this, Unk7F07FA60());
        else
            TUnk80195D88::ms_pSingleton->Unk7F1F8718(this);
    }
}

void ANTCharEntity::Unk7F07F678(TINT a_iUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        AModelInstance *pModel = oModel;
        if (a_iUnk != 0)
            pModel->m_uiUnk14 |= 8;
        else
            pModel->m_uiUnk14 &= ~8;
    }
    if (m_ucUnkB8 & 0x10) {
        if (a_iUnk != 0)
            TUnk80195D88::ms_pSingleton->Unk7F1F85B4(this, Unk7F07FA60());
        else
            TUnk80195D88::ms_pSingleton->Unk7F1F8718(this);
    }
}

void ANTCharEntity::Unk7F084724(TVector4 &a_rOut)
{
    if (m_iUnk2C0 == -1) {
        ANTWorldEntity::Unk7F084724(a_rOut);
    } else {
        Unk7F07F95C(a_rOut);
    }
}

void ANTCharEntity::Unk7F07F95C(TVector4 &a_rOut)
{
    TMatrix44 oMatrix;
    if (m_iUnk2C0 == -1) {
        Unk7F0840F0(a_rOut);
        return;
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk2C0, oMatrix);
    }
    a_rOut = oMatrix.GetTranslation();
}

void ANTCharEntity::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    Unk7F0827A0();
    m_vUnk250 = a_rcColour;
}

void ANTCharEntity::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != Unk7F084624()) {
        ANTWorldEntity::Unk7F084810(a_iState, a_fTime);
        TUnk7F074AB4 *pMotor = m_oComponents.m_pMotor;
        switch (a_iState) {
        case 0:
            pMotor->Unk13(m_fUnk158 * m_fUnk160 + m_fUnk158);
            break;
        case 1:
            pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            break;
        case 0x14:
            m_iUnk2B0 = 0;
            break;
        case 2:
        case 3:
        case 0xB:
        case 0xE:
        case 0x16:
        case 0x81:
            pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            break;
        case 0xC:
        case 0xD:
            pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            Unk7F07F1A4(0);
            break;
        case 0x17:
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F44, m_vTranslation, TVector4::VEC_NEGY, TTRUE);
            break;
        case 5:
        case 6:
        case 0x7A:
        case 0x7C:
        case 0x7D:
        case 0x7F:
        case 0x80:
        case 0x82:
        case 0x83:
        case 0xAB:
            pMotor->Unk26();
            pMotor->Unk13(0.0f);
            break;
        }
        Unk7F07C2F0(a_iState);
    }
}

void ANTCharEntity::Unk7F07BFF8(TFLOAT a_fDeltaTime)
{
    {
        TVector4 vDirection = m_oComponents.m_pMotor->Unk24();
        vDirection.NormaliseXZ();
        TVector4 vUnk;
        Unk7F07BE88(Unk7F084624(), vUnk);
        if (Unk7F082520(vDirection, m_fUnk234, a_fDeltaTime, Unk7F0804F8(), vUnk.x, vUnk.y, vUnk.z, vUnk.w) == 1)
            m_fUnk234 = 1.0f;
    }
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->Unk7F05BD54(m_vTranslation, Unk7F084050());
}

// The animation of a move (a_iMove 20, 22 or 23): one set unless the motor's
// slot 11 is below lbl_801959C0, another then; none for other moves.
TPString8 ANTCharEntity::Unk7F07C1C8(TINT a_iMove)
{
    if (!(m_oComponents.m_pMotor->Unk11() < lbl_801959C0)) {
        switch (a_iMove) {
        case 20:
            return lbl_801970EC;
        case 22:
            return lbl_801970CC;
        case 23:
            return lbl_801970D8;
        }
    } else {
        switch (a_iMove) {
        case 20:
            return lbl_801970F4;
        case 22:
            return lbl_801970D4;
        case 23:
            return lbl_801970E0;
        }
    }
    return TPString8();
}

// Plays the animation of a state (slot 133) unless it already plays.
void ANTCharEntity::Unk7F07C2F0(TINT a_iState)
{
    switch (a_iState) {
    case 20:
        if (!m_pAnimD0->Unk7F020E64(Unk7F07C1C8(20)))
            m_pAnimD0->PlayAnimation(Unk7F07C1C8(a_iState));
        break;
    case 22:
        if (!m_pAnimD0->Unk7F020E64(Unk7F07C1C8(22))) {
            m_pAnimD0->PlayAnimation(Unk7F07C1C8(a_iState));
            AAnimatableObject *pAnim = m_pAnimD0;
            TUnk7F02496C *pRef = pAnim->m_oUnk18.FindAnimationRef(Unk7F07C1C8(a_iState));
            if (pRef)
                pRef->Unk7F0246C8(1.3f);
        }
        break;
    case 23:
        if (!m_pAnimD0->Unk7F020E64(Unk7F07C1C8(23))) {
            m_pAnimD0->PlayAnimation(Unk7F07C1C8(a_iState));
            TUnk7F02496C *pRef = m_pAnimD0->m_oUnk18.Unk7F024BC8();
            if (pRef) {
                pRef->Unk7F024750(1.0f);
                pRef->m_pSkeleton->UpdateState();
            }
        }
        break;
    case 3:
        if (!m_pAnimD0->Unk7F020E64(lbl_801971D8)) {
            m_pAnimD0->PlayAnimation(lbl_801971D8);
            Unk7F08462C(m_pAnimD0->Unk7F020F98(lbl_801971D8));
        }
        break;
    case 1:
        if (!m_pAnimD0->Unk7F020E64(lbl_801971EC))
            m_pAnimD0->PlayAnimation(lbl_801971EC);
        break;
    case 14:
        if (!m_pAnimD0->Unk7F020E64(lbl_80196FF0))
            m_pAnimD0->PlayAnimation(lbl_80196FF0);
        break;
    case 0:
        if (!m_pAnimD0->Unk7F020E64(lbl_801972C4))
            m_pAnimD0->PlayAnimation(lbl_801972C4);
        break;
    case 11:
        if (!m_pAnimD0->Unk7F020E64(s_strANTCharEntityKnockDown.m_oString) && m_pAnimD0->Unk7F020C54(s_strANTCharEntityKnockDown.m_oString) == TTRUE)
            m_pAnimD0->PlayAnimation(s_strANTCharEntityKnockDown.m_oString);
        break;
    case 12:
    case 0x81:
        if (!m_pAnimD0->Unk7F020E64(lbl_80197104))
            m_pAnimD0->PlayAnimation(lbl_80197104);
        break;
    case 13:
        switch (m_iUnk280) {
        case 5:
        case 6:
            if (!m_pAnimD0->Unk7F020E64(lbl_80197104))
                m_pAnimD0->PlayAnimation(lbl_80197104);
            break;
        case 8:
        case 9:
            if (!m_pAnimD0->Unk7F020E64(lbl_80197108))
                m_pAnimD0->PlayAnimation(lbl_80197108);
            break;
        }
        break;
    case 2:
    case 5:
        if (!m_pAnimD0->Unk7F020E64(lbl_801970A8)) {
            m_pAnimD0->PlayAnimation(lbl_801970A8);
            m_pAnimD0->Unk7F020DF4(lbl_801972C4);
            m_pAnimD0->Unk7F020DF4(lbl_801971EC);
        }
        break;
    }
}

void ANTCharEntity::Unk7F07C86C(TFLOAT)
{
    TUnk7F074AB4 *pMotor = m_oComponents.m_pMotor;
    switch (Unk7F084624()) {
    case 1:
    case 14: {
        TPString8 strAnim;
        if (Unk7F084624() == 1)
            strAnim = lbl_801971EC;
        else
            strAnim = lbl_80196FF0;
        if (m_pAnimD0->Unk7F020E64(strAnim) != 0) {
            TFLOAT fRatio = pMotor->Unk11() / pMotor->Unk12();
            TFLOAT fSpeed = TMath::Max(fRatio, lbl_801959C4);
            m_pAnimD0->Unk7F021050(strAnim, fSpeed);
        } else {
            m_pAnimD0->PlayAnimation(strAnim);
        }
        return;
    }
    case 0:
        if (m_pAnimD0->Unk7F020E64(lbl_801972C4) != 0) {
            TFLOAT fRatio = pMotor->Unk11() / pMotor->Unk12();
            TFLOAT fSpeed = TMath::Max(fRatio, lbl_801959C8);
            m_pAnimD0->Unk7F021050(lbl_801972C4, fSpeed);
            return;
        }
        m_pAnimD0->PlayAnimation(lbl_801972C4);
        return;
    case 2:
        TBOOL bPlaying = m_pAnimD0->m_oUnk18.Unk7F024BC8() != TNULL;
        if (bPlaying == 0)
            m_pAnimD0->PlayAnimation(lbl_801970A8);
        break;
    }
}

// Slot 126's four values per state (the last four arguments of
// fn_7F082520 in slot 144). A plain struct: the original's table has no
// constructor loop, and its dynamic initialiser clears each entry first.
struct TUnkStateParams {
    TFLOAT x, y, z, w;
};

void ANTCharEntity::Unk7F07BE88(TINT a_iState, TVector4 &a_rOut)
{
    static const TFLOAT s_fScale = lbl_801984C8 * 4.0f;
    static TUnkStateParams s_aParams[3] = {
        { lbl_801984D0, 0.1f, 18.0f, 18.0f },
        { s_fScale, 0.1f, 18.0f, 18.0f },
        { lbl_801984C8, 0.1f, 21.0f, 19.0f },
    };
    switch (a_iState) {
    case 0x84:
        a_rOut = *(const TVector4 *)&s_aParams[1];
        break;
    case 0x10:
        a_rOut = *(const TVector4 *)&s_aParams[2];
        break;
    default:
        a_rOut = *(const TVector4 *)&s_aParams[0];
        break;
    }
}

// An animation event record: its name is the pooled string at 0x8.
struct TUnkBreakpointEvent {
    TUINT8 m_aUnk00[8];
    TPString8 m_strName;
};

void ANTCharEntity::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    TINT iState = Unk7F084624();
    if (iState != 0x14) {
        if (iState == 0x17) {
            const TPString8 &rName = static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName;
            if (rName == lbl_801970E0 || rName == lbl_801970DC) {
                Unk7F079918(1);
                TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
                if (pAnim != TNULL) {
                    pAnim->Unk7F024750(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else if (rName == lbl_801970D8) {
                Unk7F084810(1, -1.0f);
                TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
                if (pAnim != TNULL) {
                    pAnim->Unk7F024750(1.0f);
                    pAnim->m_pSkeleton->UpdateState();
                }
            } else {
                Unk7F084810(2, -1.0f);
            }
        }
    } else {
        if (lbl_801970EC == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName ||
            lbl_801970F4 == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName ||
            lbl_801970F0 == static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName)
            Unk7F084810(0x16, -1.0f);
    }
    TPooledString8 *pName = static_cast<TUnkBreakpointEvent *>(a_pEntry)->m_strName.GetPtr();
    if (pName == s_strANTCharEntityKnockDown.m_oString.GetPtr()) {
        reinterpret_cast<AAnimatableObject *>(a_pBreakpoint)->PlayAnimation(s_strANTCharEntityRestart.m_oString);
        return;
    }
    if (pName == s_strANTCharEntityRestart.m_oString.GetPtr()) {
        if (m_oComponents.m_pUnk14->m_iUnk10 == 0) {
            m_oComponents.m_pMotor->Unk43(1);
            m_oComponents.m_pMotor->Unk7F0BB174(1);
            m_oComponents.m_pMotor->Unk26();
            Unk7F084810(2, -1.0f);
            Unk7F07A5C4(Unk7F080388());
        }
    } else {
        if (pName == lbl_80197104.GetPtr()) {
            m_oComponents.m_pMotor->Unk43(1);
            m_oComponents.m_pMotor->Unk7F0BB174(1);
            Unk7F079918(1);
            return;
        }
        if (pName == lbl_801971D8.GetPtr()) {
            m_oComponents.m_pMotor->Unk7F0BB174(1);
            m_oComponents.m_pMotor->Unk43(1);
            Unk7F079918(1);
        }
    }
}

// Slot 6, as ACrocker's and ACalamitous's: a scripted sequence takes
// (a_iUnk1 != 0) or gives back control. It first drops the attachments and
// particle effects, as ANTWorldEntityAnimated's does.
TBOOL ANTCharEntity::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_pEntity = TNULL;
        m_aAttachments[i].m_iBone = -1;
    }
    m_iNumAttachments = 0;
    for (TINT j = 0; j < 5; j++) {
        if (m_aParticles[j].m_pSystem)
            m_aParticles[j].m_pSystem->Unk7F22CF78();
        m_aParticles[j].m_pSystem = TNULL;
        m_aParticles[j].m_iBone = -1;
    }
    m_iNumParticles = 0;
    if (a_iUnk1 != 0) {
        if (FindComponent<AActorComponent>()->m_iUnk10 == 0) {
            m_pUnk2C = ASSeqController::ms_pSingleton->Unk7F23BF28();
            if (Unk7F084614())
                m_ucUnkB8 |= 8;
            else
                m_ucUnkB8 &= ~8;
            Unk7F084810(5, -1.0f);
            m_pUnk2C->m_oUnk10 = Unk7F083F24();
            m_pUnk2C->m_iUnk54 = m_iUnk24;
            m_iUnk24 = 0x240;
            Unk7F08461C(1);
            m_iUnk30 = 0;
            TINT i = 0;
            T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
            for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
                m_pUnk2C->m_oUnk50.SetBit(i, it->m_iUnk10);
                it->SetUnk10(0);
                i++;
            }
            FindComponent<AGndMotorComponent>()->SetUnk10(1);
            FindComponent<AActorComponent>()->SetUnk10(1);
            return TTRUE;
        }
    } else if (FindComponent<AActorComponent>()->m_iUnk10 != 0) {
        m_iUnk30 = 0;
        TINT i = 0;
        T2SList<ANTEntityComponent>::Iterator end = &m_oComponentList.m_oRoot;
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next(); it != end; it++) {
            it->SetUnk10(m_pUnk2C->m_oUnk50.IsBitSet(i));
            i++;
        }
        if (!ASSeqController::ms_pSingleton->Unk7F23B050(a_iUnk3, 0)) {
            Unk7F083FF4(m_pUnk2C->m_oUnk10);
            TVector4 vDirection = m_pUnk2C->m_oUnk10.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            Unk7F085164(vDirection);
            m_oComponents.m_pMotor->Unk25(vDirection);
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05BD54(m_vTranslation, Unk7F084050());
        }
        m_pAnimD0->KillAllAnimations();
        Unk7F084810(2, -1.0f);
        FindComponent<AActorComponent>()->SetUnk10(0);
        m_oComponents.GetNavigator()->Unk7F1BCC7C(1);
        Unk7F08461C(TestUnkB8(8));
        m_iUnk24 = m_pUnk2C->m_iUnk54;
        ASSeqController::ms_pSingleton->Unk7F23BF64(m_pUnk2C);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ANTCharEntity::Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk)
{
    TINT iValue;
    switch (m_iUnk30) {
    case 1:
        iValue = *(TINT *)((TUINT8 *)m_oComponents.m_pUnk14 + 0x44);
        if (iValue == 0) {
            m_iUnk30 = iValue;
            return TTRUE;
        }
        break;
    case 2:
        iValue = *(TINT *)((TUINT8 *)m_oComponents.m_pUnk14 + 0x18);
        if (iValue == 0) {
            m_iUnk30 = iValue;
            return TTRUE;
        }
        break;
    default:
        return ANTWorldEntityAnimated::Unk7(a_iMode, a_pInstance, a_fUnk);
    }
    return TFALSE;
}

void ANTCharEntity::Unk7F07D8B4(TFLOAT a_fDeltaTime)
{
    TFLOAT fTimer = m_fUnk290;
    if (fTimer < 0.0f || (m_fUnk290 = fTimer - a_fDeltaTime, !(m_fUnk290 >= 0.0f))) {
        m_fUnk290 = m_fUnk290 + 0.01f;
        if (m_iUnk294 > 0) {
            if (m_iUnk294 >= (TINT)Unk7F0804D0()) {
                m_iUnk180 += (TINT)Unk7F0804D0();
                m_iUnk294 -= (TINT)Unk7F0804D0();
            } else {
                m_iUnk180 += m_iUnk294;
                m_iUnk294 = 0;
            }
        } else if (m_iUnk294 < 0) {
            if (m_iUnk294 > -(TINT)Unk7F0804D0()) {
                m_iUnk180 += m_iUnk294;
                m_iUnk294 = 0;
            } else {
                m_iUnk180 -= (TINT)Unk7F0804D0();
                m_iUnk294 += (TINT)Unk7F0804D0();
            }
        }
    }
    if (m_iUnk180 < 0)
        m_iUnk180 = 0;
    if (m_iUnk180 > m_iUnk17C)
        m_iUnk180 = m_iUnk17C;
}

void ANTCharEntity::Unk7F07F010(TINT a_iIndex, TINT a_iOn)
{
    if (m_apUnk298[a_iIndex] == TNULL && a_iOn != 0) {
        TUINT8 *pState = new TUINT8[0x30];
        TUtil::MemClear(pState, 0x30);
        m_apUnk298[a_iIndex] = (TUnkTrailState *)pState;
        m_apUnk2A0[a_iIndex] = new T2SList<TUnkTrailNode>;
        for (TINT i = 0; i < 0x14; i++) {
            TUnkTrailNode *pNode = new TUnkTrailNode;
            pNode->m_vUnk10 = m_vTranslation;
            pNode->m_fUnk20 = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
            m_apUnk2A0[a_iIndex]->PushBack(pNode);
        }
        m_apUnk298[a_iIndex]->m_iOn = 1;
        return;
    }
    TUnkTrailState *pState = m_apUnk298[a_iIndex];
    if (pState != TNULL && pState->m_iOn != 0 && a_iOn == 0) {
        T2SList<TUnkTrailNode> *pList = m_apUnk2A0[a_iIndex];
        pList->DeleteAll();
        if (m_apUnk2A0[a_iIndex] != TNULL)
            delete m_apUnk2A0[a_iIndex];
        m_apUnk2A0[a_iIndex] = TNULL;
        delete (TUINT8 *)m_apUnk298[a_iIndex];
        m_apUnk298[a_iIndex] = TNULL;
    }
}
