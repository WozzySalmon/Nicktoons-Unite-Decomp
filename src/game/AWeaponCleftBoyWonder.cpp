// Unit 0x7F18D698-0x7F18ED84 (was game/Unk7F18D698.cpp): AWeaponCleftBoyWonder
// (include/game/AWeaponCleftBoyWonder.h).

#include <new>
// The original's .rodata has TRenderName.h's message, TTextureFactory.h's
// names and the ribbon effect's three names (from the shot helper's
// headers) before this unit's strings, as in AWeaponFoamGloves.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
// Strings of functions the linker removed (TSTRIPPED): the original's
// .rodata has the three ribbon effect names here.
static TSTRIPPED const TCHAR *AWeaponCleftBoyWonder_StrippedRibbon1() { return "ribbon_particles"; }
static TSTRIPPED const TCHAR *AWeaponCleftBoyWonder_StrippedRibbon2() { return "interp_ribbon_particles"; }
static TSTRIPPED const TCHAR *AWeaponCleftBoyWonder_StrippedRibbon3() { return "bone_ribbon_particles"; }
#include "toshi/TPString8Static.h"
#include "game/AWeaponCleftBoyWonder.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AProjectileCleft.h"
#include "game/ANTCharEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AMissileEffect.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/AGameplayData.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/ACollisionObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
extern const TFLOAT g_fPi;

// Pooled names (AApplication's table in game/APooledStrings.cpp).
extern TPString8 g_strTimmychin __asm__("g_strTimmychin"); // "timmychin"
extern TPString8 g_strJumpSlamCleft __asm__("g_strJumpSlamCleft"); // "jump_slam_cleft"
extern TPString8 g_strDustRing __asm__("g_strDustRing");

TDEFINE_CLASS(AWeaponCleftBoyWonder, AWeapon, 0x10000, 4);

// Timmy's attack animations, in the order the static initialiser builds them.
static TPString8Static s_strSlamFire = "slam_FIRE";
static TPString8Static s_strSlamFireO = "slam_FIRE_o";
static TPString8Static s_strCombo1 = "attack_combo1";
static TPString8Static s_strCombo2 = "attack_combo2";
static TPString8Static s_strCombo3 = "attack_combo3";
static TPString8Static s_strCombo1O = "attack_combo1_o";
static TPString8Static s_strCombo2O = "attack_combo2_o";
static TPString8Static s_strCombo3O = "attack_combo3_o";

AWeaponCleftBoyWonder::AWeaponCleftBoyWonder()
    : m_bOut(0), m_pChin(TNULL), m_pShot(TNULL)
{
    m_pPlayerData = AGameplayData::ms_pSingleton->m_pGeneral;
    m_pChin = CreateModel(&g_strTimmychin);
    m_pChin->GetModelRef()->Unk7F05D0AC();
    TRef<AModelInstance> oChin = m_pChin->GetModelRef();
    m_iFingerBone = oChin->GetBone(TString8("c_chin_finger02", 0));
    m_pRayCallback = new ATeamFunctorView();
    m_pShot = new AMissileEffect(TNULL, 0x15, &g_strJumpSlamCleft, &g_strDustRing, -0xB1, 1.0f);
    for (TINT i = 0; i < 4; i++) {
        m_aTrails[i] = g_pModelManager->CreateInstance(TString8("fx_ttchintrail", 0));
        if (m_aTrails[i]) {
            m_aTrails[i]->SetBlendModeAlpha();
            m_aTrails[i]->SetFXMaterialFlag(0);
            m_aTrails[i]->SetOpacity(1.0f);
            m_aTrails[i]->SetVisible(0);
        }
        m_afTrailTimes[i] = 0.0f;
    }
}

void AWeaponCleftBoyWonder::AttachTo(void *a_pUnk)
{
    m_pShot->SetEffectOwner((TINT)a_pUnk);
    m_pChin->GetModelRef()->SetCallback(ANTWorldEntity::UpdateAttachmentsCallback, a_pUnk);
    m_pEntity = a_pUnk;
}

AWeaponCleftBoyWonder::~AWeaponCleftBoyWonder()
{
    if (m_pShot)
        delete m_pShot;
    if (m_pRayCallback)
        delete m_pRayCallback;
    DestroyModel(m_pChin);
    for (TINT i = 0; i < 4; i++) {
        if (m_aTrails[i]) {
            AModelInstance *pTrail = m_aTrails[i];
            m_aTrails[i] = TNULL;
            g_pModelManager->DestroyInstance(pTrail);
        }
    }
}

void AWeaponCleftBoyWonder::Update(TFLOAT a_fDeltaTime)
{
    if (m_bOut) {
        m_pShot->Update(a_fDeltaTime);
        UpdateTrails(a_fDeltaTime);
    }
}

