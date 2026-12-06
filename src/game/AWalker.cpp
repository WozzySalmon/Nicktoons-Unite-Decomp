// Unit 0x7F0F25A8-0x7F0F5D60: AWalker (include/game/AWalker.h), the walking
// boss. Its two shockwaves, shield, attack states and four teleport points
// are driven by a state machine in slot 11.

#include "game/AWalker.h"
#include "game/TUnk7F022F6C.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/AEntityHash.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AWalkerSchedule.h"
#include "game/AModelInstance.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/AAIPathFinder.h"
#include "game/AShield.h"
#include "game/TUnk7F02496C.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk7F076068.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195D48.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk7F01F154.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk7F0F5A7C.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TRefCounted.h"
#include "toshi/TRandom.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"

extern TPString8 lbl_801972C8 __asm__("lbl_801972C8");
extern TPString8 lbl_801972DC __asm__("lbl_801972DC");
extern TPString8 lbl_801972D4 __asm__("lbl_801972D4");
extern TPString8 lbl_801972D8 __asm__("lbl_801972D8");
extern TPString8 lbl_801972E0 __asm__("lbl_801972E0");
extern TPString8 lbl_801972E4 __asm__("lbl_801972E4");
extern TPString8 lbl_801972E8 __asm__("lbl_801972E8");
extern TPString8 lbl_80197160 __asm__("lbl_80197160");
extern TPString8 lbl_8019715C __asm__("lbl_8019715C");
extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");
extern TPString8 lbl_80197278 __asm__("lbl_80197278");
extern TPString8 lbl_80196F7C __asm__("lbl_80196F7C");
extern TPString8 lbl_801970A0 __asm__("lbl_801970A0");
extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern TPString8 lbl_80196BE0 __asm__("lbl_80196BE0");
extern TPString8 lbl_80196BEC __asm__("lbl_80196BEC");
extern TPString8 lbl_80196C04 __asm__("lbl_80196C04");
extern TPString8 lbl_80196C78 __asm__("lbl_80196C78");
extern TPString8 lbl_80196D60 __asm__("lbl_80196D60");
extern TPString8 lbl_80196D9C __asm__("lbl_80196D9C");
extern TPString8 lbl_80197040 __asm__("lbl_80197040");
extern TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern const TINT lbl_80197CFC __asm__("lbl_80197CFC");
extern const TINT lbl_80197CF8 __asm__("lbl_80197CF8");

static void Unk7F5A44(void *a_pArg);

TBOOL Unk7F0776EC(TINT a_iState) __asm__("fn_7F0776EC");

TDEFINE_CLASS(AWalker, AEnemyBoss, 0x10000, 16);

// A wrapper with the bone name as a literal; the model call is fn_7F05C1C0.
static inline TINT GetBoneIndex(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName);
    return a_pModel->Unk7F05C1C0(sName);
}

// Adds the reference while the model is used, as TRef does.
static inline TRef<AModelInstance> GetModel(ANTCharEntity *a_pChar)
{
    return a_pChar->m_pAnimD0->GetModelRef();
}

