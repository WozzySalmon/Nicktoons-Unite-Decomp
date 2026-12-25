// Unit 0x7F11C6BC-0x7F1216B8 (was game/AAbilityPod.cpp): AAbilityPod
// (include/game/AAbilityPod.h).

#include <new>
// TRenderName's inline warning is the first string after "bad_alloc" in this
// unit's .rodata, then TTextureFactory's two HAL names.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAbilityPod.h"

#include "game/AApplication.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/AInGameMainMenuStateView.h"
#include "game/ATimmyWeapon.h"
#include "game/AParticleBurst.h"
#include "game/ALinearPair.h"
#include "game/AWeaponManager.h"
#include "game/APlayerManager.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/T2Locale.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TColor.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

extern T2GlobalAllocator g_oGlobalAllocator;
extern TINT GetWeaponByName(const char *a_szName) __asm__("GetWeaponByName__FPCc");
extern void SetMenuInputEvent(TINT a_iUnk) __asm__("SetInputEvent__20AInGameMainMenuStatePv");
extern TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");

extern TPString8 s_strWidth __asm__("g_strAbilityPodChargeDp");
extern TPString8 s_strAbilityPodChargeDP __asm__("g_strAbilityPodChargeJn");
extern TPString8 s_strAbilityPodChargeJN __asm__("g_strAbilityPodChargeSb");
extern TPString8 s_strAbilityPodChargeSB __asm__("g_strAbilityPodChargeTt");
extern TPString8 s_strAbilityPodChargeTT __asm__("g_strAbilityPodGasCloseDp");
extern TPString8 s_strAbilityPodGasCloseDP __asm__("g_strAbilityPodGasCloseJn");
extern TPString8 s_strAbilityPodGasCloseJN __asm__("g_strAbilityPodGasCloseSb");
extern TPString8 s_strAbilityPodGasCloseSB __asm__("g_strAbilityPodGasCloseTt");
extern TPString8 s_strAbilityPodGasCloseTT __asm__("g_strAbilityPodGasCloudDp");
extern TPString8 s_strAbilityPodGasCloudDP __asm__("g_strAbilityPodGasCloudJn");
extern TPString8 s_strAbilityPodGasCloudJN __asm__("g_strAbilityPodGasCloudSb");
extern TPString8 s_strAbilityPodGasCloudSB __asm__("g_strAbilityPodGasCloudTt");

TDEFINE_CLASS(AAbilityPod, AWorldPropAnimated, 0x10000, 16);

static TPString8Static s_strAbility = "Ability";
static TPString8Static s_strAbilityTop = "abilitytop";
static TPString8Static s_strAnimOpen = "anim_open";
static TPString8Static s_strAnimClose = "anim_close";
static TPString8Static s_strAnimLoop = "anim_loop";
static TPString8Static s_strRing = "abilitypickupring";
static TPString8Static s_strRingSB = "abilitypickupringSB";
static TPString8Static s_strRingTT = "abilitypickupringTT";
static TPString8Static s_strRingJN = "abilitypickupringJN";
static TPString8Static s_strVolumeLight = "abilitypickupvolumelight";
static TPString8Static s_strVolumeLightSB = "abilitypickupvolumelightSB";
static TPString8Static s_strVolumeLightTT = "abilitypickupvolumelightTT";
static TPString8Static s_strVolumeLightJN = "abilitypickupvolumelightJN";
static TPString8Static s_strTube = "AbilityPickupTube";
static TPString8Static s_strTubeSB = "AbilityPickupTubeSB";
static TPString8Static s_strTubeTT = "AbilityPickupTubeTT";
static TPString8Static s_strTubeJN = "AbilityPickupTubeJN";
static TPString8Static s_strPickUpDP = "AbilityPickUp_DP";
static TPString8Static s_strPickupSB = "AbilityPickup_SB";
static TPString8Static s_strPickupTT = "AbilityPickup_TT";
static TPString8Static s_strPickupJN = "AbilityPickup_JN";
static TPString8Static s_strLogoDP = "AbilityPickUpLogoDP";
static TPString8Static s_strLogoSB = "AbilityPickUpLogoSB";
static TPString8Static s_strLogoTT = "AbilityPickUpLogoTT";
static TPString8Static s_strLogoJN = "AbilityPickUpLogoJN";

