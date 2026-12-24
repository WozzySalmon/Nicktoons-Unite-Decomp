// Unit 0x7F1FBFF8-0x7F1FD52C: AIceCube.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACrystalFire.h"
#include "game/ACrystalFireCrack.h"
#include "game/ACrystalIce.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk7F1FBFBC.h"
#include "game/AProjectileDebris.h"
#include "game/Unk7F1AA84C.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern TPString8 lbl_80196ED0 __asm__("lbl_80196ED0");
extern TPString8 lbl_8019700C __asm__("lbl_8019700C");
extern TPString8 lbl_80197094 __asm__("lbl_80197094");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TINT IsPlayerAttack(TINT a_iUnk) __asm__("fn_7F0776EC");
TINT IsPropAttack(TINT a_iUnk) __asm__("fn_7F077714");

// Its static initialiser is named after this, the file's first global.
template <> TUnk7F1FBFBC *TSingleton<TUnk7F1FBFBC>::ms_pSingleton = TNULL;

TDEFINE_CLASS(AIceCube, ANTWorldEntityStaticMesh, 0x10000, 16);

AIceCube::AIceCube()
    : ANTWorldEntityStaticMesh(lbl_8019700C), m_oUnk100(0.0f), m_oUnk144(1.0f), m_oUnk188(0.0f), m_oUnk1CC(1.0f),
      m_pUnk210(TNULL), m_vUnk220(1.0f, 1.0f, 1.0f, 1.0f), m_iUnk230(-1), m_fUnk234(0.0f)
{
    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), 0);

    m_oUnk100.Unk7F1E4F90(4.0f, 1.0f);
    m_oUnk100.Unk7F1E4F90(-2.5f, 0.8f);
    m_oUnk100.Unk7F1E4F90(2.5f, 1.0f);
    m_oUnk144.Unk7F1E4F90(-0.01f, 0.98f);
    m_oUnk144.Unk7F1E4F90(-0.2f, 0.0f);
    m_oUnk188.Unk7F1E4F90(0.2f, 0.4f);
    m_oUnk188.Unk7F1E4F90(0.05f, 1.0f);
    m_oUnk1CC.Unk7F1E4F90(-0.2f, 0.0f);

    // The block ends the vector before the name temporary below, which
    // takes the same stack slot in the original.
    {
        m_oUnkD0.GetModel()->SetBlendModeAlpha();
        m_oUnkD0.GetModel()->Unk7F05CD80(1);
        TVector4 oVec(0.0f, 0.0f, 0.5f, 1.0f);
        m_oUnkD0.GetModel()->SetBoundingSphere(oVec);
        oVec.Set(1.0f, 1.0f, 1.0f, 1.0f);
        SetHalfSize(oVec);
    }
    SetMatrix(TMatrix44::IDENTITY);
    SetVisible(0);

    m_pUnk238 = lbl_801958A0->CreateInstance(TString8("fx_waterpool"));
    m_pUnk238->SetVisible(0);
    m_pUnk238->m_vUnk20.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pUnk238->SetBlendModeAlpha();
}

