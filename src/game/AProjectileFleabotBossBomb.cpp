// Unit 0x7F1720E8-0x7F172DD0 (was game/Unk7F1720E8.cpp):
// AProjectileFleabotBossBomb (include/game/AProjectileFleabotBossBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/ASoundManager.h"
#include "game/AAnimatableObject.h"
#include "game/AProjectileFleabotBossBomb.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/APropPlatform.h"
#include "game/AShield.h"
#include "game/TUnk80195B1C.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/TUnk801958E8.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196FD4;
extern TPString8 lbl_80196FD8;
extern TPString8 lbl_80196FDC;
extern TPString8 lbl_80196FE8;
extern const TINT lbl_80198068;
extern const TFLOAT lbl_801984C8;

TDEFINE_CLASS(AProjectileFleabotBossBomb, AProjectile, 0x10000, 16);

AProjectileFleabotBossBomb::AProjectileFleabotBossBomb()
    : AProjectile(0x19), m_pUnk40(TNULL), m_pUnk44(TNULL), m_iUnk50(0), m_iUnk54(-1),
      m_fUnk58(-1.0f), m_oUnk60(this, 0xF48723FF, 3.0f), m_pUnk5C(TNULL)
{
    m_pUnk48[1] = TNULL;
    m_pUnk48[0] = TNULL;
}

AProjectileFleabotBossBomb::~AProjectileFleabotBossBomb()
{
}

void AProjectileFleabotBossBomb::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk58 = 0.0f;
    m_pUnk44 = (TUnk7F22CE90 *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FD4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        TUnk7F22CE88Obj *pObj = ((TUnk7F22CE88Obj *)m_pUnk44)->Unk7F22CE88Ex(lbl_80196FD4);
        for (TINT i = 0; i <= 1; i++) {
            m_pUnk48[i] = pObj->Unk7F233D80();
            if (m_pUnk48[i] == TNULL)
                continue;

            m_pUnk48[i]->m_vUnk10 = a_rUnk10;
            m_pUnk48[i]->m_fUnk5C = m_fUnk58;
            TFLOAT f = (TFLOAT)i * lbl_801984C8;
            TUINT32 uiFlags = m_pUnk48[i]->m_uiUnk68;
            if (uiFlags & 0x1) {
                m_pUnk48[i]->m_vUnk40.z = f;
            } else if (!(uiFlags & 0x4)) {
                TFLOAT fZero = 0.0f;
                m_pUnk48[i]->m_vUnk40.z = f;
                m_pUnk48[i]->m_vUnk40.y = fZero;
                m_pUnk48[i]->m_vUnk40.x = fZero;
            }
        }
    }

    if (AParticle *pParticle = m_pUnk48[0]) {
        TFLOAT f = lbl_801984C8;
        TUINT32 uiFlags = pParticle->m_uiUnk68;
        if (uiFlags & 0x1) {
            pParticle->m_vUnk40.z = f;
        } else if (!(uiFlags & 0x4)) {
            TFLOAT fZero = 0.0f;
            pParticle->m_vUnk40.z = f;
            pParticle->m_vUnk40.y = fZero;
            pParticle->m_vUnk40.x = fZero;
        }
    }
    if (AParticle *pParticle = m_pUnk48[1]) {
        TFLOAT f = -lbl_801984C8;
        TUINT32 uiFlags = pParticle->m_uiUnk68;
        if (uiFlags & 0x1) {
            pParticle->m_vUnk40.z = f;
        } else if (!(uiFlags & 0x4)) {
            TFLOAT fZero = 0.0f;
            pParticle->m_vUnk40.z = f;
            pParticle->m_vUnk40.y = fZero;
            pParticle->m_vUnk40.x = fZero;
        }
    }

    m_oUnk60.Unk7F1E1740();
}