// The four character colours, indexed by the ability group. The first entry
// is the last one in memory, as in the original.
TVector4 s_avAbilityPodColours[4] __attribute__((aligned(16)));

AAbilityPod::AAbilityPod()
    : m_iPickupState(0), m_oHints(10, 0), m_iForAnyPlayer(0), m_fPodTime(0.0f), m_fBobTime(0.0f), m_iOldStateHidden(0), m_iNewStateShown(1),
      m_iHintID(0), m_oGasBurst(s_strAbilityPodGasCloudDP, 0x20, 0.0f), m_oGlowScroll(0.1f, 0.0f), m_oScroll(0.1f, 0.0f)
{
    AddHint(9, 0x83);
    AddHint(10, 0x84);
    AddHint(11, 0x85);
    AddHint(13, 0x86);
    AddHint(14, 0x87);
    AddHint(15, 0x88);
    AddHint(1, 0x89);
    AddHint(2, 0x8A);
    AddHint(3, 0x8B);
    AddHint(5, 0x8C);
    AddHint(6, 0x8D);
    AddHint(4, 0x8E);
    InitColours();
}

AAbilityPod::~AAbilityPod()
{
    if (m_pAnim1BC) {
        AAnimatableObjectManager::ms_pSingleton->DestroyObject(m_pAnim1BC);
        m_pAnim1BC = TNULL;
    }
    if (m_pModel1C8) {
        AModelManager::ms_pSingleton->DestroyInstance(m_pModel1C8);
        m_pModel1C8 = TNULL;
    }
    if (m_pModel1C4) {
        AModelManager::ms_pSingleton->DestroyInstance(m_pModel1C4);
        m_pModel1C4 = TNULL;
    }
    if (m_pModel1C0) {
        AModelManager::ms_pSingleton->DestroyInstance(m_pModel1C0);
        m_pModel1C4 = TNULL; // sic: the original clears 0x1C4 again
    }
}

void AAbilityPod::InitColours()
{
    s_avAbilityPodColours[3] = TVector4(0.549f, 1.0f, 0.635f, 0.784f);
    s_avAbilityPodColours[0] = TVector4(0.51f, 0.863f, 1.0f, 0.784f);
    s_avAbilityPodColours[1] = TVector4(1.0f, 0.709f, 0.96f, 0.784f);
    s_avAbilityPodColours[2] = TVector4(1.0f, 0.96f, 0.745f, 0.784f);
}

