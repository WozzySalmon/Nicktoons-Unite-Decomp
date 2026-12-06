// Unit 0x7F172DD0-0x7F174AB4 (was game/Unk7F172DD0.cpp): AProjectileVlad
// (include/game/AProjectileVlad.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/ACalamitous.h"
#include "game/AEnemy.h"
#include "game/AModelInstance.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AActor.h"
#include "game/AProjectileVlad.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195B1C.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// Pooled names, filled in by a TPString8Initialiser table.
extern TPString8 lbl_80196E60;
extern TPString8 lbl_8019702C;
extern TPString8 lbl_801972B4;
extern TPString8 lbl_801972B8;
extern TPString8 lbl_801972BC;

// The model manager.
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS(AProjectileVlad, AProjectile, 0x10000, 16);

AProjectileVlad::AProjectileVlad()
    : AProjectile(0x13)
    , m_pUnk4C(TNULL)
    , m_pActor(TNULL)
    , m_iUnk44(0)
    , m_pUnk48(TNULL)
    , m_pUnk74(TNULL)
    , m_oUnk78(this, 0xFFD3FCFF, 3.0f)
{
    m_fUnk88 = 0.0f;
    m_aModel50[0] = TNULL;
    m_aModel50[1] = TNULL;
    m_aModel5C[0] = TNULL;
    m_aModel5C[1] = TNULL;
}

AProjectileVlad::~AProjectileVlad()
{
    Unk06();
}

void AProjectileVlad::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk88 += a_fDeltaTime;

    switch (m_iUnk44) {
    case 1: {
        TFLOAT fScale;
        if (!(m_fUnk88 >= 0.5f))
            fScale = 2.0f * m_fUnk88 * 0.5f + 0.5f;
        else
            fScale = 1.0f;

        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk48) {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->Unk7F05BEC0(m_vUnk10);

            oModel = m_pUnk48->GetModelRef();
            oModel->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
        }

        TFLOAT fSin, fCos;
        TMath::SinCos(m_fUnk88 * 1.5f * (1.0f / 3.0f), fSin, fCos);
        TFLOAT fSpread = m_fUnk88 * 1.5f * 0.2f;
        if (m_aModel50[0]) {
            m_aModel50[0]->Unk7F05BEC0(m_vUnk10);
            m_aModel50[0]->Unk7F05C5A0(fSin * 0.5f + 0.5f);
            m_aModel50[0]->m_fUnk30 = fSpread;
            m_aModel50[0]->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
        }
        if (m_aModel50[1]) {
            m_aModel50[1]->Unk7F05BEC0(m_vUnk10);
            m_aModel50[1]->Unk7F05C5A0(fCos * 0.5f + 0.5f);
            m_aModel50[1]->m_fUnk30 = -fSpread;
            m_aModel50[1]->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
        }
        if (m_pUnk74) {
            m_pUnk74->m_vPosition = m_vUnk10;
            m_pUnk74->m_vDirection = m_vUnk20;
        }
        m_oUnk78.Unk7F1E18F0();

        TFLOAT fDistance = TVector4::Distance(m_vUnk10, m_vUnk20);
        TUnk7F0649Hit aHits[256];
        for (TINT i = 0; i < 256; ++i) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }
        TUINT32 uiCount = 0;
        TUnk7F063540VladResult *pHit = (TUnk7F063540VladResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
            m_vUnk10, m_vUnk20, fDistance, aHits, TNULL, TNULL, 0, 0x27, -0x294);
        if (pHit) {
            if ((pHit->m_pEntity->GetClass()->IsA(&AEnemy::ms_oClass) == false ||
                 static_cast<ANTCharEntity *>(pHit->m_pEntity)->m_apUnk298[1] != TNULL) &&
                pHit->m_pEntity->GetClass()->IsA(&ACalamitous::ms_oClass) == false) {
                TVector4 vScaled;
                vScaled.Multiply(m_vUnk20, fDistance);
                TVector4 vHit = m_vUnk10 + vScaled;
                Unk7F1739E0(vHit);
                m_iUnk44 = 2;
                return;
            }
        }

        TUINT32 uiFound;
        AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
            &m_vUnk20, &uiFound, (AEntityHashCallback *)TNULL, 0, 0x1F4, 0, 0.05f);
        for (TUINT32 i = 0; i < uiFound; ++i) {
            ANTWorldEntity *pEntity = apFound[i].m_pEntity;
            if (pEntity == m_pActor)
                continue;
            if (!pEntity->Unk7F084680())
                continue;

            if (pEntity->GetClass()->IsA(&AEnemy::ms_oClass) == false ||
                (pEntity->GetClass()->IsA(&AEnemy::ms_oClass) != false &&
                 static_cast<ANTCharEntity *>(pEntity)->m_iUnk2B4 != 0 &&
                 pEntity->GetClass()->IsA(&ACalamitous::ms_oClass) == false)) {
                TVector4 vScaled;
                vScaled.Multiply(m_vUnk20, fDistance);
                TVector4 vHit = m_vUnk10 + vScaled;
                Unk7F1739E0(vHit);
                m_iUnk44 = 2;
            }
        }
        break;
    }
    case 2:
        if (m_afUnk64[0] <= 0.0f && m_afUnk64[1] <= 0.0f) {
            Unk06();
            return;
        }
        Unk7F174750(0, a_fDeltaTime);
        if (m_fUnk88 >= 0.25f)
            Unk7F174750(1, a_fDeltaTime);
        break;
    }
}