void AWeaponCleftBoyWonder::Fire(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    TINT iMode;
    TFLOAT fDist;
    TFLOAT fDot;
    if (static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strSlamFire.m_oString) == 1 || static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strSlamFireO.m_oString) == 1) {
        iMode = 0x15;
        static TFLOAT s_fSlamDot = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fCleftSlamAngle * 0.017453294f);
        fDot = s_fSlamDot;
        fDist = AGameplayData::ms_pSingleton->m_pAiming->m_fCleftSlamReach;
    } else if (static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strCombo1.m_oString) == 1 ||
               static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strCombo1O.m_oString) == 1) {
        iMode = 0x12;
        static TFLOAT s_fCombo1Dot = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fCleftAngle1 * 0.017453294f);
        fDot = s_fCombo1Dot;
        fDist = AGameplayData::ms_pSingleton->m_pAiming->m_fCleftReach1;
        ShowTrail(0);
    } else if (static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strCombo2.m_oString) == 1 ||
               static_cast<AAnimatableObject *>(GetWeaponModel())->IsPlayingAnimation(s_strCombo2O.m_oString) == 1) {
        iMode = 0x13;
        static TFLOAT s_fCombo2Dot = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fCleftAngle2 * 0.017453294f);
        fDot = s_fCombo2Dot;
        fDist = AGameplayData::ms_pSingleton->m_pAiming->m_fCleftReach2;
        ShowTrail(1);
    } else {
        return;
    }
    HitEntitiesInFront(a_rVec, fDist, iMode, fDot);
}

void AWeaponCleftBoyWonder::SetFiring(TINT a_iUnk)
{
    m_bOut = a_iUnk;
    if (a_iUnk == 0) {
        for (TINT i = 0; i < 4; i++) {
            if (m_aTrails[i])
                m_aTrails[i]->SetVisible(0);
            m_afTrailTimes[i] = 0.0f;
        }
    }
}

void AWeaponCleftBoyWonder::ShowTrail(TINT a_iIndex)
{
    TFLOAT fTime;
    switch (a_iIndex) {
    case 0:
        fTime = 0.05f;
        break;
    case 1:
        fTime = 0.1f;
        break;
    case 2:
        fTime = 0.05f;
        break;
    case 3:
        fTime = 0.05f;
        break;
    default:
        fTime = 0.0f;
        break;
    }
    m_afTrailTimes[a_iIndex] = fTime + 0.4f;
    if (m_aTrails[a_iIndex]) {
        m_aTrails[a_iIndex]->SetVisible(0);
        m_aTrails[a_iIndex]->SetOpacity(1.0f);
        PlaceTrail(a_iIndex);
    }
}

void AWeaponCleftBoyWonder::UpdateTrails(TFLOAT a_fDeltaTime)
{
    TVector4 vCentre = static_cast<ANTWorldEntity *>(GetEntity())->GetCentre();
    for (TINT i = 0; i <= 3; i++) {
        if (m_afTrailTimes[i] > 0.0f) {
            TFLOAT fTime = m_afTrailTimes[i] - a_fDeltaTime;
            m_afTrailTimes[i] = fTime;
            if (fTime <= 0.0f) {
                m_aTrails[i]->SetVisible(0);
                m_afTrailTimes[i] = 0.0f;
            } else if (fTime <= 0.4f) {
                m_aTrails[i]->SetOpacity(fTime * 2.5f);
                TVector4 vPos = vCentre;
                switch (i) {
                case 1:
                    vPos.y -= 0.4f;
                    break;
                case 2:
                {
                    TVector4 vOffset = static_cast<ANTWorldEntity *>(GetEntity())->GetFacing();
                    vOffset.Multiply(-0.75f);
                    vPos.Add(vOffset);
                    break;
                }
                case 3:
                {
                    TVector4 vOffset = static_cast<ANTWorldEntity *>(GetEntity())->GetFacing();
                    vOffset.Multiply(-0.25f);
                    vPos.Add(vOffset);
                    break;
                }
                }
                m_aTrails[i]->SetPosition(vPos);
                m_aTrails[i]->SetVisible(1);
            } else {
                m_aTrails[i]->SetVisible(0);
            }
        }
    }
}

void AWeaponCleftBoyWonder::PlaceTrail(TINT a_iIndex)
{
    TVector4 vPos = static_cast<ANTWorldEntity *>(GetEntity())->GetCentre();
    TMatrix44 oMatrix = static_cast<ANTWorldEntity *>(GetEntity())->GetTransform();
    if (m_aTrails[a_iIndex]) {
        switch (a_iIndex) {
        case 0:
            oMatrix.RotateZ2(g_fPi * 0.125f);
            break;
        case 1:
            oMatrix.RotateZ2(g_fPi * 0.875f);
            vPos.y -= 0.4f;
            break;
        case 2:
            oMatrix.RotateZ2(g_fPi * 0.5f);
        {
            TVector4 vOffset = static_cast<ANTWorldEntity *>(GetEntity())->GetFacing();
            vOffset.Multiply(-0.75f);
            vPos.Add(vOffset);
            break;
        }
        case 3:
            oMatrix.RotateZ2(g_fPi * 0.5f);
        {
            TVector4 vOffset = static_cast<ANTWorldEntity *>(GetEntity())->GetFacing();
            vOffset.Multiply(-0.25f);
            vPos.Add(vOffset);
            break;
        }
        }
        oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) = vPos;
        m_aTrails[a_iIndex]->SetMatrix(oMatrix);
    }
}