void AAbilityPod::CreateModels()
{
    switch (m_iAbilityOwner) {
    case 3:
        SetAnimatable(CreateAnimatedModel(&s_strPickUpDP.m_oString));
        m_pModel1C8 = CreatePlainModel(&s_strLogoDP.m_oString);
        m_pModel1C0 = CreatePlainModel(&s_strTube.m_oString);
        m_pModel1C4 = CreatePlainModel(&s_strVolumeLight.m_oString);
        m_pAnim1BC = CreateAnimatedModel(&s_strRing.m_oString);
        m_oGasBurst.m_strEffect = s_strAbilityPodChargeTT;
        m_pStr260 = s_strAbilityPodGasCloseTT;
        m_pStr264 = s_strWidth;
        break;
    case 2:
        SetAnimatable(CreateAnimatedModel(&s_strPickupSB.m_oString));
        m_pModel1C8 = CreatePlainModel(&s_strLogoSB.m_oString);
        m_pModel1C0 = CreatePlainModel(&s_strTubeSB.m_oString);
        m_pModel1C4 = CreatePlainModel(&s_strVolumeLightSB.m_oString);
        m_pAnim1BC = CreateAnimatedModel(&s_strRingSB.m_oString);
        m_oGasBurst.m_strEffect = s_strAbilityPodGasCloseJN;
        m_pStr260 = s_strAbilityPodGasCloudJN;
        m_pStr264 = s_strAbilityPodChargeJN;
        break;
    case 0:
        SetAnimatable(CreateAnimatedModel(&s_strPickupJN.m_oString));
        m_pModel1C8 = CreatePlainModel(&s_strLogoJN.m_oString);
        m_pModel1C0 = CreatePlainModel(&s_strTubeJN.m_oString);
        m_pModel1C4 = CreatePlainModel(&s_strVolumeLightJN.m_oString);
        m_pAnim1BC = CreateAnimatedModel(&s_strRingJN.m_oString);
        m_oGasBurst.m_strEffect = s_strAbilityPodGasCloseDP;
        m_pStr260 = s_strAbilityPodGasCloudDP;
        m_pStr264 = s_strAbilityPodChargeDP;
        break;
    case 1:
        SetAnimatable(CreateAnimatedModel(&s_strPickupTT.m_oString));
        m_pModel1C8 = CreatePlainModel(&s_strLogoTT.m_oString);
        m_pModel1C0 = CreatePlainModel(&s_strTubeTT.m_oString);
        m_pModel1C4 = CreatePlainModel(&s_strVolumeLightTT.m_oString);
        m_pAnim1BC = CreateAnimatedModel(&s_strRingTT.m_oString);
        m_oGasBurst.m_strEffect = s_strAbilityPodGasCloseSB;
        m_pStr260 = s_strAbilityPodGasCloudSB;
        m_pStr264 = s_strAbilityPodChargeSB;
        break;
    }
    AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
    AddPodAnimation(&s_strAnimOpen.m_oString, m_pAnimatable, 0);
    AddPodAnimation(&s_strAnimClose.m_oString, m_pAnimatable, 0);
    m_pCollision = new ACollisionObject(this, g_uiSolidCollisionFlags);
    ACollisionModelSet *pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
    if (pSet) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
        m_pCollision->m_pList = pList;
    }
    {
        TRef<AModelInstance> oModel = m_pAnimatable->GetModelRef();
        m_oEventListener.Connect(&oModel->m_oEmitter8, this, ANTWorldEntityAnimated::ModelEventCallback, 0);
    }
    m_pModel1C8->SetVisible(1);
    m_pModel1C8->SetMatrix(TMatrix44::IDENTITY);
    m_pModel1C8->m_iFlags |= 0x10;
    m_pModel1C8->SetBlendModeAlpha();
    m_pModel1C4->SetBlendModeAlpha();
    m_pModel1C4->SetMatrix(TMatrix44::IDENTITY);
    m_pModel1C4->SetVisible(1);
    m_pModel1C4->SetUVWrap(0, 0);
    m_pModel1C0->SetMatrix(TMatrix44::IDENTITY);
    m_pModel1C0->SetBlendModeAlpha();
    m_pModel1C0->SetVisible(0);
    m_pAnim1BC->GetModelRef()->SetBlendModeAlpha();
    m_pAnim1BC->GetModelRef()->SetMatrix(TMatrix44::IDENTITY);
    m_pAnim1BC->GetModelRef()->SetFXMaterialFlag(1);
    m_pAnim1BC->GetModelRef()->SetBlendModeByClass();
    AddPodAnimation(&s_strAnimLoop.m_oString, m_pAnim1BC, 1);
    TVector4 vColour = s_avAbilityPodColours[m_iAbilityOwner];
    m_oGlow.SetColour((TINT)(vColour.x * 255.0f) << 24 | (TINT)(vColour.y * 255.0f) << 16 |
                          (TINT)(vColour.z * 255.0f) << 8);
    m_oGlow.SetSize(3.0f);
}

void AAbilityPod::AddPodAnimation(TPString8 *a_pName, AAnimatableObject *a_pAnim, TINT a_iUnk)
{
    ANamedAnimationSet *pSet = a_pAnim->m_oAnimations.GetNamedAnimationSet();
    ANamedAnimation *pAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = a_iUnk;

    pAnimation->Create(a_pName, a_pAnim->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(pAnimation);
}

AAnimatableObject *AAbilityPod::CreateAnimatedModel(TPString8 *a_pName)
{
    AAnimatableObjectManager *pManager = AAnimatableObjectManager::ms_pSingleton;
    void *pFound = pManager->FindType(a_pName);
    if (pFound == TNULL) {
        return pManager->CreateObjectFromModel(a_pName->GetString8().m_pBuffer, (TINT)this, 0);
    }
    return pManager->CreateObjectFromType(pFound, (TINT)this, 0);
}

AModelInstance *AAbilityPod::CreatePlainModel(TPString8 *a_pName)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    const TString8 *pString = *a_pName;
    return pManager->CreateInstance(*pString);
}

