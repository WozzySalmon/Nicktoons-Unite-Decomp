// Unit 0x7F1FE320-0x7F200984: the rat-catching mini-game's helpers and
// ADPL1RatCatchingState.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/TUnk7F1FE320.h"
#include "game/TUnk7F1FD720.h"
#include "game/TUnk8019565C.h"
#include "game/ARandom.h"
#include "game/TUnk7F1FE5D0.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk7F1FFB9C.h"
#include "game/TUnk80195670.h"
#include "game/TUnk80195958.h"
#include "game/TUnk801959B8.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk800B82B4.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195D08.h"
#include "game/ANTWorldEntity.h"
#include "game/ASoundManager.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"
#include "toshi/TRandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"
#include "game/AActorBoxGhost.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/T2SList.h"

// Data of the earlier source files of this unit. Those files are still the
// original's code, so their constants and vtables are named by address.

TINT Unk7F1C5084(void *a_p) __asm__("fn_7F1C5084");
void Unk7F0124B0(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("fn_7F0124B0");

TDEFINE_CLASS(ADPL1RatCatchingState, AMiniGameState, 0, 4);

TUnk7F1FE320::TUnk7F1FE320()
{
    // Not decompiled yet: the original is 0x64 bytes.
}

TUnk7F1FD720 *TUnk7F1FE320::Unk7F1FE384(void *a_pPlayer)
{
    // Not decompiled yet: the original is 0x120 bytes.
}

void TUnk7F1FE320::Unk7F1FE4A4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDC24(a_fUnk);
    }
}

void TUnk7F1FE320::Unk7F1FE500()
{
    for (TINT i = 0; i < 10; i++) {
        TUnk7F1FD720 *pRat = &m_aRat[i];
        if (pRat->m_iUnk10 != 0)
            pRat->Unk7F1FDEA4(0);
    }
}

TUnk7F1FE320::~TUnk7F1FE320()
{
    // Not decompiled yet: the original is 0x80 bytes.
}

TUnk7F1FE5D0::TUnk7F1FE5D0()
{
    // Not decompiled yet: the original is 0x1F4 bytes.
}

void TUnk7F1FE5D0::Unk7F1FE7C4(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0xE0 bytes.
}

void TUnk7F1FE5D0::Unk7F1FE8A4(const TVector4 &a_rPosition, const TPooledString8 *a_pName1, TINT a_iUnk2,
                                TINT a_iUnk3, const TPooledString8 *a_pUnk4, const TPooledString8 *a_pName2,
                                TINT a_iUnk6, const TVector4 *a_pDirection, TFLOAT a_fUnk)
{
    // Not decompiled yet: the original is 0x50C bytes.
}

void TUnk7F1FE5D0::Unk7F1FEDB0(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x1D4 bytes.
}

void TUnk7F1FE5D0::Unk7F1FEF84()
{
    // Not decompiled yet: the original is 0x48 bytes.
}

TBOOL TUnk7F1FE5D0::Unk7F1FEFCC() const
{
    return m_ref10 == TNULL && m_ref14 == TNULL && m_ref18 == TNULL;
}

void TUnk7F1FE5D0::Unk7F1FEFFC()
{
    // Not decompiled yet: the original is 0x114 bytes.
}

void TUnk7F1FE5D0::Unk7F1FF110(void *a_pUnk)
{
    m_pUnkB0 = static_cast<AParticle *>(a_pUnk);
}

void TUnk7F1FE5D0::Unk7F1FF118()
{
    // Not decompiled yet: the original is 0x1A4 bytes.
}

void TUnk7F1FE5D0::Unk7F1FF2BC()
{
    // Not decompiled yet: the original is 0x1CC bytes.
}

void TUnk7F1FE5D0::Unk7F1FF488()
{
    // Not decompiled yet: the original is 0x1A0 bytes.
}

void TUnk7F1FE5D0::Unk7F1FF628(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_oUnk30.m_vColour.w;
    if (f == 0.0f)
        return;
    if (m_pUnkB0 != TNULL) {
        TFLOAT fSpeed = a_fDeltaTime * m_fUnkA8;
        TFLOAT f2 = m_pUnkB0->m_fUnk5C + fSpeed;
        if (!(f2 >= 0.0f))
            f2 = 0.0f;
        m_pUnkB0->m_fUnk5C = f2;
        m_fUnkA8 = a_fDeltaTime * (m_fUnkAC * -10.0f) + m_fUnkA8;
    }
    f = f - a_fDeltaTime;
    if (!(f >= 0.0f))
        f = 0.0f;
    m_oUnk30.Unk7F1E9388( f);
}

void TUnk7F1FE5D0::Unk7F1FF6C8()
{
    // Not decompiled yet: the original is 0x1E0 bytes.
}

TUnk80195DB8::TUnk80195DB8()
{
    // Not decompiled yet: the original is 0x64 bytes.
}

TUnk80195DB8::~TUnk80195DB8()
{
    // Not decompiled yet: the original is 0x80 bytes.
}

TUnk7F1FE5D0 *TUnk80195DB8::Unk7F1FF90C(const TVector4 &a_rUnk1, const TPString8 &a_rUnk2,
                               const TPString8 &a_rUnk3, const TString8 &a_rUnk4,
                               const TString8 &a_rUnk5, TINT a_iUnk6,
                               const TVector4 &a_rUnk7, TINT a_iUnk8,
                               TFLOAT a_fUnk9)
{
    // Not decompiled yet: the original is 0x110 bytes. Its arguments are
    // the ones APropCrockerValve and AProjectilePopperMine pass; the swarm
    // job's draft read them differently.
    return TNULL;
}