AWalker::AWalker()
    : AEnemyBoss(lbl_801972C8)
    , m_oUnk6F0(TString8("fx_walkerfastattack"), TString8("fx_walkerfastattackadd"), lbl_80197040, 1.5f, 2.5f, 0.57f)
    , m_oUnkAD0(lbl_801972DC, g_pUnk80195B1C->m_pUnk10->m_fUnk04)
{
    m_iUnkA74 = 0;
    m_iUnkA50 = 0;
    m_iUnkA54 = 0;
    m_iUnkA6C = 0;
    m_iUnkA70 = 0;
    m_fUnkA7C = -1.0f;
    m_fUnkA78 = -1.0f;

    static_cast<ANTCharEntity *>(this)->ANTWorldEntityAnimated::Unk7F08461C(1);
    static_cast<ANTCharEntity *>(this)->Unk7F079494();
    static_cast<ANTCharEntity *>(this)->Unk7F079564();
    static_cast<ANTCharEntity *>(this)->Unk7F082720();
    static_cast<ANTCharEntity *>(this)->Unk7F07A5C4(0);
    TVector4 oColour(0.4f, 1.2f, 0.4f, 1.0f);
    static_cast<ANTCharEntity *>(this)->Unk7F082B04(oColour);

    T2GenericSList::Node *pNode = static_cast<ANTCharEntity *>(this)->m_oComponentList.m_oRoot.Next();
    T2GenericSList::Node *pEnd = &static_cast<ANTCharEntity *>(this)->m_oComponentList.m_oRoot;
    AAIPathFinder *pFinder = TNULL;
    while (pNode != pEnd) {
        pFinder = static_cast<AAIPathFinder *>(static_cast<ANTEntityComponent *>(pNode));
        if (pFinder->GetClass()->IsA(&AAIPathFinder::ms_oClass))
            break;
        pNode = pNode->Next();
    }
    pFinder->m_iUnk1C = 4;

    static_cast<ANTCharEntity *>(this)->m_fUnk158 = g_pUnk80195B1C->m_pUnk4->m_fUnk04;
    static_cast<ANTCharEntity *>(this)->m_fUnk15C = g_pUnk80195B1C->m_pUnk4->m_fUnkC;
    static_cast<ANTCharEntity *>(this)->m_iUnk17C = g_pUnk80195B1C->m_pUnk4->m_fUnk04;
    m_iUnk180 = g_pUnk80195B1C->m_pUnk4->m_fUnk04;
    static_cast<ANTCharEntity *>(this)->m_iUnk164 = 5;

    pNode = static_cast<ANTCharEntity *>(this)->m_oComponentList.m_oRoot.Next();
    AMotorComponent *pMotor = TNULL;
    while (pNode != pEnd) {
        pMotor = static_cast<AMotorComponent *>(static_cast<ANTEntityComponent *>(pNode));
        if (pMotor->GetClass()->IsA(&AMotorComponent::ms_oClass))
            break;
        pNode = pNode->Next();
    }
    pMotor->Unk13(0.6f);

    m_iBoneA58 = GetBoneIndex(GetModel(static_cast<ANTCharEntity *>(this)).Get(), "c_r_foot");
    m_iBoneA5C = GetBoneIndex(GetModel(static_cast<ANTCharEntity *>(this)).Get(), "c_l_finger0");
    m_iBoneA60 = GetBoneIndex(GetModel(static_cast<ANTCharEntity *>(this)).Get(), "c_r_finger0");
    m_iBoneA64 = GetBoneIndex(GetModel(static_cast<ANTCharEntity *>(this)).Get(), "c_l_hand");
    m_iBoneA68 = GetBoneIndex(GetModel(static_cast<ANTCharEntity *>(this)).Get(), "c_head");

    Unk7F0F5684();
    m_iStateAC8 = 0;
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(static_cast<ANTCharEntity *>(this), 1.5f);
    {
        TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
        oModel->Unk7F05D870();
    }
    {
        TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
        oModel->Unk7F05D948(Unk7F5A44, this);
    }
    static_cast<ANTCharEntity *>(this)->m_pUnk20->m_iUnk38 = 3;
    static_cast<ANTCharEntity *>(this)->m_iUnk24 = lbl_80197CFC | 2;

    void *pMem = TMalloc(0xB8, TNULL, TNULL, -1);
    new (pMem) TUnk7F01F154(static_cast<ANTCharEntity *>(this));
    Unk7F0C3B14(static_cast<TUnk7F01C4FC *>(pMem));
}

AWalker::~AWalker()
{
}

void AWalker::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() == TTRUE)
        return;

    AWalkerShockwave *pWaves = m_aShockwaves;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TUnk7F1DB3D8 *pStates = &m_oUnk6F0;
    TUnk7F1EA950 *pAttack = &m_oUnk780;
    AWalkerShield *pShield = &m_oShield890;
    TUnk7F1E37D8 *pEffect = &m_oUnkAD0;

    for (TINT i = 0; i < 2; i++)
        pWaves[i].Unk7F082B5C(a_fDeltaTime);

    if (pStates->m_iUnk7C != 0) {
        TMatrix44 mFirst;
        {
            TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
            oModel->Unk7F05C25C(m_iBoneA5C, mFirst);
        }
        TMatrix44 mSecond;
        {
            TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
            oModel->Unk7F05C25C(m_iBoneA60, mSecond);
        }
        TVector4 vDirection = (mFirst.GetTranslation() + mSecond.GetTranslation()) * 0.5f;
        pStates->Unk7F1DBDFC(vDirection, a_fDeltaTime);
    }

    if (m_iUnkA50 == 1) {
        if (pAttack->m_iUnkF4 == 0 && m_iUnkA90 != 0)
            pAttack->Unk7F1EA9E4((APlayerEntity *)m_iUnkA90);
        Unk7F0F363C(0, 0);
    }
    pAttack->Unk7F1EAA50(a_fDeltaTime);
    if (pShield->m_iUnk150 != 0)
        pShield->Unk7F082B5C(a_fDeltaTime);
    Unk7F0F3648(a_fDeltaTime);

    if (pChar->Unk7F084624() == 0x56) {
        Unk7F0F3AF4();
    } else if (pChar->Unk7F084624() == 0x54) {
        ANTWorldEntity *pPoint = m_aPointsAA8[m_iUnkA74];
        TVector4 vDirection(pPoint->m_vTranslation.x - pChar->m_vTranslation.x,
                            pPoint->m_vTranslation.y - pChar->m_vUnk70.y,
                            pPoint->m_vTranslation.z - pChar->m_vUnk70.z,
                            pPoint->m_vTranslation.w);
        vDirection.NormaliseXZ();
        pChar->m_oComponents.m_pMotor->Unk25(vDirection);
    } else if (m_iStateAC8 == 3 || m_iStateAC8 == 6) {
        Unk7F0BE1E4(0, TNULL, 0, TNULL);
    }

    if (pChar->Unk7F084688() != 0 && pChar->Unk7F084624() != 0x83) {
        pChar->Unk7F084690();
        if (pShield->m_iUnk150 != 0)
            pShield->Unk7F1F7BE0();
        pEffect->Unk7F1E3988();

        T2GenericSList::Node *pNode = pChar->m_oComponentList.m_oRoot.Next();
        T2GenericSList::Node *pEnd = &pChar->m_oComponentList.m_oRoot;
        AWalkerSchedule *pSchedule = TNULL;
        while (pNode != pEnd) {
            pSchedule = static_cast<AWalkerSchedule *>(static_cast<ANTEntityComponent *>(pNode));
            if (pSchedule->GetClass()->IsA(&AWalkerSchedule::ms_oClass))
                break;
            pNode = pNode->Next();
        }
        pSchedule->Unk7F1C1548(0x10);
    }

    if (m_fUnkA7C >= -0.2f)
        m_fUnkA7C -= a_fDeltaTime;
    TVector4 vPosition(pChar->m_vTranslation.x, pChar->m_vUnk70.y, pChar->m_vUnk70.z, pChar->m_vUnk70.w);
    vPosition.w += -0.2f;
    pEffect->Unk7F1E39DC(vPosition, a_fDeltaTime);
    AEnemyBoss::Unk7F082B5C(a_fDeltaTime);
}

