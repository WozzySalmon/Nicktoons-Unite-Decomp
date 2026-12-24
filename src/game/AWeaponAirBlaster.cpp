// Unit 0x7F18BB00-0x7F18CDDC (was game/Unk7F18BB00.cpp): AWeaponAirBlaster.

#include <new>
// Nothing here uses these strings, but the original's .rodata has them just
// after "bad_alloc", so the file includes the header that brings them in.
#include "toshi/TTextureFactory.h"

#include "game/AWeaponAirBlaster.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AApplication.h"
#include "game/ANTWorldEntity.h"
#include "game/AProjectileAirBlast.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/ANickToonsWorldState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AGameplayData.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

extern TPString8 g_strAirBlastGround __asm__("g_strAirBlastGround");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
extern TPString8 g_strAirPuff __asm__("g_strAirPuff");

TDEFINE_CLASS(AWeaponAirBlaster, TObject, 0x10000, 16);

// Defined after the first global function (GetClass) so the unit's
// _GLOBAL_.I/.D names stay the same; extern so they are written to .rodata
// here, before the constructor's strings, as in the original.
// The three numbers used to aim the sphere effects, in the order of the
// "jimmy_wpnsphere" models' keyframe arrays in the original's .rodata.
extern const TFLOAT s_aAirBlasterSphereAngles[3] = { -9.425f, -18.85f, -9.425f };
// The size written into each sphere particle.
extern const TFLOAT s_aAirBlasterSphereSizes[3] = { 1.0f, 0.85f, 0.85f };
// Three (x, z) directions through which the charged spheres move.
extern const TFLOAT s_aAirBlasterSphereDirections[6] = {
    0.0f, 0.0f, 0.1f, 0.1f, -0.17f, 0.03f
};

AWeaponAirBlaster::AWeaponAirBlaster()
    : AWeapon(), m_iState(0), m_pEffect(TNULL), m_iSound(-1), m_bSound(TFALSE), m_fSoundValue(0.0f)
{
    {
        AModelManager *pManager = lbl_801958A0;
        TString8 oName("jimmy_airgun", 0);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetVisible(0);
    m_pWeaponModel->Unk7F05D0AC();
    m_iNozzle = m_pWeaponModel->GetBone(TString8("nozzle", 0));
    {
        AModelManager *pManager = lbl_801958A0;
        TString8 oName("jimmy_wpnsphere", 0);
        m_pSphereModel = pManager->CreateInstance(oName);
    }
    m_pSphereModel->SetVisible(0);
    m_pSphereModel->SetBlendModeAlpha();
    {
        AModelManager *pManager = lbl_801958A0;
        TString8 oName("jimmy_weaponglow", 0);
        m_pGlowModel = pManager->CreateInstance(oName);
    }
    m_pGlowModel->SetVisible(0);
    m_pGlowModel->SetBlendModeAlpha();
    m_pGlowModel->m_iFlags |= 0x10;
    for (TINT i = 0; i < 3; i++) {
        TFLOAT fAngle = s_aAirBlasterSphereAngles[i];
        TVector4 v(0.69f, 0.82f, 1.0f, 0.0f);
        m_aEffects[i].Init(1.0f, fAngle, v);
    }
}

AWeaponAirBlaster::~AWeaponAirBlaster()
{
    if (m_pGlowModel) {
        AModelInstance *pModel = m_pGlowModel.Get();
        m_pGlowModel = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pSphereModel) {
        AModelInstance *pModel = m_pSphereModel.Get();
        m_pSphereModel = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pWeaponModel) {
        AModelInstance *pModel = m_pWeaponModel.Get();
        m_pWeaponModel = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void AWeaponAirBlaster::StartCharge()
{
    if (m_iState != 0)
        return;
    m_iState = 1;
    m_fCharge = 0.0f;
    {
        TFLOAT fTwoPi = lbl_801984D0;
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        m_fAngle = fTwoPi * pRandom->GetFloat();
    }
    m_pSphereModel->SetVisible(1);
    m_pGlowModel->SetVisible(1);
    m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strAirBlastGround, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (m_pEffect) {
        AParticleEmitter *pObjects = m_pEffect->GetEmitter(g_strAirBlastGround);
        for (TINT i = 0; i < 3; i++) {
            AParticle *pParticle = pObjects->EmitOne();
            if (pParticle) {
                pParticle->m_fSize = s_aAirBlasterSphereSizes[i];
                m_afCharge[i] = 0.0f;
                m_aEffects[i].SetParticle(pParticle);
            }
        }
    }
    if (m_iSound == -1) {
        TMatrix44 oMatrix;
        m_pWeaponModel->GetBoneMatrix(m_iNozzle, oMatrix);
        ASoundManager *pSoundManager = ASoundManager::ms_pSingleton;
        TVector4 vPos = oMatrix.GetTranslation();
        m_iSound = pSoundManager->PlayCue3D(0x55, vPos.AsVector3(), -1.0f);
        m_bSound = TTRUE;
        pSoundManager->SetCuePitch(m_iSound, 1.0f);
        m_fSoundValue = pSoundManager->GetCuePitch(m_iSound);
    }
}

void AWeaponAirBlaster::StopCharge()
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
        m_bSound = TFALSE;
    }
    if (m_iState == 0)
        return;
    if (m_iState == 2) {
        TMatrix44 oMatrix;
        m_pWeaponModel->GetBoneMatrix(m_iNozzle, oMatrix);
        TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        TVector4 vPos = oMatrix.GetTranslation();
        vPos.Add(vForward * 0.2f);
        AParticleManager::ms_pSingleton->StartEffect(g_strAirPuff, vPos, vForward, 1);
    }
    m_iState = 0;
    m_pSphereModel->SetVisible(0);
    m_pGlowModel->SetVisible(0);
    AGroundParticle *pEffect = m_aEffects;
    TINT iCount = 3;
    do {
        TBOOL bActive = TTRUE;
        if (pEffect->m_pParticle == 0)
            bActive = TFALSE;
        if (bActive)
            pEffect->ReleaseParticle();
        ++pEffect;
    } while (--iCount != 0);
    if (m_pEffect) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
    }
}

