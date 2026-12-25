// Unit 0x7F17AE9C-0x7F17BA28: AProjectileDebris
// (include/game/AProjectileDebris.h).

#include <new>
#include "game/AProjectileDebris.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"

extern const TFLOAT g_fDebrisGravity;
extern const TFLOAT g_fDebrisLifeTime;

// Stand-in: the 0.0f the original has between "bad_alloc" and the
// constructor's constants is the leftover data of a function the linker
// removed; no code in the game reads it.
TSTRIPPED const TCHAR *AProjectileDebris::UnkStripped1()
{
    return "";
}

TDEFINE_CLASS(AProjectileDebris, AProjectile, 0x10000, 16);

AProjectileDebris::AProjectileDebris()
    : AProjectile(7), m_pThrower(TNULL)
{
    m_iAlive = 0;
    m_iBounces = 0;
    m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fSpin = 0.0f;
    m_fAngleY = 0.0f;
    m_fAngleZ = 0.0f;
    m_fFade = 1.0f;
}

void AProjectileDebris::SetModel(const TString8 &a_rName, const TVector4 &a_rVec, const TVector4 &a_rDir)
{
    if (m_pModel != TNULL) {
        m_pModel->m_vScale = a_rVec;
        m_vScale = a_rVec;
        return;
    }

    AModelInstance *pModel = AModelManager::ms_pSingleton->CreateInstance(a_rName);
    m_pModel = pModel;
    m_pModel->m_vScale = a_rVec;
    m_vScale = a_rVec;
    m_pModel->SetVisible(1);
    m_pModel->SetBlendModeAlpha();
    m_iAlive = 1;
    if (a_rDir.IsEqual(TVector4::VEC_ZERO) == TFALSE)
        m_pModel->SetDirection(a_rDir);
}

void AProjectileDebris::SetMaterial(TINT a_iMaterial, TVector4 a_vScale)
{
    if (m_pModel != TNULL)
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

    AModelInstance *pModel = AModelManager::ms_pSingleton->CreateInstance(sName);
    m_pModel = pModel;
    m_pModel->m_vScale = a_vScale;
    m_vScale = a_vScale;
    m_pModel->SetVisible(1);
    m_pModel->SetBlendModeAlpha();
    m_iAlive = 1;
}

AProjectileDebris::~AProjectileDebris()
{
    if (m_pModel != TNULL) {
        AModelInstance *pModel = m_pModel;
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AProjectileDebris::Update(TFLOAT a_fDeltaTime)
{
    if (m_iAlive != 1)
        return;

    m_pModel->SetVisible(1);
    m_vVelocity.y += g_fDebrisGravity * a_fDeltaTime;
    TVector4 oDirection = m_vVelocity;
    TFLOAT fDistance = m_vVelocity.Magnitude() * a_fDeltaTime;
    ACollisionObject *pHit;
    if (m_pThrower == TNULL)
        pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(m_vPosition, oDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27);
    else
        pHit = ACollisionManager2::ms_pSingleton->CollideRaySolidFast(m_vPosition, oDirection, fDistance, m_pThrower->m_pCollision, TNULL, 1, -0xB1, 0x27);

    if (pHit != TNULL) {
        if (m_iBounces <= 1) {
            m_iBounces++;
            m_vVelocity.y *= -0.25f;
        } else {
            Finish();
            return;
        }
    }
    if (g_fDebrisLifeTime - 3.0f > m_fLifeTime) {
        Finish();
        return;
    }
    AProjectile::Update(a_fDeltaTime);

    TVector4 oNormal;
    if (m_pThrower == TNULL) {
        oNormal = m_vVelocity;
    } else {
        TVector4 oTemp = m_vPosition - m_pThrower->m_vTranslation;
        oNormal = oTemp;
    }
    oNormal.Normalise();

    TMatrix44 oMatrix;
    m_pModel->GetMatrix(oMatrix);
    oMatrix.SetTranslation(m_vPosition);

    TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(3);
    if (iRandom == 0)
        m_fSpin += a_fDeltaTime * 0.3f;
    else if (iRandom == 1)
        m_fAngleY += a_fDeltaTime * 0.3f;
    else
        m_fAngleZ += a_fDeltaTime * 0.3f;

    oMatrix.RotateX2(m_fSpin);
    oMatrix.RotateY2(m_fAngleY);
    oMatrix.RotateZ2(m_fAngleZ);
    m_pModel->SetMatrix(oMatrix);

    m_fFade -= a_fDeltaTime * 0.5f;
    TMath::Clip(m_fFade, 0.0f, 1.0f);
    m_pModel->SetOpacity(m_fFade);

}

void AProjectileDebris::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
    m_fSpin = 0.0f;
    m_fAngleY = 0.0f;
    m_fFade = 1.0f;
    m_fAngleZ = 0.0f;
    m_iBounces = 0;
}

void AProjectileDebris::Finish()
{
    if (m_pModel != TNULL) {
        AModelInstance *pModel = m_pModel;
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_iActive != 0)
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
