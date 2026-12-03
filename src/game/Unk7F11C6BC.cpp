// Unit 0x7F11C6BC-0x7F1216B8 (was game/Unk7F11C6BC.cpp): AAbilityPod
// (include/game/AAbilityPod.h).

#include <new>
// TRenderName's inline warning is the first string after "bad_alloc" in this
// unit's .rodata.
#include "toshi/TRenderName.h"
#include "game/AAbilityPod.h"

#include "game/AApplication.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1C9FA4.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F1E6E18.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195F28.h"
#include "toshi/T2Locale.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

extern T2GlobalAllocator lbl_80197624;
extern TINT Unk7F19C85C(const char *a_szName) __asm__("fn_7F19C85C");
extern void Unk7F1CAAEC(TINT a_iUnk) __asm__("fn_7F1CAAEC");
extern TFLOAT sinf(TFLOAT a_fValue) __asm__("fn_7F312518");

extern TPString8 s_strWidth __asm__("lbl_80196DEC");
extern TPString8 s_strAbilityPodChargeDP __asm__("lbl_80196DF0");
extern TPString8 s_strAbilityPodChargeJN __asm__("lbl_80196DF4");
extern TPString8 s_strAbilityPodChargeSB __asm__("lbl_80196DF8");
extern TPString8 s_strAbilityPodChargeTT __asm__("lbl_80196DFC");
extern TPString8 s_strAbilityPodGasCloseDP __asm__("lbl_80196E00");
extern TPString8 s_strAbilityPodGasCloseJN __asm__("lbl_80196E04");
extern TPString8 s_strAbilityPodGasCloseSB __asm__("lbl_80196E08");
extern TPString8 s_strAbilityPodGasCloseTT __asm__("lbl_80196E0C");
extern TPString8 s_strAbilityPodGasCloudDP __asm__("lbl_80196E10");
extern TPString8 s_strAbilityPodGasCloudJN __asm__("lbl_80196E14");
extern TPString8 s_strAbilityPodGasCloudSB __asm__("lbl_80196E18");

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
TVector4 s_avAbilityPodColours[4];

// The constructor is still the original code: fn_7F11C754.

AAbilityPod::~AAbilityPod()
{
    if (m_pAnim1BC) {
        TUnk7F02132C::ms_pSingleton->Unk7F0218E8(m_pAnim1BC);
        m_pAnim1BC = TNULL;
    }
    if (m_pModel1C8) {
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(m_pModel1C8);
        m_pModel1C8 = TNULL;
    }
    if (m_pModel1C4) {
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(m_pModel1C4);
        m_pModel1C4 = TNULL;
    }
    if (m_pModel1C0) {
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(m_pModel1C0);
        m_pModel1C0 = TNULL;
    }
    m_oUnk268.TUnk7F1F69B8::~TUnk7F1F69B8();
    m_oUnk27C.TUnk7F1F69B8::~TUnk7F1F69B8();
    m_pStr264.Release(TNULL);
    m_pStr260.Release(TNULL);
    if (m_oUnk200.m_strUnk00.m_pPtr) {
        if (m_oUnk200.m_strUnk00.m_pPtr->DecRefCount() == 0)
            m_oUnk200.m_strUnk00.m_pPtr->Delete();
        m_oUnk200.m_strUnk00.m_pPtr = TNULL;
    }
    m_oUnk1D0.Unk7F1E1EE8(2);
    if (m_pPairs184) {
        TFree(m_pPairs184);
        m_pPairs184 = TNULL;
    }
    this->AWorldPropAnimated::~AWorldPropAnimated(); // called as a member destructor
}

void AAbilityPod::Unk7F11ED24()
{
    s_avAbilityPodColours[3] = TVector4(0.549f, 1.0f, 0.635f, 0.784f);
    s_avAbilityPodColours[0] = TVector4(0.51f, 1.0f, 0.863f, 0.784f);
    s_avAbilityPodColours[1] = TVector4(1.0f, 0.709f, 0.96f, 0.784f);
    s_avAbilityPodColours[2] = TVector4(1.0f, 0.96f, 0.745f, 0.784f);
}