void AWeaponAirBlaster::FireCharged(const TVector4 *a_pVec)
{
    if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
    if (m_iState != 0) {
        AGroundParticle *pEffect = m_aEffects;
        TINT iCount = 3;
        do {
            TBOOL bActive = TTRUE;
            if (pEffect->m_pParticle == 0)
                bActive = TFALSE;
            if (bActive)
                pEffect->ReleaseParticle();
            ++pEffect;
        } while (--iCount != 0);
        if (m_pEffect) {
            m_pEffect->Kill();
            m_pEffect = TNULL;
        }
    }
    m_pSphereModel->SetVisible(0);
    m_pGlowModel->SetVisible(0);
    TMatrix44 oMatrix;
    m_pWeaponModel->GetBoneMatrix(m_iNozzle, oMatrix);
    if (a_pVec) {
        TVector4 vNeg = *a_pVec;
        vNeg.Negate3(vNeg);
        oMatrix.LookAtDirection(vNeg, TVector4::VEC_NEGY);
    }
    TVector4 vPosition = oMatrix.GetTranslation();
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    oMatrix.RotateZ2(pRandom->GetFloatMax(lbl_801984D0));
    if (m_iState == 2)
        Rumble(1, 2, 4);
    TBOOL bGrenade = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(8), 8) == 2;
    if (m_iState == 2 && bGrenade == TTRUE) {
        TVector4 vDir = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vDir.NormaliseXZ();
        vDir.Negate3();
        vDir.w = 1.0f;
        TMatrix44 oDirection;
        oDirection.LookAtDirection(vDir, TVector4::VEC_NEGY);
        oDirection.RotateX2(AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadePitch * 0.017453294f);
        oDirection.GetBasisVector4(BASISVECTOR_FORWARD, vDir);
        // The motor at ANTWorldEntity+0x9C answers the damage query in slot 11.
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_pEntity);
        TFLOAT fDamage = pEntity->m_oComponents.m_pMotor->GetCurrentSpeed();
        TVector4 vVelocity = vDir * (fDamage * 0.5f);
        vVelocity += vDir * AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeSpeed;
        vVelocity.w = 1.0f;
        AProjectileAirBlastGrenade *pProjectile = (AProjectileAirBlastGrenade *)
            AProjectileManager::ms_pSingleton->Fire(9, vPosition, vVelocity);
        if (pProjectile)
            pProjectile->Start(pEntity, 3, m_fAngle);
    } else {
        TBOOL bUnk;
        if (m_iState == 2 || bGrenade == TTRUE)
            bUnk = TTRUE;
        else
            bUnk = TFALSE;
        AProjectileAirBlast *pProjectile = (AProjectileAirBlast *)
            AProjectileManager::ms_pSingleton->Fire(8, vPosition, TVector4::VEC_ZERO);
        if (pProjectile) {
            static_cast<ANTWorldEntity *>(m_pEntity)->m_oComponents.m_pMotor->GetCurrentSpeed();
            pProjectile->Start(static_cast<ANTWorldEntity *>(m_pEntity), bUnk, oMatrix);
        }
        static TFLOAT s_fUnk = Unk7F312390(
            AGameplayData::ms_pSingleton->m_pAiming->m_fAirBlasterAngle * 0.017453294f);
        TINT iMode = 1;
        if (m_iState == 2)
            iMode = 2;
        HitEntitiesInFront(*a_pVec, AGameplayData::ms_pSingleton->m_pAiming->m_fAirBlasterReach, iMode, s_fUnk);
    }
    if (m_iState == 2)
        GetShotCost(1, 1);
    else
        GetShotCost(0, 1);
    m_iState = 0;
}