void AWalker::Unk7F0F363C(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnkA50 = a_iUnk1;
    m_iUnkA90 = a_iUnk2;
}

void AWalker::Unk7F0F3648(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnkA78 < 0.0f))
        m_fUnkA78 -= a_fDeltaTime;

    switch (m_iStateAC8) {
    case 1:
        if (!(m_fUnkA78 < 0.0f) && m_iUnkA70 <= g_pUnk80195B1C->m_pUnkC->m_iUnk04)
            break;
        Unk7F0F370C(2);
        break;
    case 3:
        if (m_fUnkA78 >= 0.0f)
            break;
        Unk7F0F370C(4);
        break;
    case 6:
        if (m_fUnkA78 >= 0.0f)
            break;
        Unk7F0F370C(1);
        break;
    }
}

void AWalker::Unk7F0F370C(TINT a_iState)
{
    m_iStateAC8 = a_iState;
    switch (a_iState) {
    case 1: {
        TFLOAT fMax = g_pUnk80195B1C->m_pUnkC->m_fUnkC;
        TFLOAT fMin = g_pUnk80195B1C->m_pUnkC->m_fUnk8;
        m_iUnkA70 = 0;
        m_fUnkA78 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
        m_iUnkA6C = 0;
        for (TINT i = 0; i < 4; i++)
            m_aFlagsAB8[i] = 0;
        Unk7F0BE1E4(0, TNULL, 0, TNULL);
        break;
    }
    case 3: {
        TFLOAT fMax = g_pUnk80195B1C->m_pUnkC->m_fUnk18;
        TFLOAT fMin = g_pUnk80195B1C->m_pUnkC->m_fUnk1C;
        m_fUnkA7C = -1.0f;
        m_fUnkA78 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->Unk7F07F678(1);
        pChar->Unk7F083C50();
        pChar->m_iUnk164 = 7;
        pChar->m_oComponents.m_pMotor->m_iUnk24 = 0x10;
        pChar->m_iUnk24 = 0x50;
        Unk7F0BE1E4(0, TNULL, 0, TNULL);

        ANTWorldEntity *pPoint = m_aPointsAA8[m_iUnkA74];
        TVector4 vDirection(pPoint->m_vTranslation.x - pChar->m_vTranslation.x,
                            pPoint->m_vTranslation.y - pChar->m_vUnk70.y,
                            pPoint->m_vTranslation.z - pChar->m_vUnk70.z,
                            pPoint->m_vTranslation.w);
        vDirection.NormaliseXZ();
        pChar->m_oComponents.m_pNavigator->Unk7F1BD1FC(vDirection, 0, 0.0f, 0);
        pChar->m_oComponents.m_pMotor->Unk25(vDirection);
        break;
    }
    case 5: {
        ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
        pChar->Unk7F07F678(0);
        pChar->Unk7F083C50();
        pChar->m_iUnk164 = a_iState;
        pChar->m_oComponents.m_pMotor->m_iUnk24 = 3;
        pChar->m_iUnk24 = lbl_80197CFC | 2;
        Unk7F0F4DA8();

        ANTWorldEntity *pPoint = m_aPointsAA8[m_iUnkA74];
        TVector4 vDirection(pPoint->m_vTranslation.x - pChar->m_vTranslation.x,
                            pPoint->m_vTranslation.y - pChar->m_vUnk70.y,
                            pPoint->m_vTranslation.z - pChar->m_vUnk70.z,
                            pPoint->m_vTranslation.w);
        vDirection.NormaliseXZ();
        pChar->m_oComponents.m_pMotor->Unk25(vDirection);
        break;
    }
    case 6:
        m_fUnkA78 = 2.0f;
        m_fUnkA7C = -1.0f;
        break;
    }
}

