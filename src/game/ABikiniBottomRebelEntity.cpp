// Unit 0x7F1216B8-0x7F122540 (was game/Unk7F1216B8.cpp): the Bikini Bottom
// rebel, a friend entity that walks between waypoints and salutes players.

#include <new>
#include "game/ABikiniBottomRebelEntity.h"
#include "game/ABikiniBottomRebelBehaviour.h"
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AAnimatableObject.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F074AB4.h"
#include "game/APlayerBehaviour.h"
#include "game/AAINavigator.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195F28.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019565C.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"

// The names of the animations and the three animation states, in the order
// the static initialiser builds them (the strings in this unit's .rodata).
static TPString8Static s_strABikiniBottomRebelEntityBikiniRebel = "bikini_rebel";
static TPString8Static s_strABikiniBottomRebelEntityIdleLP = "idle_lp";
static TPString8Static s_strABikiniBottomRebelEntityIdle2 = "idle2";
static TPString8Static s_strABikiniBottomRebelEntityIdle3 = "idle3";
static TPString8Static s_strABikiniBottomRebelEntitySalute = "salute";
static TPString8Static s_strABikiniBottomRebelEntityRunLP = "run_lp";
static TPString8Static s_strABikiniBottomRebelEntityWalkLP = "walk_lp";

TDEFINE_CLASS(ABikiniBottomRebelEntity, AFriendEntity, 0x10000, 16);

// fn_7F121750
ABikiniBottomRebelEntity::ABikiniBottomRebelEntity()
    : AFriendEntity(s_strABikiniBottomRebelEntityBikiniRebel.m_oString)
{
    m_iUnk2F0 = 0;
    m_pUnk2F8 = TNULL;

    m_iUnk408 = 0;
    m_iUnk404 = 0;
    m_fUnk3FC = 0.0f;
    m_iUnk400 = 0;

    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);

    m_oComponents.m_pMotor->Unk13(2.0f);

    TVector4 oUnk(0.15f, 0.6f, 1.0f, 0.15f);
    Unk7F082B04(oUnk);

    Unk7F08461C(1);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);

    m_fUnk15C = 2.0f;
    m_fUnk158 = 0.8f;
    for (TINT iZero = 15; iZero >= 0; iZero--)
        m_apUnk2FC[iZero] = TNULL;
}

// fn_7F1218C0
ABikiniBottomRebelEntity::~ABikiniBottomRebelEntity()
{
}