AIceCube::~AIceCube()
{
    delete m_pUnk20;
    if (m_pUnk238) {
        AModelInstance *pModel = m_pUnk238;
        m_pUnk238 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void AIceCube::SetHalfSize(const TVector4 &a_rcColour)
{
    ANTWorldEntityStaticMesh::SetHalfSize(a_rcColour);
    m_pUnk20->m_vUnk20 = a_rcColour;
    TVector4 oVec = GetCentre();
    m_pUnk20->m_vUnk10 = oVec;
    UpdateRadius();
}

void AIceCube::Freeze(ANTWorldEntity *a_pEntity)
{
    m_pUnk210 = a_pEntity;
    m_iUnk230 = 0;

    TVector4 oPosition(a_pEntity->m_vTranslation);
    a_pEntity->HandleMessage(static_cast<TObject *>(this), 0x11, &oPosition);
    SetMatrix(a_pEntity->GetTransform());

    if (a_pEntity->Unk7F0846BC())
        m_pUnk20->m_iUnk38 = 0x80;
    else
        m_pUnk20->m_iUnk38 = -1;

    a_pEntity->Unk7F083758(m_vUnk220);
    TVector4 oColour = m_vUnk220 * 0.001f;
    m_oUnkD0.m_vUnk10 = oColour;
    oColour.Set(m_vUnk220.x, m_vUnk220.z, m_vUnk220.y, 1.0f);
    oColour.Multiply(0.5f);
    SetHalfSize(oColour);
    m_vUnk240 = oColour;

    HitNearbyEntities();
    SetVisible(1);
    SetInHash(TTRUE);
    m_oUnk100.Unk7F1E5038();
    m_oUnk144.Unk7F1E5038();
    m_oUnk188.Unk7F1E5038();
    m_oUnk1CC.Unk7F1E5038();

    m_pUnk238->SetMatrix(m_pUnk210->GetTransform());
    m_pUnk238->m_vUnk20.Set(0.1f, 0.1f, 0.1f, 1.0f);
    m_pUnk238->SetOpacity(1.0f);
    if (m_pUnk210->Unk7F08471C())
        m_pUnk238->SetVisible(1);
    else
        m_pUnk238->SetVisible(0);

    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197094, a_pEntity->GetCentre(), TVector4::VEC_NEGY, TTRUE);
}

void AIceCube::Shatter()
{
    HitNearbyEntities();
    m_oUnk100.Unk7F1E5038();
    m_oUnk144.Unk7F1E5038();
    m_oUnk188.Unk7F1E5038();
    m_oUnk1CC.Unk7F1E5038();
    TUnk7F21D4E8 *pParticles = TUnk7F21D4E8::ms_pSingleton;
    TVector4 oPosition = m_pUnk210->GetCentre();
    pParticles->Unk7F21D4E8(lbl_80197094, oPosition, TVector4::VEC_NEGY, TTRUE);
}

void AIceCube::HitNearbyEntities()
{
    if (m_pUnk210->Unk7F0846BC())
        return;

    TFLOAT fRadius = (m_pUnk210->GetHalfSize()->x > m_pUnk210->GetHalfSize()->z)
                        ? m_pUnk210->GetHalfSize()->x
                        : m_pUnk210->GetHalfSize()->z;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &uiCount,
                                                                         TNULL, 0, 0x1F4, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = apFound[i].m_pEntity;
            if (pEntity->Unk7F0846AC() || pEntity->Unk7F0846BC()) {
                TVector4 oPosition(pEntity->m_vTranslation);
                if (oPosition.y > -m_vUnk240.y)
                    oPosition.y -= m_vUnk240.y;
                pEntity->SetPosition(oPosition);
            }
        }
    }
}

void AIceCube::Tick(TFLOAT a_fDeltaTime)
{
    if (!IsInUse())
        return;

    switch (m_iUnk230) {
    case -1:
        break;
    case 0: {
        TUnk7F1E4F50 *pUnk = &m_oUnk100;
        pUnk->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fGrow = pUnk->m_fUnk38;
        TMath::Clip(fGrow, 0.001f, 1.0f);
        m_oUnkD0.m_vUnk10 = m_vUnk220 * fGrow;
        m_oUnkD0.m_fUnk28 = 1.0f;
        if (fGrow >= 1.0f && pUnk->m_iCurrent > 1) {
            m_iUnk230 = 1;
            m_fUnk234 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk14;
        }
        break;
    }
    case 1: {
        m_fUnk234 -= a_fDeltaTime;
        if (m_fUnk234 <= 0.0f) {
            TUnk7F1E4F50 *pUnk = &m_oUnk100;
            pUnk->m_fStart = 1.0f;
            pUnk->Unk7F1E5010();
            pUnk->Unk7F1E4F90(0.1f, 1.0f);
            pUnk->Unk7F1E4F90(-0.05f, 0.7f);
            pUnk->Unk7F1E4F90(-0.07f, 0.5f);
            pUnk->Unk7F1E4F90(-0.11f, 0.1f);
            m_iUnk230 = 2;
        }
        break;
    }
    case 2: {
        TUnk7F1E4F50 *pUnk100 = &m_oUnk100;
        TUnk7F1E4F50 *pUnk188 = &m_oUnk188;
        pUnk100->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fGrow = pUnk100->m_fUnk38;
        TMath::Clip(fGrow, 0.001f, 1.0f);
        // The original computes this scaled colour and never reads it.
        TVector4 oScaled = m_vUnk220 * fGrow;
        TVector4 oColour(m_vUnk220.x, m_vUnk220.y, m_vUnk220.z * fGrow, 1.0f);
        m_oUnkD0.m_vUnk10 = oColour;
        oColour.Set(m_vUnk240.x, m_vUnk240.y * fGrow, m_vUnk240.z, 1.0f);
        SetHalfSize(oColour);

        pUnk188->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fFade = pUnk188->m_fUnk38;
        TMath::Clip(fFade, 0.001f, 1.0f);
        m_pUnk238->SetUnk20(m_vUnk220 * fFade);
        if (fGrow < 0.7f) {
            TUnk7F1E4F50 *pUnk144 = &m_oUnk144;
            pUnk144->Unk7F1E504C(a_fDeltaTime);
            m_oUnkD0.m_fUnk28 = pUnk144->m_fUnk38;
        }
        if (fGrow < 0.3f) {
            TUnk7F1E4F50 *pUnk1CC = &m_oUnk1CC;
            pUnk1CC->Unk7F1E504C(a_fDeltaTime);
            TFLOAT fAlpha = pUnk1CC->m_fUnk38;
            m_pUnk238->SetOpacity(fAlpha);
            if (m_pUnk210)
                ReleaseEntity();
            if (fAlpha <= 0.0f) {
                Reset();
                return;
            }
        }
        break;
    }
    }

    ANTWorldEntity::Tick(a_fDeltaTime);
}