void AWalker::Unk7F0F3AF4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    {
        TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
        TMatrix44 mTransform;
        oModel->Unk7F05C25C(m_iBoneA68, mTransform);
    }
    TUnk7F076068 oCallback(pChar);
    TVector4 vForward = pChar->Unk7F084050();
    vForward.Multiply(vForward, 0.5f);
    TVector4 vSearch(pChar->m_vTranslation.x + vForward.x,
                     pChar->m_vTranslation.y + vForward.y,
                     pChar->m_vTranslation.z + vForward.z,
                     pChar->m_vTranslation.w);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &vSearch, &uiCount, &oCallback, 0, 0x1F4, 0, 0.95f);
    TUINT32 i = 0;
    while (i < uiCount) {
        ANTWorldEntity *pFound = apFound[i].m_pEntity;
        if (pFound->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
            TVector4 vTo(pFound->m_vTranslation.x - pChar->m_vTranslation.x,
                         pFound->m_vTranslation.y - pChar->m_vUnk70.y,
                         pFound->m_vTranslation.z - pChar->m_vUnk70.z,
                         pFound->m_vTranslation.w);
            TVector4 vDir(vTo.x, pChar->m_vUnk70.y - pChar->m_vUnk70.y, vTo.z, vTo.w);
            vDir.NormaliseXZ();
            TVector4 vFace = pChar->Unk7F084050();
            vFace.NormaliseXZ();
            TFLOAT fAngle = vFace.GetAngleBetweenVector(vDir);
            if (fAngle <= 0.872664f && apFound[i].m_fUnk04 <= 0.2f) {
                TVector4 vPush(apFound[i].m_fUnk04, vDir.y, vDir.z, vDir.w);
                if (pFound->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                    AShield *pShield = static_cast<APlayerEntity *>(pFound)->Unk7F0A5660();
                    if (pShield->Unk7F084688() != TTRUE)
                        pShield->Unk7F084650(static_cast<TObject *>(this), 0x4A, &vPush);
                }
                pFound->Unk7F084650(static_cast<TObject *>(this), 0x4A, &vPush);
            }
        }
        i++;
    }
}

AWalkerBehaviour *AWalker::Unk7F079730()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AWalkerBehaviour *pBehaviour = (AWalkerBehaviour *)AWalkerBehaviour::ms_oClass.CreateObject();

    pBehaviour->Unk10(pChar);
    pBehaviour->m_pUnk0C = pChar;
    pBehaviour->InsertAfter(&pChar->m_oComponentList.m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AWalker::Unk7F0797A4()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AWalkerSchedule *pSchedule = (AWalkerSchedule *)AWalkerSchedule::ms_oClass.CreateObject();

    pSchedule->Unk10(pChar);
    pSchedule->m_pUnk0C = pChar;
    pSchedule->InsertAfter(&pChar->m_oComponentList.m_oRoot);
    pChar->m_oComponents.Unk7F074AB4(pSchedule);
}

void AWalker::Unk7F084650(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    (void)a_pUnk;
    (void)a_pOut;

    switch (m_iStateAC8) {
    case 1:
    case 4:
    case 5:
        if (m_iUnkA54 != 1 && m_iUnkA6C < g_pUnk80195B1C->m_pUnkC->m_iUnk04) {
            if (Unk7F0776EC(a_iState) != 0 && a_iState != 4 && a_iState != 5) {
                TINT iShield = 1;
                if (static_cast<ANTCharEntity *>(this)->Unk7F084624() == 0x56)
                    iShield = 0;
                if (iShield != 0) {
                    if (m_oShield890.m_iUnk150 != 0)
                        m_oShield890.Unk7F1F7BE0();
                }
                m_oUnkAD0.Unk7F1E3988();
                AEnemyBoss::Unk7F084650(a_pUnk, a_iState, a_pOut);
            }
        }
        break;
    }
}

void AWalker::Unk7F0BE1E4(TINT a_iUnk, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition)
{
    m_iUnkA6C++;
    m_iUnkA70 -= a_iUnk;
    AEnemy::Unk7F0BE1E4(a_iUnk, a_pAttacker, a_iKind, a_pPosition);
}