// fn_7F12196C
void *ABikiniBottomRebelEntity::Unk7F079730()
{
    ABikiniBottomRebelBehaviour *pBehaviour =
        (ABikiniBottomRebelBehaviour *)ABikiniBottomRebelBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

// fn_7F1219E0
void ABikiniBottomRebelEntity::Unk7F0797A4()
{
    ABikiniBottomRebelSchedule *pSchedule =
        (ABikiniBottomRebelSchedule *)ABikiniBottomRebelSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    m_oComponents.Unk7F074AB4(pSchedule);
}

// fn_7F121A50
void ABikiniBottomRebelEntity::Unk7F0828CC(TUnk7F069E78 *a_pUnk)
{
    TUnk7F069E78 *pProps = a_pUnk;
    ANTWorldEntity::Unk7F0828CC(a_pUnk);

    pProps->Unk7F069F8C(m_strUnk2F4, "TargetPath");

    TUnk7F0699C0 *pFound = pProps->Unk7F0699C0("Targets");
    if (pFound != TNULL && pFound->m_iUnk08 == 7) {
        TINT i = 0;
        if (pFound->m_iUnk0C > 0) {
            const char **p = pFound->m_pUnk10;
            while (i < pFound->m_iUnk0C && i + 1 <= 15) {
                m_aUnk33C[i] = *p;
                i++;
                p++;
            }
        }
    }

    const char *pValue;
    pProps->Unk7F069ED8(pValue, "BumpLineJustFound");
    m_iUnk404 = TUnk80195F28::ms_pSingleton->Unk7F245634(pValue);
    pProps->Unk7F069ED8(pValue, "BumpLineMoveOn");
    m_iUnk408 = TUnk80195F28::ms_pSingleton->Unk7F245634(pValue);
}

// fn_7F121B50
void ABikiniBottomRebelEntity::Unk7F084654()
{
    m_pUnk2F8 = ANTWorldEntity::Unk7F0835F0(m_strUnk2F4);
    m_oComponents.m_pBehaviour->Unk7F1B9C04(m_pUnk2F8);

    for (TINT i = 0; i < 16; i++) {
        TString8 &rString = m_aUnk33C[i];
        if (rString != TNULL && (TUINT)rString.m_iStrLen > 0) {
            TPString8 strTemp = TPString8::Create(TUnk80196050::GetTPString8Pool(),
                                                  rString, TNULL);
            m_apUnk2FC[i] = ANTEntityManager::ms_pSingleton->Unk7F081A3C(strTemp);
        } else {
            m_apUnk2FC[i] = TNULL;
        }
    }
    ANTWorldEntityAnimated::Unk7F084654();
}

// fn_7F121C4C
void ABikiniBottomRebelEntity::Unk7F084650(void *a_pPlayer, TINT a_iUnk, TVector4 *a_pVec)
{
    if (a_pPlayer == TNULL)
        return;

    TObject *pOther = (TObject *)a_pPlayer;
    if (!pOther->GetClass()->IsA(&APlayerEntity::ms_oClass))
        return;

    Unk7F1222C8();

    TVector4 oDir = ((ANTWorldEntity *)a_pPlayer)->m_vTranslation - m_vTranslation;
    oDir.NormaliseXZ();
    m_oComponents.m_pNavigator->Unk7F1BCC7C(1);
    m_oComponents.m_pNavigator->FaceDirection(oDir);

    ANTEntityComponent *pBehaviour = FindComponent<ABikiniBottomRebelSchedule>();
    if (pBehaviour != TNULL && m_iUnk2F0 == 0) {
        m_iUnk2F0 = 1;
        Unk7F12223C();
    }
}

// fn_7F121E10
void ABikiniBottomRebelEntity::Unk7F07C2F0(TINT a_iUnk)
{
    switch (m_iUnk404) {
    case 0x6D:
        m_strUnk2F4 = s_strABikiniBottomRebelEntitySalute.m_oString;
        Unk146();
        return;
    case 1:
        m_strUnk2F4 = s_strABikiniBottomRebelEntityIdleLP.m_oString;
        Unk146();
        return;
    case 0:
        m_strUnk2F4 = s_strABikiniBottomRebelEntityWalkLP.m_oString;
        Unk146();
        return;
    case 2: {
        TFLOAT fRand = ARandom::ms_pSingleton->m_oRandom.GetFloat() * 5.0f;
        if (!(fRand >= 3.0f))
            m_strUnk2F4 = s_strABikiniBottomRebelEntityIdleLP.m_oString;
        else if (!(fRand >= 4.0f))
            m_strUnk2F4 = s_strABikiniBottomRebelEntityIdle2.m_oString;
        else
            m_strUnk2F4 = s_strABikiniBottomRebelEntityIdle3.m_oString;
        Unk146();
        return;
    }
    default:
        ANTCharEntity::Unk7F07C2F0(a_iUnk);
        return;
    }
}

// fn_7F121FA0
void ABikiniBottomRebelEntity::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() != 2) {
        ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
        return;
    }

    m_fUnk3FC -= a_fDeltaTime;
    if (m_fUnk3FC > 0.0f)
        return;

    AAnimatableObject *pAnim = m_pAnimD0;
    if (pAnim->Unk7F020E64(s_strABikiniBottomRebelEntityIdle2.m_oString)) {
        TINT iRand = ARandom::ms_pSingleton->m_oRandom.GetInt(5) + 7;
        pAnim->PlayAnimation(s_strABikiniBottomRebelEntityIdle2.m_oString);
        pAnim->Unk7F020DF4(iRand <= 9 ? s_strABikiniBottomRebelEntityIdle2.m_oString : s_strABikiniBottomRebelEntityIdleLP.m_oString);
        m_fUnk3FC = (TFLOAT)(TUINT16)iRand;
        return;
    }

    TBOOL bReset = TFALSE;
    if (!(m_fUnk3FC > -7.0f)) {
        m_fUnk3FC = 7.0f;
        bReset = TTRUE;
    } else if (!Unk7F122164(s_strABikiniBottomRebelEntityIdle2.m_oString, a_fDeltaTime) &&
               !Unk7F122164(s_strABikiniBottomRebelEntityIdleLP.m_oString, a_fDeltaTime)) {
        return;
    } else {
        bReset = TTRUE;
    }
    if (bReset) {
        pAnim->Unk7F020DF4(s_strABikiniBottomRebelEntityIdle2.m_oString);
        pAnim->Unk7F020DF4(s_strABikiniBottomRebelEntityIdleLP.m_oString);
        pAnim->PlayAnimation(s_strABikiniBottomRebelEntityIdleLP.m_oString);
    }
}

// fn_7F122164
bool ABikiniBottomRebelEntity::Unk7F122164(const TPString8 &a_rName, TFLOAT a_fDeltaTime)
{
    if ((m_pAnimD0)->Unk7F020E64(a_rName)) {
        TFLOAT fTime = (m_pAnimD0)->Unk7F020F20(a_rName);
        TFLOAT fLimit = (m_pAnimD0)->Unk7F020F98(a_rName);
        fTime += a_fDeltaTime;
        return fTime >= fLimit;
    }
    return false;
}

// fn_7F1221EC
void ABikiniBottomRebelEntity::Unk146()
{
    if (!(m_pAnimD0)->Unk7F020E64(m_strUnk2F4))
        (m_pAnimD0)->PlayAnimation(m_strUnk2F4);
}

// fn_7F12223C
void ABikiniBottomRebelEntity::Unk7F12223C()
{
    for (TINT i = 0; i < 16 && m_apUnk2FC[i] != TNULL; i++) {
        m_apUnk2FC[i]->Unk7F08467C(this, TNULL);
    }
}

// fn_7F1222C8
void ABikiniBottomRebelEntity::Unk7F1222C8()
{
    TINT iUnk = m_iUnk2F0 ? m_iUnk408 : m_iUnk404;
    if (iUnk < 0)
        return;

    TUnk80195958 *pHolder = TUnk80195958::ms_pSingleton;
    TUnk80195958Inner *pInner = pHolder->m_pUnk58;
    TUnk80195958 *pTarget = pInner->m_pUnk60;
    TWCHAR *pString = T2Locale::ms_pSingleton->GetString(iUnk);
    pInner->m_pfUnk64(pTarget, pString, 0x190,
                     TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk58);
}
