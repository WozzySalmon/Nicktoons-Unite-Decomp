// Unit 0x7F17AE9C-0x7F17BA28: AProjectileDebris
// (include/game/AProjectileDebris.h).

#include <new>
#include "game/AProjectileDebris.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern const TFLOAT lbl_80195C28 __asm__("lbl_80195C28");
extern const TFLOAT lbl_8019806C __asm__("lbl_8019806C");

// Stand-in: the 0.0f the original has between "bad_alloc" and the
// constructor's constants is the leftover data of a function the linker
// removed; no code in the game reads it.
TSTRIPPED const TCHAR *AProjectileDebris::UnkStripped1()
{
    return "";
}

TDEFINE_CLASS(AProjectileDebris, AProjectile, 0x10000, 16);

AProjectileDebris::AProjectileDebris()
    : AProjectile(7), m_pUnk40(TNULL)
{
    m_iUnk48 = 0;
    m_iUnk4C = 0;
    m_vUnk50.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fUnk60 = 0.0f;
    m_fUnk64 = 0.0f;
    m_fUnk68 = 0.0f;
    m_fUnk6C = 1.0f;
}

void AProjectileDebris::SetModel(const TString8 &a_rName, const TVector4 &a_rVec, const TVector4 &a_rDir)
{
    if (m_pUnk44 != TNULL) {
        m_pUnk44->m_vUnk20 = a_rVec;
        m_vUnk50 = a_rVec;
        return;
    }

    AModelInstance *pModel = lbl_801958A0->CreateInstance(a_rName);
    m_pUnk44 = pModel;
    m_pUnk44->m_vUnk20 = a_rVec;
    m_vUnk50 = a_rVec;
    m_pUnk44->SetVisible(1);
    m_pUnk44->SetBlendModeAlpha();
    m_iUnk48 = 1;
    if (a_rDir.IsEqual(TVector4::VEC_ZERO) == TFALSE)
        m_pUnk44->SetDirection(a_rDir);
}

void AProjectileDebris::SetMaterial(TINT a_iMaterial, TVector4 a_vScale)
{
    if (m_pUnk44 != TNULL)
        return;

    TString8 sName;
    switch (a_iMaterial) {
    case 0:
        sName = "dp_metalpartical";
        break;
    case 1:
        sName = "particle_wood";
        break;
    case 2:
        sName = "particle_metal";
        break;
    case 3:
        sName = "particle_shell";
        break;
    case 4:
        sName = "particle_glass";
        break;
    case 5:
        sName = "particle_rock";
        break;
    default:
        sName = "particle_rock";
        break;
    }

    AModelInstance *pModel = lbl_801958A0->CreateInstance(sName);
    m_pUnk44 = pModel;
    m_pUnk44->m_vUnk20 = a_vScale;
    m_vUnk50 = a_vScale;
    m_pUnk44->SetVisible(1);
    m_pUnk44->SetBlendModeAlpha();
    m_iUnk48 = 1;
}

AProjectileDebris::~AProjectileDebris()
{
    if (m_pUnk44 != TNULL) {
        AModelInstance *pModel = m_pUnk44;
        m_pUnk44 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void AProjectileDebris::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk48 != 1)
        return;

    m_pUnk44->SetVisible(1);
    m_vUnk20.y += lbl_80195C28 * a_fDeltaTime;
    TVector4 oDirection = m_vUnk20;
    TFLOAT fDistance = m_vUnk20.Magnitude() * a_fDeltaTime;
    ACollisionObject *pHit;
    if (m_pUnk40 == TNULL)
        pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(m_vUnk10, oDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27);
    else
        pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(m_vUnk10, oDirection, fDistance, m_pUnk40->m_pUnk20, TNULL, 1, -0xB1, 0x27);

    if (pHit != TNULL) {
        if (m_iUnk4C <= 1) {
            m_iUnk4C++;
            m_vUnk20.y *= -0.25f;
        } else {
            Finish();
            return;
        }
    }
    if (lbl_8019806C - 3.0f > m_fUnk34) {
        Finish();
        return;
    }
    AProjectile::Update(a_fDeltaTime);

    TVector4 oNormal;
    if (m_pUnk40 == TNULL) {
        oNormal = m_vUnk20;
    } else {
        TVector4 oTemp = m_vUnk10 - m_pUnk40->m_vTranslation;
        oNormal = oTemp;
    }
    oNormal.Normalise();

    TMatrix44 oMatrix;
    m_pUnk44->GetMatrix(oMatrix);
    oMatrix.SetTranslation(m_vUnk10);

    TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(3);
    if (iRandom == 0)
        m_fUnk60 += a_fDeltaTime * 0.3f;
    else if (iRandom == 1)
        m_fUnk64 += a_fDeltaTime * 0.3f;
    else
        m_fUnk68 += a_fDeltaTime * 0.3f;

    oMatrix.Unk7F293218(m_fUnk60);
    oMatrix.Unk7F2932B8(m_fUnk64);
    oMatrix.Unk7F293358(m_fUnk68);
    m_pUnk44->SetMatrix(oMatrix);

    m_fUnk6C -= a_fDeltaTime * 0.5f;
    TMath::Clip(m_fUnk6C, 0.0f, 1.0f);
    m_pUnk44->SetOpacity(m_fUnk6C);

}

void AProjectileDebris::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();
    m_fUnk60 = 0.0f;
    m_fUnk64 = 0.0f;
    m_fUnk6C = 1.0f;
    m_fUnk68 = 0.0f;
    m_iUnk4C = 0;
}

void AProjectileDebris::Finish()
{
    if (m_pUnk44 != TNULL) {
        AModelInstance *pModel = m_pUnk44;
        m_pUnk44 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_iUnk30 != 0)
        AProjectile::Finish();
}

void AProjectileDebris::OnLifeTimeEnd()
{
    Finish();
}

// The original linker removed a function whose only remaining data was this
// constant, between Unk05's constants and the vtable.
TSTRIPPED TFLOAT AProjectileDebris::UnkStripped2()
{
    return -1.0f;
}