void AWalker::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    (void)a_pBreakpoint;
    (void)a_pUnk;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AWalkerShockwave *pWaves = m_aShockwaves;
    if (pChar->Unk7F084624() == 0x4E) {
        Unk7F0F53E4();
        return;
    }
    if (pChar->Unk7F084624() == 0x58) {
        TMatrix44 mFirst;
        {
            TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
            oModel->Unk7F05C25C(m_iBoneA5C, mFirst);
        }
        TMatrix44 mSecond;
        {
            TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
            oModel->Unk7F05C25C(m_iBoneA60, mSecond);
        }
        TVector4 vDirection(mFirst.GetTranslation().x + mSecond.GetTranslation().x + 0.5f,
                            mFirst.GetTranslation().y + mSecond.GetTranslation().y + 0.5f,
                            mFirst.GetTranslation().z + mSecond.GetTranslation().z,
                            mFirst.GetTranslation().w);
        vDirection.Multiply(vDirection, mFirst.GetTranslation().w);
        m_oUnk6F0.Unk7F1DBDFC(vDirection, 0.0f);
        return;
    }
    TINT iFrame = 0;
    if (pChar->Unk7F084624() == 0x5A) {
        TMatrix44 mFoot;
        {
            TRef<AModelInstance> oModel(GetModel(static_cast<ANTCharEntity *>(this)));
            oModel->Unk7F05C25C(m_iBoneA58, mFoot);
        }
        for (TINT i = 0; i < 2; i++) {
            if (pWaves[i].m_fUnk158 != -1.0f)
                continue;
            TVector4 vPosition(mFoot.GetTranslation().x - pChar->m_vTranslation.x,
                               mFoot.GetTranslation().y - pChar->m_vUnk70.y,
                               mFoot.GetTranslation().z - pChar->m_vUnk70.z,
                               mFoot.GetTranslation().w);
            pWaves[i].Unk7F1EB610(pChar, vPosition, pChar->Unk7F084688());
            return;
        }
    }
    if (pChar->Unk7F084624() == 0x59) {
        AWalkerShield *pShield = &m_oShield890;
        pShield->Unk7F1F7B64();
        return;
    }
    if (pChar->Unk7F084624() == 0x57) {
        AWalkerShield *pShield = &m_oShield890;
        pShield->Unk7F1F7BE0();
        m_oUnkAD0.Unk7F1E3988();
        return;
    }
    if (pChar->Unk7F084624() == 0x4D) {
        if (pChar->Unk7F084624() == 0x5A)
            TUnk80195D48::ms_pSingleton->Unk7F1D9870(pChar);
        else if (pChar->Unk7F084624() == 0x55) {
            m_iUnkA54 = 1;
            m_iUnkA6C = 0;
        }
    }
}

void AWalker::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    (void)a_pEntry;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pBreakpoint);

    if (pChar->m_oComponents.m_pUnk14->m_iUnk10 == 1)
        return;

    const void *iId = pFrame->m_strName.m_pPtr;
    if (iId == lbl_801972D4.m_pPtr) {
            pChar->m_oComponents.m_pMotor->m_iUnk24 = lbl_80197CF8 & 0xFFFFFFEF;
        pChar->m_iUnk24 = lbl_80197CFC | 2;
        m_aFlagsAB8[m_iUnkA74] = 1;
        Unk7F0F4DA8();
        return;
    }
    if (iId == lbl_801972E4.m_pPtr) {
        m_iUnkA54 = 0;
        return;
    }
    if (iId == lbl_801972E8.m_pPtr) {
        m_iUnkA54 = 0;
        m_iUnkA6C = 0;
        if (m_iStateAC8 == 5 && m_aFlagsAB8[0] != 0 && m_aFlagsAB8[1] != 0 &&
            m_aFlagsAB8[2] != 0 && m_aFlagsAB8[3] != 0)
            Unk7F0F370C(6);
    } else if (iId == lbl_80197160.m_pPtr) {
        pChar->m_oComponents.m_pMotor->m_iUnk24 = 0;
        pChar->m_iUnk24 = 0x40;
        pChar->Unk7F07F678(0);
        pChar->Unk7F07BB8C(TNULL, TNULL);
    } else {
        AEnemy::Unk7F07BB8C(TNULL, TNULL);
    }
}