void AWeaponAirBlaster::Update(TFLOAT a_fDeltaTime)
{
    if (m_iState == 0)
        return;
    TMatrix44 oMatrix;
    m_pWeaponModel->GetBoneMatrix(m_iNozzle, oMatrix);
    if (m_iState == 1) {
        TFLOAT fValue = m_fCharge + a_fDeltaTime;
        m_fCharge = fValue;
        TFLOAT fCharge = 1.0f;
        if (fValue >= 1.0f) {
            m_iState = 2;
        }
        else {
            fCharge = fValue;
        }
        TVector4 v(fCharge, fCharge, fCharge, 1.0f);
        m_pSphereModel->SetScale(v);
        m_pGlowModel->SetScale(v);
        if (m_bSound == 1) {
            TFLOAT fValue2 = m_fSoundValue;
            if (fValue2 < 3.0f) {
                TFLOAT fNew = (1.0f / (3.0f - fValue2)) * a_fDeltaTime * 2.5f + fValue2;
                m_fSoundValue = fNew;
                ASoundManager::ms_pSingleton->SetCuePitch(m_iSound, fNew);
            }
            else {
                m_bSound = TFALSE;
            }
        }
    }
    {
        TVector4 v;
        for (TINT i = 0; i < 3; i++) {
            if (m_aEffects[i].HasParticle()) {
                TFLOAT fValue = m_afCharge[i];
                if (fValue < 0.75f) {
                    fValue += a_fDeltaTime;
                    m_afCharge[i] = fValue;
                    if (m_afCharge[i] > 0.75f)
                        m_afCharge[i] = 0.75f;
                }
                m_aEffects[i].SetAlpha(m_afCharge[i] * 1.33333337f);
                const TFLOAT *pfDirection = &s_aAirBlasterSphereDirections[i * 2];
                v.Set(pfDirection[0], 0.0f, pfDirection[1], 1.0f);
                TMatrix44::TransformVector(v, oMatrix, v);
                m_aEffects[i].UpdateAt(v, a_fDeltaTime);
            }
        }
    }
    m_fAngle += AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastSpin * a_fDeltaTime;
    if (lbl_801984D0 <= m_fAngle)
        m_fAngle -= lbl_801984D0;
    oMatrix.RotateZ2(m_fAngle);
    m_pSphereModel->SetMatrix(oMatrix);
    m_pGlowModel->SetPosition(oMatrix.GetTranslation());
}

void AWeaponAirBlaster::UpdateGlowBillboard()
{
    if ((m_pGlowModel->m_iFlags & 1) != 0)
        m_pGlowModel->UpdateBillboard();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AWeaponAirBlaster_StrippedConstant()
{
    return -1.0f;
}