void AAbilityPod::Unk7F11EE58()
{
    switch (m_iUnk190) {
    case 3:
        m_pAnimD0 = Unk7F11FC60(&s_strPickUpDP.m_oString);
        m_pModel1C8 = Unk7F11FCE4(&s_strLogoDP.m_oString);
        m_pModel1C0 = Unk7F11FCE4(&s_strTube.m_oString);
        m_pModel1C4 = Unk7F11FCE4(&s_strVolumeLight.m_oString);
        m_pAnim1BC = Unk7F11FC60(&s_strRing.m_oString);
{
            TPooledString8 *pNew = s_strAbilityPodChargeTT.m_pPtr;
            if (m_oUnk200.m_strUnk00.m_pPtr != pNew) {
                if (m_oUnk200.m_strUnk00.m_pPtr && --m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount == 0) {
                    m_oUnk200.m_strUnk00.m_pPtr->Delete();
                }
                m_oUnk200.m_strUnk00.m_pPtr = pNew;
                if (m_oUnk200.m_strUnk00.m_pPtr) {
                    ++m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount;
                }
            }
        }
        m_pStr260 = s_strAbilityPodGasCloseTT;
        m_pStr264 = s_strWidth;
        break;
    case 2:
        Unk7F086BE0(Unk7F11FC60(&s_strPickupSB.m_oString));
        m_pModel1C8 = Unk7F11FCE4(&s_strLogoSB.m_oString);
        m_pModel1C0 = Unk7F11FCE4(&s_strTubeSB.m_oString);
        m_pModel1C4 = Unk7F11FCE4(&s_strVolumeLightSB.m_oString);
        m_pAnim1BC = Unk7F11FC60(&s_strRingSB.m_oString);
{
            TPooledString8 *pNew = s_strAbilityPodGasCloseJN.m_pPtr;
            if (m_oUnk200.m_strUnk00.m_pPtr != pNew) {
                if (m_oUnk200.m_strUnk00.m_pPtr && --m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount == 0) {
                    m_oUnk200.m_strUnk00.m_pPtr->Delete();
                }
                m_oUnk200.m_strUnk00.m_pPtr = pNew;
                if (m_oUnk200.m_strUnk00.m_pPtr) {
                    ++m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount;
                }
            }
        }
        m_pStr260 = s_strAbilityPodGasCloudJN;
        m_pStr264 = s_strAbilityPodChargeJN;
        break;
    case 0:
        Unk7F086BE0(Unk7F11FC60(&s_strPickupJN.m_oString));
        m_pModel1C8 = Unk7F11FCE4(&s_strLogoJN.m_oString);
        m_pModel1C0 = Unk7F11FCE4(&s_strTubeJN.m_oString);
        m_pModel1C4 = Unk7F11FCE4(&s_strVolumeLightJN.m_oString);
        m_pAnim1BC = Unk7F11FC60(&s_strRingJN.m_oString);
{
            TPooledString8 *pNew = s_strAbilityPodGasCloseDP.m_pPtr;
            if (m_oUnk200.m_strUnk00.m_pPtr != pNew) {
                if (m_oUnk200.m_strUnk00.m_pPtr && --m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount == 0) {
                    m_oUnk200.m_strUnk00.m_pPtr->Delete();
                }
                m_oUnk200.m_strUnk00.m_pPtr = pNew;
                if (m_oUnk200.m_strUnk00.m_pPtr) {
                    ++m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount;
                }
            }
        }
        m_pStr260 = s_strAbilityPodGasCloudDP;
        m_pStr264 = s_strAbilityPodChargeDP;
        break;
    case 1:
        Unk7F086BE0(Unk7F11FC60(&s_strPickupTT.m_oString));
        m_pModel1C8 = Unk7F11FCE4(&s_strLogoTT.m_oString);
        m_pModel1C0 = Unk7F11FCE4(&s_strTubeTT.m_oString);
        m_pModel1C4 = Unk7F11FCE4(&s_strVolumeLightTT.m_oString);
        m_pAnim1BC = Unk7F11FC60(&s_strRingTT.m_oString);
{
            TPooledString8 *pNew = s_strAbilityPodGasCloseSB.m_pPtr;
            if (m_oUnk200.m_strUnk00.m_pPtr != pNew) {
                if (m_oUnk200.m_strUnk00.m_pPtr && --m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount == 0) {
                    m_oUnk200.m_strUnk00.m_pPtr->Delete();
                }
                m_oUnk200.m_strUnk00.m_pPtr = pNew;
                if (m_oUnk200.m_strUnk00.m_pPtr) {
                    ++m_oUnk200.m_strUnk00.m_pPtr->m_iRefCount;
                }
            }
        }
        m_pStr260 = s_strAbilityPodGasCloudSB;
        m_pStr264 = s_strAbilityPodChargeSB;
        break;
    }
    TUnk7F02132C::ms_pSingleton->Unk7F0215AC(m_pAnimD0);
    Unk7F11FAC4(&s_strAnimOpen.m_oString, m_pAnimD0, 0);
    Unk7F11FAC4(&s_strAnimClose.m_oString, m_pAnimD0, 0);
    m_pUnk20 = new TUnk7F068444(this, lbl_80197CF8);
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
    TUnk7F067434 *pSet = new TUnk7F067434;
    TRef<AModelInstance> oModel2(m_pAnimD0->GetModelInstance());
    m_pUnk20->m_pList = new TUnk7F067DE0;
    m_pUnk20->m_pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)oModel->m_pUnk18);
    m_pUnk20->m_pList = (TUnk7F067DE0 *)pSet;
    TRef<AModelInstance> oModel3(m_pAnimD0->GetModelInstance());
    m_oListenerD4.Connect(&oModel3->m_oEmitter8, this, ANTWorldEntityAnimated::Unk7F084F6C, 0);
    m_pModel1C8->Unk7F05C010(1);
    m_pModel1C8->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel1C8->m_uiUnk14 |= 0x10;
    m_pModel1C8->Unk7F05C808();
    m_pModel1C4->Unk7F05C808();
    m_pModel1C4->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel1C4->Unk7F05C010(1);
    m_pModel1C4->Unk7F05CEC8(0, 0);
    m_pModel1C0->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel1C0->Unk7F05C808();
    m_pModel1C0->Unk7F05C010(0);
    TRef<AModelInstance> oModel4(m_pAnim1BC->GetModelInstance());
    oModel4->Unk7F05C808();
    TRef<AModelInstance> oModel5(m_pAnim1BC->GetModelInstance());
    oModel5->Unk7F05BBDC(TMatrix44::IDENTITY);
    TRef<AModelInstance> oModel6(m_pAnim1BC->GetModelInstance());
    oModel6->Unk7F05CD80(1);
    TRef<AModelInstance> oModel7(m_pAnim1BC->GetModelInstance());
    oModel7->Unk7F05CBEC();
    Unk7F11FAC4(&s_strAnimLoop.m_oString, m_pAnim1BC, 1);
    m_oUnk1D0.Unk7F1E1F4C((TINT)(s_avAbilityPodColours[m_iUnk190].x * 255.0f) << 24 |
                        (TINT)(s_avAbilityPodColours[m_iUnk190].y * 255.0f) << 16 |
                        (TINT)(s_avAbilityPodColours[m_iUnk190].z * 255.0f) << 8);
    m_oUnk1D0.Unk7F1E1F28(3.0f);
}