void AWalker::Unk7F07C2F0(TINT a_iState)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() == TTRUE)
        return;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AAnimatableObject *pAnim = pChar->m_pAnimD0;

    switch (a_iState) {
    case 0x4E:
        if (pAnim->Unk7F020E64(lbl_80197278) == 0)
            pAnim->PlayAnimation(lbl_80197278);
        break;
    case 0x59:
        if (pAnim->Unk7F020E64(lbl_8019715C) == 0)
            pAnim->PlayAnimation(lbl_8019715C);
        Unk7F07BB8C(TNULL, TNULL);
        if (m_iStateAC8 == 2) {
            pChar->Unk7F084810(1, 0.0f);
            Unk7F0F370C(3);
        } else if (m_iStateAC8 == 4) {
            TINT i = ARandom::GetSingleton()->m_oRandom.GetInt(1) + 1;
            m_aFlagsAB8[i] = 1;
            pChar->Unk7F084810(1, 0.0f);
            Unk7F0F370C(5);
        }
        break;
    case 0x5A:
        if (pAnim->Unk7F020E64(lbl_80197160) == 0)
            pAnim->PlayAnimation(lbl_80197160);
        break;
    case 0x57:
        if (pAnim->Unk7F020E64(lbl_801972D8) == 0)
            pAnim->PlayAnimation(lbl_801972D8);
        {
            ANTWorldEntity *pPoint = m_aPointsAA8[m_iUnkA74];
            TVector4 vDirection(pPoint->m_vTranslation.x - pChar->m_vTranslation.x,
                                pPoint->m_vTranslation.y - pChar->m_vUnk70.y,
                                pPoint->m_vTranslation.z - pChar->m_vUnk70.z,
                                pPoint->m_vTranslation.w);
            vDirection.NormaliseXZ();
            pChar->m_oComponents.m_pMotor->Unk25(vDirection);
        }
        break;
    case 0x56:
        if (pAnim->Unk7F020E64(lbl_801972D4) == 0)
            pAnim->PlayAnimation(lbl_801972D4);
        {
            ANTWorldEntity *pPoint = m_aPointsAA8[m_iUnkA74];
            TVector4 vDirection(pPoint->m_vTranslation.x - pChar->m_vTranslation.x,
                                pPoint->m_vTranslation.y - pChar->m_vUnk70.y,
                                pPoint->m_vTranslation.z - pChar->m_vUnk70.z,
                                pPoint->m_vTranslation.w);
            m_vUnkA80 = vDirection;
            m_vUnkA80.NormaliseXZ();
            pChar->Unk7F085164(m_vUnkA80);
            m_fUnkA78 = 1.0f;
            TFLOAT fDist = TVector4::DistanceXZ(pChar->m_vUnk70, pPoint->m_vTranslation);
            TVector4 vForce = m_vUnkA80 * 1.965f;
            vForce.Multiply(vForce, fDist);
            pChar->m_oComponents.m_pMotor->Unk7F0BB154(vForce, 0.5f, -15.0f);
            pChar->m_iUnk24 = 0x40;
            pChar->m_oComponents.m_pMotor->m_iUnk24 = 0x40;
            m_oUnkAD0.Unk7F1E382C(pChar->Unk7F084050());
        }
        break;
    case 0x55:
        if (m_iUnkA6C < g_pUnk80195B1C->m_pUnkC->m_iUnk00) {
            if (pAnim->Unk7F020E64(lbl_801972E4) == 0)
                pAnim->PlayAnimation(lbl_801972E4);
        } else {
            if (pAnim->Unk7F020E64(lbl_801972E8) == 0)
                pAnim->PlayAnimation(lbl_801972E8);
            m_iUnkA54 = 1;
        }
        Unk7F0BE1E4(0, TNULL, 0, TNULL);
        break;
    case 0x54:
        if (pAnim->Unk7F020E64(lbl_801972E8) == 0)
            pAnim->PlayAnimation(lbl_801972E8);
        break;
    case 0x58:
        if (pAnim->Unk7F020E64(lbl_801972E0) == 0)
            pAnim->PlayAnimation(lbl_801972E0);
        pChar->m_iUnk174 = pChar->Unk7F084688();
        break;
    case 0x81:
    case 3:
    case 0xB:
        if (pAnim->Unk7F020E64(lbl_801971D8) == 0) {
            pAnim->PlayAnimation(lbl_801971D8);
            Unk7F08462C(pAnim->Unk7F020F98(lbl_801971D8));
        }
        break;
    default:
        if (pChar->m_oComponents.m_pUnk14->m_iUnk10 == 0)
            AEnemy::Unk7F07C2F0(a_iState);
        break;
    }
}

void AWalker::Unk7F0F4DA8()
{
    m_iUnkA74 = 0;
    TFLOAT fMin = 0.0f;
    for (TINT i = 0; i < 4; i++) {
        ANTWorldEntity *pPoint = m_aPointsAA8[i];
        if (m_aFlagsAB8[i] == 0) {
            TFLOAT fDist = TVector4::DistanceSq(pPoint->m_vTranslation,
                static_cast<ANTCharEntity *>(this)->m_vUnk70);
            if (!(fDist <= fMin)) {
                m_iUnkA74 = i;
                fMin = fDist;
            }
        }
    }
}