void AProjectileVlad::Unk7F1739E0(const TVector4 &a_rPosition)
{
    TVector4 vPosition(a_rPosition);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801972B4, vPosition, TVector4::VEC_NEGY, TTRUE);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801972B8, vPosition, TVector4::VEC_NEGY, TTRUE);

    TVector4 vOffset;
    vOffset.Multiply(TVector4::VEC_NEGY, 0.02f);
    vPosition = vPosition + vOffset;
    m_aModel5C[0]->Unk7F05BEC0(vPosition);
    m_aModel5C[1]->Unk7F05BEC0(vPosition);
    m_aModel5C[0]->Unk7F05C010(1);
    m_aModel5C[1]->Unk7F05C010(1);
    m_fUnk88 = 0.0f;
    if (m_pUnk48)
        m_pUnk48->Unk7F021188(0);

    if (m_aModel50[0])
        m_aModel50[0]->Unk7F05C010(0);
    if (m_aModel50[1])
        m_aModel50[1]->Unk7F05C010(0);

    if (m_pUnk74) {
        m_pUnk74->Unk7F22CF48(0, 1);
        m_pUnk74 = TNULL;
    }

    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vUnk10, &uiCount, (AEntityHashCallback *)TNULL, 0, 0x1F4, 0,
        g_pUnk80195B1C->m_pUnk10->m_fUnk18);
    for (TUINT i = 0; i < uiCount; ++i) {
        ANTWorldEntity *pEntity = apFound[i].m_pEntity;
        if (!pEntity->GetClass()->IsA(&ANTCharEntity::ms_oClass))
            continue;

        if (pEntity->GetClass()->IsA(&AEnemy::ms_oClass) != false) {
            if (pEntity->GetClass()->IsA(&AEnemy::ms_oClass) == false ||
                static_cast<ANTCharEntity *>(pEntity)->m_iUnk2B4 == 0 ||
                static_cast<ANTCharEntity *>(pEntity)->Unk7F0803B8() != TNULL ||
                pEntity->GetClass()->IsA(&ACalamitous::ms_oClass) != false)
                continue;
        } else if (!pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass) ||
                   static_cast<ANTCharEntity *>(pEntity)->Unk7F0803B8() != TNULL ||
                   static_cast<APlayerEntity *>(pEntity)->m_pUnk44C != TNULL) {
            continue;
        }
        static_cast<ANTCharEntity *>(pEntity)->Unk7F084650(this, 0x50, &m_vUnk10);
    }
}

void AProjectileVlad::Unk04()
{
    if (m_pUnk48) {
        TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
        oModel->Unk7F05D8B4();
    }
    for (TINT i = 0; i < 2; ++i) {
        AModelInstance *pModel = m_aModel50[i];
        if (pModel)
            pModel->Unk7F05D8B4();
    }
}