void AAbilityPod::Unk7F11FAC4(TPString8 *a_pName, AAnimatableObject *a_pAnim, TINT a_iUnk)
{
    TRef<ANamedAnimationSet> oSet(a_pAnim->m_oUnk18.m_pNamedAnimationSet);
    TUnk7F022F6C *pAnimation = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_oVec.w = 1.0f;
    oVec.m_iUnk10 = a_iUnk;

    TRef<AModelInstance> oModel(a_pAnim->GetModelInstance());
    pAnimation->Unk7F02322C(a_pName, oModel->Unk7F05BBAC(), oVec);
    oSet->Unk7F023B34(pAnimation);
}

AAnimatableObject *AAbilityPod::Unk7F11FC60(TPString8 *a_pName)
{
    TUnk7F02132C *pManager = TUnk7F02132C::ms_pSingleton;
    void *pFound = pManager->Unk7F021938(a_pName);
    if (pFound == TNULL) {
        return pManager->Unk7F021524(a_pName->GetString8().m_pBuffer, (TINT)this, 0);
    }
    return pManager->Unk7F02149C(pFound, (TINT)this, 0);
}

AModelInstance *AAbilityPod::Unk7F11FCE4(TPString8 *a_pName)
{
    TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
    const TString8 *pString = *a_pName;
    return pManager->Unk7F05F25C(*pString);
}