void AProjectileFleabotBossBomb::Unk7F17247C(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iUnk50 = 0;
    m_pUnk5C = (TUnk7F22CF48Obj *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196FDC, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    m_fUnk58 = 1.0f;
    if (m_pUnk44)
        m_fUnk58 = ((TUnk7F22CE88Obj *)m_pUnk44)->Unk7F22CE88Ex(lbl_80196FD4)->m_pUnkC->m_pUnk4->m_fUnk68;

    for (TINT i = 0; i <= 1; i++) {
        if (m_pUnk48[i])
            m_pUnk48[i]->m_fUnk5C = m_fUnk58;
    }
}

void AProjectileFleabotBossBomb::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Unk7F1E187C();
    for (TINT i = 0; i <= 1; i++) {
        if (m_pUnk48[i]) {
            m_pUnk48[i]->Reset();
            m_pUnk48[i] = TNULL;
        }
    }
    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF78();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->Unk7F22CF48Ex(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Unk06();
    m_iUnk50 = 0;
    m_iUnk54 = -1;
    m_pUnk40 = TNULL;
}

void AProjectileFleabotBossBomb::Unk07()
{
    Unk06();
}

void AProjectileFleabotBossBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50 != 0) {
        TFLOAT fMax = 1.0f;
        m_fUnk58 = m_fUnk58 + a_fDeltaTime;
        if (m_pUnk44)
            fMax = ((TUnk7F22CE88Obj *)m_pUnk44)->Unk7F22CE88Ex(lbl_80196FD4)->m_pUnkC->m_pUnk4->m_fUnk68;
        if (!(fMax >= m_fUnk58))
            m_fUnk58 = fMax;

        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pUnk40->m_pAnimD0->GetModelInstance());
            oModel->Unk7F05C25C(m_iUnk54, oMatrix);
        }
        m_vUnk10 = oMatrix.GetTranslation();
        for (TINT i = 0; i <= 1; i++) {
            if (m_pUnk48[i]) {
                m_pUnk48[i]->m_vUnk10 = m_vUnk10;
                m_pUnk48[i]->m_fUnk5C = m_fUnk58;
            }
        }
        Unk7F16C540();
    } else {
        m_vUnk20.y = m_vUnk20.y + a_fDeltaTime * 13.0f;
        TVector4 vStart(m_vUnk10);
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk48[0])
            m_pUnk48[0]->m_vUnk10 = m_vUnk10;
        if (m_pUnk48[1])
            m_pUnk48[1]->m_vUnk10 = m_vUnk10;
        if (m_pUnk5C)
            m_pUnk5C->m_vUnk20 = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        TVector4 vSound = vStart;
        TUnk7F0649List oList;
        TUnk7F0649Hit aHits[256];
        oList.m_pUnk0 = (TUnk7F0649Node *)m_iUnk50;
        for (TINT i = 0; i < 256; i++) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }

        ANTWorldEntity *pResult = (ANTWorldEntity *)TUnk801958E8::ms_pSingleton->Unk7F063540(
            vStart, vDirection, fDistance, &oList, (TINT)m_pUnk40->m_pUnk20, 0, 0, -0x93, lbl_80198068);
        if (pResult == TNULL) {
            if (m_oUnk60.m_pUnk8)
                m_oUnk60.Unk7F1E18F0();
            return;
        }

        TVector4 vScaled;
        vScaled.Multiply(vDirection, fDistance);
        vSound = vStart + vScaled;
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, *(const TVector3 *)&vSound, -1.0f);

        ANTWorldEntity *pHitEntity = static_cast<ANTWorldEntity *>(pResult->m_pUnk34);
        if (pHitEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(pHitEntity);
            if (pEntity->Unk7F0803B8() == 0) {
                void *pOther = m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL;
                pEntity->Unk7F084650(pOther, 0x56, &vSound);
            }
        } else {
            if (pHitEntity->GetClass()->IsA(&AShield::ms_oClass)) {
                void *pOther = m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL;
                pHitEntity->Unk7F084650(pOther, 0x56, &vSound);
            }
        }

        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FE8, vSound, TVector4::VEC_NEGY, TTRUE);

        TUnk7F0649Iterator oCur;
        TUnk7F0649Iterator oEnd;
        oCur.m_iUnk0 = 0;
        oCur.m_pUnk4 = TNULL;
        Unk7F0649E0(&oEnd, &oList);
        oCur = oEnd;
        for (;;) {
            Unk7F0649F4(&oEnd, &oList);
            if (oCur.m_iUnk0 == oEnd.m_iUnk0 && oCur.m_pUnk4 == oEnd.m_pUnk4)
                break;

            ANTWorldEntity *pHitEntity = (ANTWorldEntity *)(TINT)aHits[oCur.m_iUnk0].m_iUnk10;
            if (pHitEntity == TNULL || pHitEntity->GetClass()->IsA(&APropPlatform::ms_oClass)) {
                lbl_80195D50->Unk7F1E0B30(static_cast<ANTCharEntity *>(m_pUnk40), 0x56, &vSound, 2, 2.0f,
                                          (TUnk8019599CEntry *)g_pUnk80195B1C,
                                          (TUnk8019599CEntry *)g_pUnk80195B1C->m_pUnk10,
                                          g_pUnk80195B1C->m_pUnk10->m_fUnk64,
                                          g_pUnk80195B1C->m_pUnk10->m_fUnk68,
                                          g_pUnk80195B1C->m_pUnk10->m_fUnk6C);
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FD8, vSound, TVector4::VEC_NEGY, TTRUE);
                Unk06();
                return;
            }
            ++oCur.m_iUnk0;
        }
        Unk06();
    }
}