void AAbilityPod::SetPodState(TINT a_iState)
{
    TINT iOld = m_iPickupState;
    if (a_iState != iOld) {
        switch (a_iState) {
        case 1:
            if (iOld == 0) {
                m_pAnimatable->PlayAnimation(s_strAnimOpen.m_oString);
                m_oGlow.Start();
                m_pModel1C8->SetVisible(0);
                m_iOldStateHidden = iOld;
            } else {
                m_pAnim1BC->SetVisible(0);
                m_pAnim1BC->StopAnimation(s_strAnimLoop.m_oString);
                m_pPlayer194->SetState(2, -1.0f);
                m_pPlayer194->m_oComponents.m_pMotor->SetSlidingDisabled(false);
            }
            break;
        case 2:
            m_pAnim1BC->SetVisible(1);
            m_pAnim1BC->PlayAnimation(s_strAnimLoop.m_oString);
            m_pPlayer194->SetState(0x12, -1.0f);
            m_pPlayer194->m_oComponents.m_pMotor->SetSlidingDisabled(true);
            {
                TMatrix44 oMatrix = GetTransform();
                oMatrix.Translate(0.0f, -2.0f, 0.0f);
                oMatrix.LookAtDirection(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                AParticleManager::ms_pSingleton->StartEffect(
                    m_pStr264, oMatrix.GetTranslation(), TVector4::VEC_POSY, 1);
            }
            break;
        case 0:
            m_pAnimatable->PlayAnimation(s_strAnimClose.m_oString);
            m_iNewStateShown = a_iState;
            break;
        }
        m_iPickupState = a_iState;
        m_fPodTime = 0.0f;
    }
}

void AAbilityPod::HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    if (a_iId == 0x75) {
        if (m_iForAnyPlayer == 0) {
            TClass *pClass = &APlayerEntity::ms_oClass;
            if (((TObject *)a_pUnk)->GetClass()->IsA(pClass) != 0) {
                TObject &oObject = *static_cast<TObject *>(a_pUnk);
                APlayerEntity *pPlayer = static_cast<APlayerEntity *>(&static_cast<ANTWorldEntity &>(oObject));
                if (pPlayer->m_iPlayerIndex == m_iAbilityOwner) {
                    m_pPlayer194 = pPlayer;
                    if (m_iPickupState == 0)
                        SetPodState(1);
                    else if (m_iPickupState == 1)
                        SetPodState(2);
                }
            }
        } else {
            ShowPodMessage();
        }
    }
}

void AAbilityPod::ShowPodMessage()
{
    if (m_pPlayer194 == TNULL || m_iHintID < 0)
        return;

    AInGameMainMenuStateView *pState = new AInGameMainMenuStateView(7);
    pState->SetMenuInputEvent(APlayerManager::ms_pSingleton->m_aiControllers[m_pPlayer194->m_iPlayerIndex]);
    AGameStateController::ms_pSingleton->PushState(pState);

    AInGameMessageScreenView *pUnk5C = pState->m_pMessageScreen;
    const TWCHAR *pText = T2Locale::ms_pSingleton->GetString(m_iHintID);

    AAbilityPodHints::Iterator it = m_oHints.FindKey(m_iAbility);
    pUnk5C->ShowMessageWithHint(pText, it->m_Value);
}

void AAbilityPod::ProcessParams(AEntityParams *a_pProperties)
{
    const char *pAbility;
    a_pProperties->GetValue(pAbility, "Ability");
    m_iAbility = GetWeaponByName(pAbility);
    m_iAbilityOwner = AWeaponManager::GetWeaponOwner(m_iAbility);

    const char *pHint;
    a_pProperties->GetString(pHint, "HintID");
    m_iHintID = ALocaleEnumMap::ms_pSingleton->FindName(pHint);

    CreateModels();
    AWorldPropAnimated::ProcessParams(a_pProperties);

    // Only x, y and z are set.
    TVector4 vColour;
    vColour.x = 1.0f;
    vColour.y = 1.2f;
    vColour.z = 1.0f;
    SetHalfSize(vColour);
    UpdateRadius();
    SetVisible(1);
}