void AAbilityPod::Unk7F11FD24(TINT a_iState)
{
    TINT iOld = m_iUnk170;
    if (a_iState != iOld) {
        switch (a_iState) {
        case 1:
            if (iOld == 0) {
                m_pAnimD0->PlayAnimation(s_strAnimOpen.m_oString);
                m_oUnk1D0.Unk7F1E1FB8();
                m_pModel1C8->Unk7F05C010(0);
                m_iUnk1B0 = iOld;
            } else {
                m_pAnim1BC->Unk7F021188(0);
                m_pAnim1BC->Unk7F020DF4(s_strAnimLoop.m_oString);
                m_pPlayer194->Unk7F084810(2, -1.0f);
                m_pPlayer194->m_oComponents.m_pMotor->Unk7F0BAC3C(0);
            }
            break;
        case 2:
            m_pAnim1BC->Unk7F021188(1);
            m_pAnim1BC->PlayAnimation(s_strAnimLoop.m_oString);
            m_pPlayer194->Unk7F084810(0x12, -1.0f);
            m_pPlayer194->m_oComponents.m_pMotor->Unk7F0BAC3C(1);
            {
                TMatrix44 oMatrix = Unk7F083F24();
                TVector4 v(0.0f, -2.0f, 0.0f, 1.0f);
                TVector4 vOut;
                TMatrix44::TransformVector(vOut, oMatrix, v);
                oMatrix.Unk7F2933F8(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    m_pStr264, vOut, TVector4::VEC_POSY, 1);
            }
            break;
        case 0:
            m_pAnimD0->PlayAnimation(s_strAnimClose.m_oString);
            m_iUnk1B4 = a_iState;
            break;
        }
        m_iUnk170 = a_iState;
        m_fUnk18C = 0.0f;
    }
}

void AAbilityPod::Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    if (a_iId == 0x75) {
        if (m_iUnk188 == 0) {
            TClass *pClass = &APlayerEntity::ms_oClass;
            if (((TObject *)a_pUnk)->GetClass()->IsA(pClass) != 0) {
                TObject &oObject = *static_cast<TObject *>(a_pUnk);
                APlayerEntity *pPlayer = static_cast<APlayerEntity *>(&static_cast<ANTWorldEntity &>(oObject));
                if (pPlayer->m_pUnk318 == m_iUnk190) {
                    m_pPlayer194 = pPlayer;
                    if (m_iUnk170 == 0)
                        Unk7F11FD24(1);
                    else if (m_iUnk170 == 1)
                        Unk7F11FD24(2);
                }
            }
        } else {
            Unk7F11FFF4();
        }
    }
}

void AAbilityPod::Unk7F11FFF4()
{
    if (m_pPlayer194 == TNULL || m_iUnk1B8 < 0)
        return;

    TUnk7F1C9FA4 *pState = new TUnk7F1C9FA4(7);
    pState->Unk7F1CAAEC(TUnk80195D14::ms_pSingleton->m_aiControllers[m_pPlayer194->m_pUnk318]);
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(pState);

    TUnk7F1CE928 *pUnk5C = pState->m_pUnk5C;
    const TWCHAR *pText = T2Locale::ms_pSingleton->GetString(m_iUnk1B8);

    TINT iKey = m_iUnk174;
    TINT iFirst = 0;
    TINT iLast = m_pPairs184->m_iCount - 1;
    TAbilityPodHintPair *pFound = m_pPairs184->m_aPairs;
    TBOOL bFound = TFALSE;
    while (iFirst <= iLast) {
        TINT iMid = (iFirst + iLast) / 2;
        TINT iMidKey = m_pPairs184->m_aPairs[iMid].m_iKey;
        if (iKey < iMidKey) {
            iLast = iMid - 1;
        } else if (iKey > iMidKey) {
            iFirst = iMid + 1;
        } else {
            while (iMid - 1 >= iFirst && m_pPairs184->m_aPairs[iMid - 1].m_iKey == iKey) {
                iMid--;
            }
            pFound = &m_pPairs184->m_aPairs[iMid];
            bFound = TTRUE;
            break;
        }
    }
    if (!bFound) {
        pFound = m_pPairs184->m_aPairs;
    }
    pUnk5C->Unk7F1CE6C4(pText, pFound->m_iValue);
}