void AWalker::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() == TTRUE)
        return;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    AAnimatableObject *pAnim = pChar->m_pAnimD0;
    if (pAnim->Unk7F020E64(lbl_80196F7C) == 0)
        pAnim->PlayAnimation(lbl_80196F7C);

    if (pChar->Unk7F084624() == 2) {
        if (m_iStateAC8 == 3 || m_iStateAC8 == 6) {
            if (pAnim->Unk7F020E64(lbl_801970A0) == 0)
                pAnim->PlayAnimation(lbl_801970A0);
            TFLOAT fMax = 4.0f;
            TFLOAT fMin = 2.5f;
            m_fUnkA7C = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
        } else if (pAnim->Unk7F020E64(lbl_801970A0) == 0 && pAnim->Unk7F020E64(lbl_801970A8) == 0) {
            pAnim->PlayAnimation(lbl_801970A8);
        }
    } else if (pAnim->Unk7F020E64(lbl_801970A8) == 0) {
        pAnim->PlayAnimation(lbl_801970A8);
    }

    AMotorComponent *pMotor = pChar->m_oComponents.m_pMotor;
    TFLOAT fSpeed = 1.0f;
    if (pMotor->Unk7F0BB178() != 0) {
        TVector4 vFace = pChar->Unk7F084050();
        TUnk7F0247A4 *pSet = &pAnim->m_oUnk18;
        TUnk7F02496C *pAnim2 = pSet->Unk7F024B3C(pSet->m_llAnimRefs, lbl_80196F7C);
        if (pAnim2 == TNULL)
            pAnim2 = pSet->Unk7F024B3C(pSet->m_llOverlayAnimRefs, lbl_80196F7C);
        TVector4 vTarget;
        pMotor->Unk7F0BB168();
        vTarget = vTarget - pChar->m_vUnk70;
        TVector4 vDir(vTarget.x, vTarget.y - pChar->m_vUnk70.y, vTarget.z, vTarget.w);
        vDir.NormaliseXZ();
        TFLOAT fAngle = vFace.GetAngleBetweenVector(vDir);
        TVector4 vCross;
        vCross.CrossProduct(vDir, vFace);
        if (vCross.y < 0.0f) {
            TFLOAT fLimit = 0.5f * (120.0f * 0.017453294f);
            if (fAngle > fLimit)
                fSpeed = 0.5f - fAngle / fLimit;
            else
                fSpeed = 1.0f;
        } else {
            TFLOAT fLimit = 0.5f * (120.0f * 0.017453294f);
            if (fAngle > fLimit)
                fSpeed = fAngle / fLimit + 0.5f;
            else
                fSpeed = 1.0f;
        }
        TFLOAT fDist = TVector4::DistanceXZ(vTarget, pChar->m_vUnk70);
        if (fDist < 6.0f)
            fSpeed = 1.0f;
        pAnim2->Unk7F024750(fSpeed);
    } else {
        fSpeed = 1.0f;
    }
    if (pChar->Unk7F084624() == 0x57 && pAnim->Unk7F020E64(lbl_801972D8) != 0)
        pAnim->Unk7F021050(lbl_801972D8, 2.0f);
    AEnemy::Unk7F07C86C(a_fDeltaTime);
}

void AWalker::Unk7F084690()
{
    TINT iAttack = 1;
    if (m_oUnk780.m_iUnkF4 == 0)
        iAttack = 0;
    if (iAttack != 0)
        m_oUnk780.Unk7F1EAA00();
    TINT iShield = 1;
    if (m_oShield890.m_iUnk150 == 0)
        iShield = 0;
    if (iShield != 0)
        m_oShield890.Unk7F1F7BE0();
    m_oUnkAD0.Unk7F1E3988();
}

void AWalker::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemyBoss::Unk7F0BCCC0(a_iUnk);
    T2GenericSList::Node *pNode = static_cast<ANTCharEntity *>(this)->m_oComponentList.m_oRoot.Next();
    T2GenericSList::Node *pEnd = &static_cast<ANTCharEntity *>(this)->m_oComponentList.m_oRoot;
    AWalkerSchedule *pSchedule = TNULL;
    while (pNode != pEnd) {
        pSchedule = static_cast<AWalkerSchedule *>(static_cast<ANTEntityComponent *>(pNode));
        if (pSchedule->GetClass()->IsA(&AWalkerSchedule::ms_oClass))
            break;
        pNode = pNode->Next();
    }
    pSchedule->Unk7F1C1548(1);
    Unk7F0F370C(1);
}