void AAbilityPod::PostCreate()
{
    TVector4 v;
    m_pAnimatable->GetModelRef()->GetModelPosition(v);
    m_vUsePosition = v;
    v.y -= 0.006f;
    m_oGlow.SetPosition(v);
    v.y -= 0.13f;
    m_pAnim1BC->GetModelRef()->SetPosition(v);
    m_pModel1C0->SetPosition(v);
    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(*s_strAbilityTop.m_oString);
    TMatrix44 m;
    m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, m);
    m.RotateX(-g_fHalfPi);
    m_pModel1C4->SetMatrix(m);
    m_pModel1C8->SetMatrix(m);
    AWorldPropAnimated::PostCreate();
}

void AAbilityPod::PreRenderUpdate()
{
    m_pModel1C8->UpdateBillboard();
    TMatrix44 m;
    m_pModel1C8->GetMatrix(m);
    m.RotateY(-g_fHalfPi);
    m_pModel1C8->SetMatrix(m);
    AWorldPropAnimated::PreRenderUpdate();
}

void AAbilityPod::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);
    if ((m_ucEntityBits & 0x10) || m_iPickupState == 0) {
        m_oGlowScroll.Update(a_fDeltaTime);
        m_oScroll.Update(a_fDeltaTime);
        m_fPodTime += a_fDeltaTime;
        m_fBobTime += a_fDeltaTime;

        TINT iBone = m_pAnimatable->GetModelRef()->GetBone(*s_strAbilityTop.m_oString);
        TMatrix44 mBone;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(iBone, mBone);
        mBone.RotateX(-g_fHalfPi);
        m_pModel1C4->SetMatrix(mBone);

        TVector4 vDiff = mBone.GetTranslation();
        vDiff -= m_vUsePosition;

        if (m_pModel1C8->m_iFlags & 1) {
            mBone.Translate(0.0f, -((sinf(m_fBobTime) + 1.0f) * 0.1875f + -0.1f), 0.0f);
            m_pModel1C8->SetMatrix(mBone);
            m_pModel1C8->SetOpacity((sinf(m_fBobTime * 3.0f) + 1.0f) * 0.25f + 0.5f);
        }

        m_pModel1C4->SetFXMeshValues(m_oGlowScroll.GetValue1(), 0, m_oGlowScroll.GetValue2(), 0);

        switch (m_iPickupState) {
        case 1:
            if (vDiff.y > -1.9896696f && vDiff.y < -0.13831878f && m_iForAnyPlayer == 0) {
                m_pModel1C0->SetVisible(1);
                TFLOAT fScale = (vDiff.y - -0.13831878f) * -0.5401462f;
                m_pModel1C0->SetScale(TVector4(1.0f, 1.0f, fScale, 1.0f));
                m_pModel1C4->SetOpacity(1.0f - fScale);
                TVector4 vColour = s_avAbilityPodColours[m_iAbilityOwner];
                m_oGlow.SetColour(Unk7F211480Colour(vColour.x, vColour.y, vColour.z, fScale * vColour.w));
            }

            if (m_fPodTime > 0.15f && m_iOldStateHidden == 0) {
                TMatrix44 oMatrix = GetTransform();
                oMatrix.Translate(0.0f, -0.35f, 0.0f);
                oMatrix.LookAtDirection(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                AParticleManager::ms_pSingleton->StartEffect(m_pStr260, oMatrix.GetTranslation(), TVector4::VEC_NEGY, 1);
                m_iOldStateHidden = 1;
            }

            if (m_fPodTime > 10.0f && !IsPlayerNear())
                SetPodState(0);
            else if (m_iForAnyPlayer == 1 && !IsPlayerNear())
                SetPodState(0);

            m_pModel1C0->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 0);
            break;
        case 2:
            if (!m_pPlayer194->IsPlayerControlled()) {
                SetPodState(1);
            } else if (m_fPodTime > 3.0f) {
                m_iForAnyPlayer = 1;
                // Every target but the first (the original advances the
                // iterator once before the loop's first test).
                List::Iterator it = m_oList.Begin();
                List::Iterator itEnd = m_oList.End();
                for (it++; it != itEnd; it++) {
                    if (it->m_pEntity)
                        it->m_pEntity->OnTriggered(this, TNULL);
                }
                ShowPodMessage();
                AWeaponManager::ms_pSingleton->SetUnlocked(m_iAbility, m_iAbilityOwner, 1);
                SetPodState(1);
            }
            m_pModel1C0->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 0);
            break;
        case 0:
            if (vDiff.y < -0.13831878f && vDiff.y >= -1.9896696f) {
                TFLOAT fScale = (vDiff.y - -0.13831878f) * -0.5401462f;
                m_pModel1C0->SetScale(TVector4(1.0f, 1.0f, fScale, 1.0f));
                TVector4 vColour = s_avAbilityPodColours[m_iAbilityOwner];
                m_oGlow.SetColour(Unk7F211480Colour(vColour.x, vColour.y, vColour.z, fScale * vColour.w));
                m_pModel1C0->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 0);
                if (m_iForAnyPlayer == 0)
                    m_pModel1C4->SetOpacity(1.0f - fScale);
            } else {
                m_pModel1C8->SetVisible(m_iForAnyPlayer ^ 1);
                m_pModel1C0->SetVisible(0);
                m_oGlow.Stop();
            }

            if (m_fPodTime > 0.85f && m_iNewStateShown == 0) {
                TMatrix44 oMatrix = GetTransform();
                oMatrix.Translate(0.0f, -0.35f, 0.0f);
                oMatrix.LookAtDirection(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                m_oGasBurst.StartDelayed(oMatrix);
                m_iNewStateShown = 1;
            }
            break;
        }
    }
}