void AAbilityPod::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    const char *pStr = TNULL;
    a_pProperties->Unk7F06A0F4(pStr, "AbilityId");
    m_iUnk174 = Unk7F19C85C(pStr);
    m_iUnk190 = TUnk80195C40::Unk7F196500(m_iUnk174);

    a_pProperties->Unk7F069ED8(pStr, "HintId");
    m_iUnk1B8 = TUnk80195F28::ms_pSingleton->Unk7F245634(pStr);

    Unk7F11EE58();
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TVector4 v;
    v.x = 0.0f;
    v.y = 2.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Unk7F082B04(v);
    Unk7F0827A0();
    Unk7F08461C(1);
}

void AAbilityPod::Unk7F084620(TFLOAT /*a_fUnk*/)
{
    TVector4 v;
    {
        AModelInstance *pModel = m_pAnimD0->GetModelInstance();
        TRef<AModelInstance> oModel;
        oModel = pModel;
        oModel->Unk7F05BF24();
    }
    m_vUnk1A0 = v;
    v.w -= 0.006f;
    m_oUnk1D0.Unk7F1E1F70(v);
    v.w -= 0.13f;
    {
        TRef<AModelInstance> oModel(m_pAnim1BC->GetModelInstance());
        oModel->Unk7F05BEC0(v);
    }
    m_pModel1C0->Unk7F05BEC0(v);
    TINT iBone;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        iBone = oModel->Unk7F05C1C0(s_strAbilityTop.m_oString.GetString8());
    }
    TMatrix44 m;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05C25C(iBone, m);
    }
    m.RotateX(-lbl_801984CC);
    m_pModel1C4->Unk7F05BBDC(m);
    m_pModel1C8->Unk7F05BBDC(m);
    AWorldPropAnimated::Unk7F084654();
}

void AAbilityPod::Unk7F083C50()
{
    m_pModel1C8->Unk7F05D8B4();
    TMatrix44 m;
    m_pModel1C8->Unk7F05BDBC(m);
    m.RotateY(-lbl_801984CC);
    m_pModel1C8->Unk7F05BBDC(m);
    AWorldPropAnimated::Unk7F083C50();
}

