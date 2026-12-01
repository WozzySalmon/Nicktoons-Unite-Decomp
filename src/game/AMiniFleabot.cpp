// Unit 0x7F0FAB60-0x7F0FDE58: AMiniFleabot, the small flying fleabot that
// fires a homing missile and then dashes at its target. The code is in
// include/game/AMiniFleabot.h.

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TVector2.h"
#include "game/AMiniFleabot.h"
#include "game/AMiniFleabotBehaviour.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk7F16D5C4.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F1ACC00.h"
#include "game/TUnk7F1E6E18.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk80195B58.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C58.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectileFleabotBomb.h"
#include "game/AEntityHash.h"
#include "game/ARandom.h"
#include "game/AEnemyBehaviour.h"
#include "game/AAIWaypoint.h"
#include "game/AShield.h"
#include "game/APropInteractable.h"
#include "game/AIceCube.h"

extern TPString8 lbl_80197138;
extern TPString8 lbl_80196F48;
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TUnk7F1E6E18VTable lbl_8009C0A8 __asm__("lbl_8009C0A8");
extern TUnk7F1E6E18VTable lbl_800A06E0 __asm__("lbl_800A06E0");
extern TPooledString8 *lbl_80197220 __asm__("lbl_80197220");
extern TPooledString8 *lbl_80197244 __asm__("lbl_80197244");
extern const TFLOAT lbl_801984C8;
extern TINT lbl_80195B08 __asm__("lbl_80195B08");

TDEFINE_CLASS(AMiniFleabot, AEnemy, 0x10000, 16);

AMiniFleabot::AMiniFleabot()
    : AEnemy(lbl_80197138), m_iUnk400(0), m_iUnk404(0), m_iUnk408(0),
      m_iUnk40C(1), m_iUnk410(-1), m_iUnk414(-1), m_pUnk478(TNULL),
      m_fUnk470(0.0f), m_fUnk474(0.0f), m_fUnk484(0.0f), m_fUnk488(0.0f),
      m_fUnk48C(0.0f),
      // The effect's second argument is loaded as an integer, as in
      // AProjectileAirBlastGrenade and AProjectileFreezeRayCharged.
      m_oUnk490(), m_oUnk4B0(lbl_80196F48,
                             *(TINT *)&TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk04,
                             0.25f)
{
    // Not decompiled yet: the original is 0x598 bytes.
}

AMiniFleabot::~AMiniFleabot()
{
    // Not decompiled yet: the original is 0x14C bytes.
}

void AMiniFleabot::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x3F0 bytes.
}

void AMiniFleabot::Unk7F0FB6CC()
{
    // Not decompiled yet: the original is 0x344 bytes.
}

void AMiniFleabot::Unk7F0FBA10()
{
    // The original calls the projectile's virtual slot 7 through a vtable
    // at +8, as on an AProjectile; TUnk7F16D7CC has no vtable declared yet.
    // Not decompiled yet: the original is 0x60 bytes.
}

AMiniFleabotBehaviour *AMiniFleabot::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotBehaviour *pBehaviour =
        static_cast<AMiniFleabotBehaviour *>(AMiniFleabotBehaviour::ms_oClass.CreateObject());

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AMiniFleabot::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    AMiniFleabotSchedule *pSchedule =
        static_cast<AMiniFleabotSchedule *>(AMiniFleabotSchedule::ms_oClass.CreateObject());

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AMiniFleabot::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if ((TUINT32)(a_iUnk - 6) > 1 && (m_iUnk400 == 0 || a_iUnk == 0x11))
        AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

void AMiniFleabot::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    static TVector4 s_vUnk(lbl_801984C8, 0.5f, 3.5f, 9.0f);
    a_rOut = s_vUnk;
}

void AMiniFleabot::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x348 bytes.
}

void AMiniFleabot::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.m_pPtr == lbl_80197244)
        static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->Unk7F084810(2, -1.0f);
    AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

void AMiniFleabot::Unk7F07C2F0(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x3C0 bytes.
}

void AMiniFleabot::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x1AC bytes.
}

void AMiniFleabot::Unk7F0FC574()
{
    // Not decompiled yet: the original is 0x9DC bytes.
}

void AMiniFleabot::Unk7F084690()
{
    // Not decompiled yet: the original is 0x128 bytes.
}

void AMiniFleabot::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemy::Unk7F0BCCC0(a_iUnk);
    ((ANTWorldEntity *)this)->FindComponent<AMiniFleabotSchedule>()->Unk7F1C1548(0x13);
}

void AMiniFleabot::Unk7F0FD15C()
{
    // Not decompiled yet: the original is 0x4F4 bytes.
}

void AMiniFleabot::Unk7F0FD650(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x548 bytes.
}

void AMiniFleabot::Unk7F0FDB98()
{
    AModelInstance *pShock = m_oModelRefs[0].Get();
    if (pShock) {
        m_oModelRefs[0] = TNULL;
        lbl_801958A0->Unk7F05F410(pShock);
    }
    AModelInstance *pLight = m_oModelRefs[1].Get();
    if (pLight) {
        m_oModelRefs[1] = TNULL;
        lbl_801958A0->Unk7F05F410(pLight);
    }
}

// The original's remaining inline virtuals follow the static initialiser.
inline TINT AMiniFleabot::Unk7F08470C()
{
    TINT iResult = 0;
    if (m_iUnk400 == 0 && AEnemy::Unk7F08470C() != 0)
        iResult = 1;
    return iResult;
}
inline TINT AMiniFleabot::Unk145() { return 0x15; }
inline TBOOL AMiniFleabot::Unk7F080464() { return ((AEnemy *)this)->Unk7F0C0840() ^ 1; }
inline TBOOL AMiniFleabot::Unk7F08046C() { return ((AEnemy *)this)->Unk7F0C0840() ^ 1; }