void AWalker::Unk7F0F53E4()
{
    TINT iBest = 0;
    TVector4 vTarget;
    for (TINT i = ((AWalkerBehaviour *)m_oComponents.m_pBehaviour)->Unk67(); i < 4; i++) {
        TFLOAT fBest = 0.0f;
        for (TINT j = 0; j < 4; j++) {
            TFLOAT fScore = Unk7F0C3818(TVector4(m_aTargetsA98[j]->m_vTranslation), 5.0f);
            if (!(fScore <= fBest)) {
                fBest = fScore;
                iBest = j;
            }
        }
        vTarget = m_aTargetsA98[iBest]->m_vTranslation;
        ANTWorldEntity *pGhost;
        if (iBest == 0)
            pGhost = ANTWorldEntity::Unk7F0835F0(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Bossghost_s09")));
        else if (iBest == 1)
            pGhost = ANTWorldEntity::Unk7F0835F0(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Bossghost_s03")));
        else if (iBest == 2)
            pGhost = ANTWorldEntity::Unk7F0835F0(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Bossghost_s04")));
        else if (iBest == 3)
            pGhost = ANTWorldEntity::Unk7F0835F0(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Bossghost_s05")));
        else
            pGhost = TNULL;
        TUnk80195AE0::ms_pSingleton->Unk7F0C4380(0xF, vTarget, lbl_8012EEC0, 1, 1, pGhost, 1, 0, 1)
            ->m_oComponents.m_pUnk14->Unk7F1B8318();
    }
}

void AWalker::Unk7F0F5684()
{
    TString8 sName;
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Summon_0%d", i + 1);
        TPString8 sPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL);
        m_aTargetsA98[i] = ANTWorldEntity::Unk7F0835F0(sPooled);
    }
    for (TINT i = 0; i < 4; i++) {
        sName.Format("Bossnewpoint_s0%d", i + 1);
        TPString8 sPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), sName, TNULL);
        m_aPointsAA8[i] = ANTWorldEntity::Unk7F0835F0(sPooled);
        m_aFlagsAB8[i] = 0;
    }
    TPString8 sPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Bossroof_s05"), TNULL);
    m_pTargetA94 = ANTWorldEntity::Unk7F0835F0(sPooled);
}

void AWalker::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    (void)a_pUnk;
    (void)a_iCount;

    AEnemyBoss::Unk7F083414(a_pUnk, a_iCount);
    TUnk7F1DB3D8 *pStates = &m_oUnk6F0;
    TINT iUnk = 1;
    if (pStates->m_iUnk7C == 0)
        iUnk = 0;
    if (iUnk != 0)
        pStates->Unk7F1DC84C();
}

void AWalker::Unk7F084708()
{
    TINT iShield = 1;
    if (m_oShield890.m_iUnk150 == 0)
        iShield = 0;
    if (iShield == 0)
        return;

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    TMatrix44 mTransform;
    {
        TRef<AModelInstance> oModel(GetModel(pChar));
        oModel->Unk7F05C25C(m_iBoneA64, mTransform);
    }
    TVector4 vFace = pChar->Unk7F084050();
    vFace.Multiply(vFace, 0.4f);
    vFace.y -= 0.5f;
    TVector4 vLookAt;
    TMatrix44::TransformVector(vLookAt, mTransform, vFace);
    TMatrix44 mBasis;
    mBasis.Unk7F2933F8(pChar->Unk7F084050(), TVector4::VEC_NEGY);
    m_oShield890.Unk7F083FF4(mBasis);
}

static void Unk7F5A44(void *a_pArg)
{
    AWalker *pWalker = static_cast<AWalker *>(a_pArg);
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(pWalker);
    pBoss->Unk7F084708();
}

TBOOL AWalker::Unk7F085EEC(void *a_pUnk)
{
    TUnk7F0F5A7C *pEvent = static_cast<TUnk7F0F5A7C *>(a_pUnk);
    AAnimatableObject *pAnim = static_cast<ANTCharEntity *>(this)->m_pAnimD0;
    TPString8 sName = TPString8::Create(TUnk80196050::GetTPString8Pool(), pEvent->m_szName, TNULL);
    if (pAnim->Unk7F020E64(sName) == 0)
        return TFALSE;

    TUnk7F0247A4 *pSet = &pAnim->m_oUnk18;
    TUnk7F02496C *pPlaying = pSet->Unk7F024B3C(pSet->m_llAnimRefs, sName);
    if (pPlaying == TNULL)
        pPlaying = pSet->Unk7F024B3C(pSet->m_llOverlayAnimRefs, sName);
    TFLOAT fRemaining = pPlaying->Unk7F024674() - pPlaying->Unk7F02470C();
    if (fRemaining <= 0.10000000149011612f) {
        if (m_iUnkA50 > 0) {
            if (--m_iUnkA50 > 0) {
                pPlaying->Unk7F024680(0.0f);
                return TTRUE;
            }
        } else if (m_iUnkA54 == 0) {
            pAnim->Unk7F020DF4(pPlaying->m_pNamedAnimation->m_oName);
        }
        return TTRUE;
    }
    m_iUnkA90 = 0;
    return TFALSE;
}

void AWalker::Unk7F0BFB04(TINT a_iUnk)
{
    AEnemyBoss *pBoss = static_cast<AEnemyBoss *>(this);
    pBoss->Unk7F08461C(a_iUnk ^ 1);
    AEnemy::Unk7F0BFB04(a_iUnk);
}