void AProjectileVlad::Unk06()
{
    if (m_pUnk48) {
        {
            TRef<ANamedAnimationSet> oSet(m_pUnk48->m_oUnk18.m_pNamedAnimationSet);
            oSet->Unk7F023B6C(m_pUnk4C);
        }
        delete m_pUnk4C;
        m_pUnk4C = TNULL;
        m_pUnk48->Unk7F021188(0);
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk48);
        m_pUnk48 = TNULL;
    }
    for (TINT i = 0; i < 2; ++i) {
        if (m_aModel50[i]) {
            AModelInstance *pModel = m_aModel50[i].Get();
            m_aModel50[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
    for (TINT i = 0; i < 2; ++i) {
        if (m_aModel5C[i]) {
            AModelInstance *pModel = m_aModel5C[i].Get();
            m_aModel5C[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
    if (m_pUnk74) {
        m_pUnk74->Unk7F22CF48(0, 1);
        m_pUnk74 = TNULL;
    }
    AProjectile::Unk06();
    m_oUnk78.Unk7F1E187C();
    m_iUnk44 = 0;
}

void AProjectileVlad::Unk07()
{
    Unk06();
}

void AProjectileVlad::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_vUnk10 = a_rUnk10;

    m_pUnk74 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_801972BC, m_vUnk10, vDirection, TTRUE);

    void *pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&lbl_8019702C);
    if (pFound == TNULL)
        m_pUnk48 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F021524(
            "fx_vladchargemissile", 0, 0);
    else
        m_pUnk48 = (AAnimatableObject *)TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, 0, 0);

    if (m_pUnk48) {
        Unk7F174824();
        m_pUnk48->PlayAnimation(lbl_80196E60);
        {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->Unk7F05C990();
        }
        {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->m_uiUnk14 |= 0x10;
        }
        {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->Unk7F05CD80(1);
        }
        {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->Unk7F05BEC0(a_rUnk10);
        }
        {
            TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
            oModel->m_vUnk20.Set(0.5f, 0.5f, 0.5f, 1.0f);
        }
        m_pUnk48->Unk7F021188(1);
    }

    for (TINT i = 0; i < 2; ++i) {
        if (!m_aModel50[i]) {
            {
                TString8 oName("fx_vladchargemissileadd");
                m_aModel50[i] = lbl_801958A0->Unk7F05F25C(oName);
            }
            AModelInstance *pModel = m_aModel50[i];
            pModel->Unk7F05CBEC();
            pModel->m_uiUnk14 |= 0x10;
            pModel->Unk7F05C010(1);
            pModel->Unk7F05BEC0(a_rUnk10);
            pModel->m_vUnk20 = TVector4(0.5f, 0.5f, 0.5f, 1.0f);
        }
    }
    for (TINT i = 0; i < 2; ++i) {
        if (!m_aModel5C[i]) {
            {
                TString8 oName("fx_spawnring");
                m_aModel5C[i] = lbl_801958A0->Unk7F05F25C(oName);
            }
            AModelInstance *pModel = m_aModel5C[i];
            pModel->Unk7F05C010(0);
            pModel->Unk7F05C808();
            pModel->Unk7F05BBDC(TMatrix44::IDENTITY);
            pModel->Unk7F05C5A0(0.0f);
            m_afUnk64[i] = 1.5f;
            m_afUnk6C[i] = 0.0f;
        }
    }
    m_fUnk88 = 0.0f;
    m_oUnk78.Unk7F1E1740();
    m_iUnk44 = 1;
}

void AProjectileVlad::Unk7F174750(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    m_afUnk6C[a_iIndex] = a_fDeltaTime * 1.5f + m_afUnk6C[a_iIndex];
    TFLOAT fValue = m_afUnk6C[a_iIndex];
    m_aModel5C[a_iIndex]->m_vUnk20.Set(fValue, fValue, fValue, 1.0f);
    m_afUnk64[a_iIndex] -= a_fDeltaTime;
    if (!(m_afUnk64[a_iIndex] >= 0.0f))
        m_afUnk64[a_iIndex] = 0.0f;
    TFLOAT fScaled = m_afUnk64[a_iIndex] * 0.6666667f;
    if (!(fScaled <= 0.66f))
        m_aModel5C[a_iIndex]->Unk7F05C5A0(1.0f);
    else
        m_aModel5C[a_iIndex]->Unk7F05C5A0(fScaled * 1.5151515f);
}

void AProjectileVlad::Unk7F174824()
{
    TRef<ANamedAnimationSet> oSet(m_pUnk48->m_oUnk18.m_pNamedAnimationSet);
    ANamedAnimationSet *pSet = oSet;
    oSet = TNULL;
    m_pUnk4C = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    {
        TRef<AModelInstance> oModel(m_pUnk48->GetModelRef());
        m_pUnk4C->Unk7F02322C(&lbl_80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pUnk4C);
}
