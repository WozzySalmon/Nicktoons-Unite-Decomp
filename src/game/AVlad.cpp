// Unit 0x7F0EE484-0x7F0F16A4 (was game/Unk7F0EE484.cpp): AVlad
// (include/game/AVlad.h), the vampire boss.

#include <new>
// The original's .rodata has this header's "[ERROR] ..." string and two ""
// strings between "bad_alloc" and this unit's own strings.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2SList.h"
#include "toshi/TStringManager.h"
#include "game/AVlad.h"
#include "game/AVladBehaviour.h"
#include "game/AVladSchedule.h"
#include "game/AShieldVlad.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/TUnk7F074AB4.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk80195718.h"
#include "game/TUnk7F069E78.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAIBehaviour.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F1F6A24.h"
#include "game/TUnk7F0EE51CStrings.h"
#include "game/TUnk80197CFC.h"

extern TQuaternion g_oIdentityQuat __asm__("lbl_8012EEC0");
// The three pooled strings built in this unit's static initialiser.
static TPString8Static s_strVladCapeLp("cape_lp");
static TPString8Static s_strVladFastMissileFire("FastMissileFire");
static TPString8Static s_strVladFastMissileStopFiring("FastMissileStopFiring");

// Helpers whose units are still the original's code. Their names are the
// addresses of the functions (no Toshi decomp names them).

TDEFINE_CLASS(AVlad, AEnemyBoss, 0x10000, 16);

AVlad::AVlad()
    : AEnemyBoss(TUnk7F0EE51CStrings::ms_strName), m_oVec480(&lbl_80197624, 4, 4),
      m_oUnk4B0(static_cast<ANTCharEntity *>(this))
{
    // Not decompiled yet: the original is 0x4A8 bytes.
}

AVlad::~AVlad()
{
    // Not decompiled yet: the original is 0x12C bytes.
}

void AVlad::Unk7F0EEAF0()
{
    // Not decompiled yet: the original is 0x230 bytes.
}

void AVlad::Unk7F0EF4A4(TINT a_iState)
{
    // Not decompiled yet: the original is 0x3CC bytes.
}

void AVlad::Unk7F0EF1FC()
{
    // Not decompiled yet: the original is 0x2A8 bytes.
}

void AVlad::Unk7F0EF8E8(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x12C bytes.
}

void AVlad::Unk7F0EFA14()
{
    // Not decompiled yet: the original is 0x6F8 bytes.
}

void AVlad::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // Not decompiled yet: the original is 0x2B8 bytes.
}

AVladBehaviour *AVlad::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladBehaviour *pBehaviour = (AVladBehaviour *)AVladBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AVlad::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AVladSchedule *pSchedule = (AVladSchedule *)AVladSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

ANTCharEntity *AVlad::Unk7F0F04B0()
{
    // Not decompiled yet: the original is 0x7C bytes.
    return TNULL;
}

void AVlad::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x9C bytes.
}

void AVlad::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x398 bytes.
}

void AVlad::Unk7F07C2F0(TINT a_iState)
{
    // Not decompiled yet: the original is 0x394 bytes.
}

void AVlad::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0xB8 bytes.
}

void AVlad::Unk7F084690()
{
    if (m_pShield410->Unk7F1ED4DC() != 0)
        m_pShield410->Unk7F1ECBF8();
}

void AVlad::Unk7F0F0EF8()
{
    // Not decompiled yet: the original is 0x1BC bytes.
}

void AVlad::Unk7F0F10B4()
{
    // Not decompiled yet: the original is 0x190 bytes.
}

void AVlad::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    AEnemyBoss::Unk7F083414(a_pUnk, a_iCount);
    if (m_pShield410 != TNULL) {
        if (m_pShield410->Unk7F1ED4DC() != 0)
            m_pShield410->Unk7F083C50();
    }
    m_oUnk4B0.Unk7F1EA844();
}

TFLOAT AVlad::Unk7F0F12F0()
{
    // Not decompiled yet: the original is 0xC0 bytes.
}

void AVlad::Unk7F0F12C0()
{
    TUnk7F1E939C *pHelper = &m_oUnk4B0;
    if (pHelper->m_iUnk3C != 0)
        pHelper->Unk7F1E9EB0();
}

TBOOL AVlad::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (a_iUnk1 != 0) {
        if (m_pShield410->Unk7F1ED4DC() != 0)
            m_pShield410->Unk7F1ECBF8();
    } else if (m_pShield410->Unk7F1ED4DC() == 0) {
        m_pShield410->Unk7F1ECAC4();
    }
    return ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

void AVlad::Unk7F0BFB04(TINT a_iUnk)
{
    static_cast<ANTWorldEntity *>(this)->Unk7F08461C(a_iUnk ^ 1);
    if (m_pShield410->Unk7F1ED4DC() != 0)
        m_pShield410->Unk7F1ECBF8();
    TUnk7F1E5D34 *pEffect = m_pUnk4AC;
    if (pEffect->m_iUnk18 != 0)
        pEffect->Unk7F1E6144();
    AEnemy::Unk7F0BFB04(a_iUnk);
}

void AVlad::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    AVladSchedule *pSchedule = static_cast<ANTWorldEntity *>(static_cast<ANTCharEntity *>(this))->FindComponent<AVladSchedule>();
    pSchedule->Unk7F1C1548(1);
}

void AVlad::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x4DC bytes.
}

TFLOAT AVlad::Unk7F0C3D00()
{
    TUnk7F0F5E48Object *p = g_pUnk80195B1C->m_pUnkC;
    if (m_iUnk42C >= p->m_iUnkCC)
        return 0.0f;
    return (TFLOAT)(p->m_iUnkCC - m_iUnk42C) / (TFLOAT)p->m_iUnkCC;
}

inline TINT AVlad::Unk145() { return 0x11; }
inline TINT AVlad::Unk7F0C0840() { return (m_iUnk498 ^ 8) == 0; }