void AWeaponCleftBoyWonder::FireChinShot()
{
    TMatrix44 oBone;
    TRef<AModelInstance> oChin = m_pChin->GetModelRef();
    oChin->GetBoneMatrix(m_iFingerBone, oBone);
    TVector4 vStart = oBone.GetTranslation();
    TVector4 vDirection = static_cast<ANTWorldEntity *>(m_pEntity)->GetFacing();
    ANTWorldEntity *pTarget = static_cast<ANTCharEntity *>(m_pEntity)->m_pAttackTarget;
    if (pTarget) {
        TVector4 vToTarget = pTarget->GetCentre() - vStart;
        vDirection = vToTarget;
        vDirection.Normalise();
    }
    vDirection.w = 1.0f;
    vStart.y += AGameplayData::ms_pSingleton->m_pEffects->m_fCleftShotHeight;
    TVector4 vPos;
    FindGround(vStart, vPos);
    m_pShot->StartShot(vPos, 0, 1.0f);
    vPos.y += AGameplayData::ms_pSingleton->m_pEffects->m_fCleftGroundHeight;
    vDirection.Multiply(AGameplayData::ms_pSingleton->m_pEffects->m_fCleftShotSpeed);
    AProjectileShotView *pShot = AProjectileManager::ms_pSingleton->Fire(0x16, vPos, vDirection);
    if (pShot) {
        AWeaponManager *pUpgrades = AWeaponManager::ms_pSingleton;
        TINT iWeapon = GetWeaponType();
        TFLOAT fRange;
        if (pUpgrades->GetLevel(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon) == 1)
            fRange = AGameplayData::ms_pSingleton->m_pWeapons->m_fCleftUpgradedRange;
        else
            fRange = AGameplayData::ms_pSingleton->m_pWeapons->m_fCleftRange;
        ((AProjectileCleft *)pShot)->SetUp(fRange / AGameplayData::ms_pSingleton->m_pEffects->m_fCleftShotSpeed, m_pEntity);
        ShowTrail(3);
        Rumble(1, 2, 4);
    }
}

void AWeaponCleftBoyWonder::FindGround(const TVector4 &a_rcFrom, TVector4 &a_rOut)
{
    // Two ground probes, each in its own block: the second probe's hits
    // buffer reuses the first one's frame slot once that block ends.
    {
        TFLOAT fDistance = AGameplayData::ms_pSingleton->m_pEffects->m_fCleftGroundDistance;
        ACollisionHitList oHits;
        ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(a_rcFrom, TVector4::VEC_POSY, fDistance,
                                                                           &oHits, TNULL, TNULL, 0xA, -0xB1, 0x27);
        if (pResult && (TUINT)(pResult->m_iOwnerKind - 1) <= 1 && fDistance >= 0.0f) {
            ANTWorldEntity *pGround = GetHitEntity(pResult);
            TBOOL bGround = TTRUE;
            if (!(pGround->m_ucEntityBits & 0x80))
                bGround = TFALSE;
            if (bGround) {
                TVector4 vGround = a_rcFrom + TVector4::VEC_POSY * fDistance;
                a_rOut = vGround;
                a_rOut.y += -0.02f;
                return;
            }
        }
    }
    {
        TFLOAT fDistance = AGameplayData::ms_pSingleton->m_pEffects->m_fCleftGroundDistance;
        ACollisionHitList oHits;
        if (ACollisionManager2::ms_pSingleton->CollideRay(a_rcFrom, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL,
                                                     1, -0xB1, 0x27)) {
            ACollisionHitList &rHits = oHits;
            if (rHits.Begin() != rHits.End()) {
                TVector4 vGround = a_rcFrom + TVector4::VEC_POSY * fDistance;
                a_rOut = vGround;
                a_rOut.y += -0.02f;
                return;
            }
        }
    }
    a_rOut = a_rcFrom;
}

// Copies emitted after the static initialiser.
inline TINT AWeaponCleftBoyWonder::GetWeaponType() { return 0xE; }
inline void *AWeaponCleftBoyWonder::GetWeaponModel() { return m_pChin; }

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AWeaponCleftBoyWonder_StrippedConstant()
{
    return -1.0f;
}