void TUnk80195DB8::Unk7F1FFA1C(TFLOAT a_fDeltaTime)
{
    TUnk7F1FE5D0 *pRat = &m_aRat[0];
    TINT i = 8;
    do {
        if (pRat->Unk7F1FEFCC() == 0)
            pRat[0].Unk7F1FEDB0(a_fDeltaTime);
        pRat++;
    } while (--i != 0);
}

void TUnk80195DB8::Unk7F1FFA7C()
{
    TUnk7F1FE5D0 *pRat = &m_aRat[0];
    TINT i = 8;
    do {
        if (pRat->Unk7F1FEFCC() == 0)
            pRat[0].Unk7F1FEF84();
        pRat++;
    } while (--i != 0);
}

void TUnk80195DB8::Unk7F1FFACC()
{
    TUnk7F1FE5D0 *pRat = &m_aRat[0];
    TINT i = 8;
    do {
        if (pRat->Unk7F1FEFCC() == 0)
            pRat[0].Unk7F1FEFFC();
        pRat++;
    } while (--i != 0);
}

TUnk7F1FFB9C::TUnk7F1FFB9C()
{
    TUnk7F1FFB9C::ms_pSingleton = this;
    m_iUnk84 = 0;
    m_iUnk88 = -1;
    m_fUnk04 = 0.0f;
    m_fUnk08 = 0.0f;
    TINT iZero = 0;
    TUnk7F1FFB9CPair *pPair = &m_aPair0C[0];
    TINT i = 15;
    do {
        pPair->m_pTarget = TNULL;
        pPair->m_fTimer = 0.0f;
        pPair++;
    } while (--i != 0);
}

void TUnk7F1FFB9C::Unk7F1FFBE8(TINT a_iUnk)
{
    TINT iOne = 1, iZero = 0;
    TINT i = 15;
    TUnk7F1FFB9CPair *pPair = &m_aPair0C[0];
    do {
        AParticleEmitter *pObj = pPair->m_pTarget;
        if (pObj != TNULL) {
            pObj->m_pUnkC->m_iUnk84 = iOne;
            pPair->m_pTarget = TNULL;
            pPair->m_fTimer = 0.0f;
        }
        pPair++;
    } while (--i != 0);
    TUnk7F1FFB9C::ms_pSingleton = TNULL;
    if (a_iUnk & 1)
        TFree(this);
}

void TUnk7F1FFB9C::Unk7F1FFC58(TINT a_iType)
{
    m_iUnk88 = a_iType;
    m_fUnk08 = 0.0f;
    m_fUnk04 = 0.0f;
    if (a_iType <= 7) {
        if (a_iType >= 4) {
            m_iUnk84 = 1;
            return;
        }
    }
    m_iUnk84 = 0;
}

void TUnk7F1FFB9C::Unk7F1FFC94(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x134 bytes.
}

void TUnk7F1FFB9C::Unk7F1FFDC8()
{
    // Not decompiled yet: the original is 0xCC bytes.
}

void TUnk7F1FFB9C::Unk7F1FFE94()
{
    // Not decompiled yet: the original is 0x45C bytes.
}

void TUnk7F1FFB9C::Unk7F2002F0(const TVector4 &a_rPosition)
{
    // Not decompiled yet: the original is 0x17C bytes.
}

ADPL1RatCatchingState::ADPL1RatCatchingState() : AMiniGameState()
{
    m_iState5C = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk64 = ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "RatRoomDoor"));
    if (m_pUnk64 != TNULL)
        m_pUnk64->Unk7F08467C(TNULL, TNULL);
    m_pUnk68 = ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "OvershadowBoxDoor"));
    AActorBoxGhost *pBoxGhost = static_cast<AActorBoxGhost *>(ANTEntityManager::ms_pSingleton->Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), "BoxGhost")));
    if (pBoxGhost != TNULL)
        m_pUnk6C = pBoxGhost;
    TUnk80195D08::ms_pSingleton->m_iUnk14 = 0;
    TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
}

void ADPL1RatCatchingState::OnInsertion()
{
    // Not decompiled yet: the original is 0x6C bytes.
}

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}

TBOOL ADPL1RatCatchingState::Unk27(TFLOAT a_fDeltaTime)
{
    switch (m_iState5C) {
    case 0:
        TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01AEE8();
        if (Unk7F1C5084(TUnk80195D08::ms_pSingleton) > 9) {
            {
                PPropertyValue value(10);
                void *pVec = &m_vecUnk70;
                Unk7F0124B0(pVec, 0x80, 0xAF, &value);
            }
            ShowMessage((const TWCHAR *)&m_vecUnk70, TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58, 400);
            m_iState5C = 1;
            m_fTimer60 = 4.0f;
            if (m_pUnk68 != TNULL)
                m_pUnk68->Unk7F08467C(TNULL, TNULL);
        }
        return TTRUE;
    case 1:
        m_fTimer60 -= a_fDeltaTime;
        if (!(m_fTimer60 > 0.0f)) {
            if (m_pUnk6C != TNULL)
                m_pUnk6C->Unk7F19E254();
            TUnk80195958::ms_pSingleton->m_pUnk60->Unk7F01A8DC(0);
            TUnk80195D08::ms_pSingleton->m_iUnk14 = 0xB;
            TUnk80195D08::ms_pSingleton->Unk7F1C50C4();
            m_pOwnerState->RemoveChildState(this);
            return TFALSE;
        }
        return TTRUE;
    }
    return TTRUE;
}