void AAbilityPod::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
    if ((m_ucUnkB8 & 0x10) || m_iUnk170 == 0) {
        m_oUnk268.Unk7F1F6ED4(a_fDeltaTime);
        m_oUnk27C.Unk7F1F6ED4(a_fDeltaTime);
        m_fUnk18C += a_fDeltaTime;
        m_fUnk198 += a_fDeltaTime;

        TRef<AModelInstance> oModel;
        oModel = m_pAnimD0->GetModelInstance();
        TMatrix44 mBone;
        TINT iBone = oModel->Unk7F05C1C0(s_strAbilityTop.m_oString.GetString8());
        oModel->Unk7F05C25C(iBone, mBone);
        mBone.RotateX(-lbl_801984CC);
        m_pModel1C4->Unk7F05BBDC(mBone);
        oModel = TNULL;

        TVector4 vDiff;
        vDiff.x = mBone.GetTranslation().x - m_vUnk1A0.x;
        vDiff.y = mBone.GetTranslation().y - m_vUnk1A0.y;
        vDiff.z = mBone.GetTranslation().z - m_vUnk1A0.z;
        vDiff.w = mBone.GetTranslation().w - m_vUnk1A0.w;

        if (m_pModel1C8->m_uiUnk14 & 1) {
            TFLOAT fScale = -(((sinf(m_fUnk198) + 1.0f) * 0.1875f) + -0.1f);
            TVector4 vTmp(0.0f, 0.0f, 0.0f, 1.0f);
            TVector4 vOut;
            TMatrix44::TransformVector(vOut, mBone, vTmp);
            m_pModel1C8->Unk7F05BBDC(mBone);
            m_pModel1C8->Unk7F05C5A0(((sinf(m_fUnk198 * 3.0f) + 1.0f) * 0.25f) + 0.5f);
        }

        m_pModel1C4->Unk7F05CFAC(0, 0, m_oUnk268.m_fUnk0, m_oUnk268.m_fUnk4);

        switch (m_iUnk170) {
        case 1:
            if (vDiff.y >= -1.9896696f && vDiff.y <= -0.13831878f && m_iUnk188 == 0) {
                m_pModel1C0->Unk7F05C010(1);
                TVector4 v20;
                v20.x = 1.0f;
                v20.y = 1.0f;
                v20.z = (vDiff.y - -0.13831878f) * -0.54014617f;
                v20.w = 1.0f;
                m_pModel1C0->Unk7F05BBDC(mBone);
                // color on m_oUnk1D0 from s_avAbilityPodColours
                TINT iColour = ((TINT)(s_avAbilityPodColours[m_iUnk190].x * 255.0f) << 24) |
                               ((TINT)(s_avAbilityPodColours[m_iUnk190].y * 255.0f) << 16) |
                               ((TINT)(s_avAbilityPodColours[m_iUnk190].z * 255.0f) << 8) |
                               ((TINT)(v20.z * s_avAbilityPodColours[m_iUnk190].w * 255.0f));
                m_oUnk1D0.Unk7F1E1F4C(iColour);
                m_pModel1C4->Unk7F05C5A0(1.0f - v20.z);
            }

            if (m_fUnk18C >= 0.15f && m_iUnk1B0 == 0) {
                TMatrix44 oMatrix = Unk7F083F24();
                TVector4 v(0.0f, -0.35f, 0.0f, 1.0f);
                TVector4 vOut;
                TMatrix44::TransformVector(vOut, oMatrix, v);
                oMatrix.Unk7F2933F8(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    m_pStr260, vOut, TVector4::VEC_NEGY, 1);
                m_iUnk1B0 = 1;
            }

            if (m_fUnk18C >= 10.0f && Unk7F121040() == TFALSE) {
                Unk7F11FD24(0);
            } else if (m_iUnk188 == 1 && Unk7F121040() == TFALSE) {
                Unk7F11FD24(0);
            }
            break;
        case 2:
            if (m_pPlayer194->Unk7F086264() == 0) {
                Unk7F11FD24(1);
            } else if (!(m_fUnk18C < 0.15f)) {
                m_iUnk188 = 1;
                {
                    T2GenericSList::Node *pNode = m_oList.Begin();
                    T2GenericSList::Node *pEnd = m_oList.End();
                    while (pNode != pEnd) {
                        ANTWorldEntity *pEnt = ((TUnk7F13F218Node *)pNode)->m_pUnk4;
                        if (pEnt) {
                            typedef void (*Fn)(void *, ANTWorldEntity *, TINT);
                            TUINT8 *vt = *(TUINT8 **)pEnt;
                            TINT adj = *(TINT *)(vt + 0x158);
                            Fn fn = *(Fn *)(vt + 0x15C);
                            fn((TUINT8 *)pEnt + adj, this, 0);
                        }
                        pNode = pNode->Next();
                    }
                }
                Unk7F11FFF4();
                TUnk80195C40::ms_pSingleton->Unk7F194F78(m_iUnk174, m_iUnk190, 1);
                Unk7F11FD24(1);
            }
            break;
        case 0:
            if (!(vDiff.y > -0.13831878f) && !(vDiff.y < -1.9896696f)) {
                TFLOAT fZ = (vDiff.y - -0.13831878f) * -0.54014617f;
                TVector4 v20;
                v20.x = 1.0f;
                v20.y = 1.0f;
                v20.z = fZ;
                v20.w = 1.0f;
                m_pModel1C0->Unk7F05C010(1);
                m_pModel1C0->Unk7F05BBDC(mBone);
                TINT iColour = ((TINT)(s_avAbilityPodColours[m_iUnk190].x * 255.0f) << 24) |
                               ((TINT)(s_avAbilityPodColours[m_iUnk190].y * 255.0f) << 16) |
                               ((TINT)(s_avAbilityPodColours[m_iUnk190].z * 255.0f) << 8) |
                               ((TINT)(fZ * s_avAbilityPodColours[m_iUnk190].w * 255.0f));
                m_oUnk1D0.Unk7F1E1F4C(iColour);
                m_pModel1C4->Unk7F05C5A0(1.0f - fZ);
                m_pModel1C0->Unk7F05CFAC(0, 0, m_oUnk27C.m_fUnk0, m_oUnk27C.m_fUnk4);
                if (m_iUnk188 == 0)
                    m_pModel1C4->Unk7F05C5A0(1.0f - fZ);
            } else {
                m_pModel1C8->Unk7F05C010(m_iUnk188 ^ 1);
                m_pModel1C0->Unk7F05C010(0);
                m_oUnk1D0.Unk7F1E201C();
            }

            if (m_fUnk18C >= 0.85f && m_iUnk1B4 == 0) {
                TMatrix44 oMatrix = Unk7F083F24();
                TVector4 v(0.0f, -0.35f, 0.0f, 1.0f);
                TVector4 vOut;
                TMatrix44::TransformVector(vOut, oMatrix, v);
                oMatrix.Unk7F2933F8(TVector4::VEC_NEGY, TVector4::VEC_NEGY);
                m_oUnk200.Unk7F1E6E70(oMatrix);
                m_iUnk1B4 = 1;
            }
            break;
        }

        m_pModel1C0->Unk7F05CFAC(0, 0, m_oUnk27C.m_fUnk0, m_oUnk27C.m_fUnk4);
    }
}