void AIceCube::ReleaseEntity()
{
    if (m_pUnk210) {
        m_pUnk210->Unk7F084714(0);
        SetInHash(TFALSE);
        m_pUnk210 = TNULL;
        m_pUnk20->m_iUnk38 = 0;
    }
}

void AIceCube::Reset()
{
    TUnk7F1E4F50 *pUnk = &m_oUnk100;
    ReleaseEntity();
    SetVisible(0);
    m_iUnk230 = -1;
    pUnk->m_fStart = 0.0f;
    pUnk->Unk7F1E5010();
    pUnk->Unk7F1E4F90(4.0f, 1.0f);
    pUnk->Unk7F1E4F90(-2.5f, 0.8f);
    pUnk->Unk7F1E4F90(2.5f, 1.0f);
    m_pUnk238->SetVisible(0);
}

void AIceCube::Explode()
{
    SpawnShards();
    m_pUnk210->Unk7F084718();
    ASoundManager::ms_pSingleton->PlayCue3D(0x54, m_vTranslation.AsVector3(), -1.0f);
    Reset();
}

void AIceCube::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    ANTWorldEntity::OnTouched(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
}

void AIceCube::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    TBOOL bActive = m_iUnk230 != -1;
    if (bActive) {
        if (a_iUnk == 0x11) {
            Shatter();
            return;
        }
        if (IsPlayerAttack(a_iUnk) || IsPropAttack(a_iUnk))
            Explode();
    }
}

void AIceCube::SpawnShards()
{
    TVector4 oPosition = GetCentre();
    TVector4 oVelocity = TVector4::VEC_ZERO;
    TVector4 oBaseScale(3.0f, 3.0f, 3.0f, 1.0f);
    TVector4 oScale = oBaseScale;

    for (TINT i = 0; i < 10; i++) {
        oVelocity = GetRandomThrowVelocity(2, GetHalfSize()->x + 7.0f, GetHalfSize()->y + 10.0f, 4);
        TFLOAT fScale = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.01f, 1.0f);
        oScale.Multiply(fScale);

        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Fire(7, oPosition, oVelocity);
        if (pProjectile) {
            TVector4 oProjectileScale = oScale;
            TVector4 oZero = TVector4::VEC_ZERO;
            // fn_7F16D5C4 made an AProjectileDebris (type 7).
            ((AProjectileDebris *)pProjectile)->SetModel(TString8("fx_iceshred"), oProjectileScale, oZero);
            pProjectile->m_pUnk40 = this;
        }
        oScale = oBaseScale;
    }
}

inline TFLOAT AIceCube::GetEyeHeight()
{
    return GetHalfSize()->y * 0.5f;
}

inline TBOOL AIceCube::Unk7F084694()
{
    return TTRUE;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AIceCube_StrippedMinusOne() { return -1.0f; }