TBOOL AAbilityPod::CanInteract()
{
    TBOOL bResult = 0;
    if (m_iPickupState == 0)
        bResult = (m_pAnimatable->IsPlayingAnimation(s_strAnimClose.m_oString) == 0);
    return bResult;
}

TBOOL AAbilityPod::IsOpen()
{
    TBOOL bResult = 0;
    if (m_iPickupState == 1)
        bResult = (m_pAnimatable->IsPlayingAnimation(s_strAnimOpen.m_oString) == 0);
    return bResult;
}

TBOOL AAbilityPod::IsLoopDone()
{
    TBOOL bResult = 0;
    if (m_iPickupState == 1)
        bResult = (m_pAnimatable->IsPlayingAnimation(s_strAnimLoop.m_oString) == 0);
    return bResult;
}

TINT AAbilityPod::IsForAnyPlayer()
{
    return m_iForAnyPlayer;
}

TBOOL AAbilityPod::IsPlayerNear()
{
    return (APlayerManager::ms_pSingleton->GetClosestPlayerWithin(m_vTranslation, 0, 0, m_fEntityRadius) != TNULL);
}

TVector4 AAbilityPod::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if ((m_iPickupState == 0 && m_pAnimatable->IsPlayingAnimation(s_strAnimClose.m_oString) == 0) ||
        (m_pPlayer194 != TNULL && static_cast<ANTWorldEntity *>(a_pMotor->m_pOwner) == static_cast<ANTWorldEntity *>(m_pPlayer194)))
        return TVector4(0.0f, 0.0f, 0.0f, 1.0f);
    if (a_rcVec.y > 0.95f) {
        TVector4 v = static_cast<ANTWorldEntity *>(a_pMotor->m_pOwner)->GetTranslation() - GetTranslation();
        v.NormaliseXZ();
        return v * 4.0f;
    }
    return a_rcVec * a_pMotor->GetCurrentSpeed();
}

// A stripped function's constant (-1.0) after GetReactionForce's.
static TSTRIPPED TFLOAT AAbilityPod_StrippedMinusOne() { return -1.0f; }