TBOOL AAbilityPod::Unk7F08469C()
{
    TBOOL bResult = 0;
    if (m_iUnk170 == 0)
        bResult = (m_pAnimD0->Unk7F020E64(s_strAnimClose.m_oString) == 0);
    return bResult;
}

TBOOL AAbilityPod::Unk7F120FA8()
{
    TBOOL bResult = 0;
    if (m_iUnk170 == 1)
        bResult = (m_pAnimD0->Unk7F020E64(s_strAnimOpen.m_oString) == 0);
    return bResult;
}

TBOOL AAbilityPod::Unk7F120FF0()
{
    TBOOL bResult = 0;
    if (m_iUnk170 == 1)
        bResult = (m_pAnimD0->Unk7F020E64(s_strAnimLoop.m_oString) == 0);
    return bResult;
}

TINT AAbilityPod::Unk7F121038()
{
    return m_iUnk188;
}

TBOOL AAbilityPod::Unk7F121040()
{
    return (TUnk80195D14::ms_pSingleton->Unk7F1C67D4(m_vTranslation, 0, 0, m_fUnk80) != TNULL);
}

TVector4 AAbilityPod::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    TVector4 oOut;
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(a_pMotor->m_pUnk0C);
    if ((m_iUnk170 == 0 && m_pAnimD0->Unk7F020E64(s_strAnimClose.m_oString) == 0) ||
        (m_pPlayer194 != TNULL && pOwner == static_cast<ANTWorldEntity *>(m_pPlayer194))) {
        oOut.x = 0.0f;
        oOut.y = 0.0f;
        oOut.z = 1.0f;
        oOut.w = 1.0f;
        return oOut;
    }
    if (a_rcVec.y >= 0.95f) {
        AMotorComponent *pOther = static_cast<AMotorComponent *>(a_pMotor->m_pUnk0C);
        oOut.Multiply(a_rcVec, pOther->Unk11());
        return oOut;
    }
    TVector4 v;
    v.x = pOwner->m_vTranslation.x - m_vTranslation.x;
    v.y = pOwner->m_vTranslation.y - m_vTranslation.y;
    v.z = pOwner->m_vTranslation.z - m_vTranslation.z;
    v.w = pOwner->m_vTranslation.w - m_vTranslation.w;
    v.NormaliseXZ();
    oOut.Multiply(v, 4.0f);
    return oOut;
}
