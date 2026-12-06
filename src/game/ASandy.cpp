// Unit 0x7F0A87F4-0x7F0A9A08 (was game/Unk7F0A87F4.cpp): ASandy
// (include/game/ASandy.h).

#include "game/ASandy.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/ANTWorldEntity.h"
#include "game/AWaypointEntity.h"
#include "game/ASSeq.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/ASSeqController.h"
#include "game/ARandom.h"
#include "game/AMotorComponent.h"
#include "game/ASandyBehaviourEscort.h"
#include "game/ASanyEscortSchedule.h"
#include "game/TUnk7F074AB4.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0154C0.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195958.h"
#include "game/AAINetwork.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F01D9B8.h"
#include "game/TUnk7F1E5D34.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F21B410.h"
#include "toshi/TPString8Static.h"
#include "toshi/TColor.h"
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F20E260.h"

#include "toshi/TTextureFactory.h"
#include <new>

// The closest-node vector's Size() is copied out of line here.
template <>
TINT T2Vector<AAINodeHash::NodeRef, AAINetwork::MAX_NODES>::Size() const;


extern TPString8 g_strAnimFollow __asm__("lbl_80196F28");
extern TPString8 g_strAnimFollowCheck __asm__("lbl_80196F2C");

TClass *ASandy::GetClass() const { return &ms_oClass; }

TObject *ASandy::CreateTObject()
{
    return new ASandy("sandy");
}

TObject *ASandy::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) ASandy("sandy");
}

void ASandy::InitialiseClass() {}

void ASandy::DeinitialiseClass() {}

TClass ASandy::ms_oClass("ASandy", &AFriendEntity::ms_oClass, ASandy::CreateTObject,
                         ASandy::CreateTObjectInPlace, ASandy::InitialiseClass,
                         ASandy::DeinitialiseClass, 0x10000, sizeof(ASandy), 16);

// Sandy's animation names, and the colour of her icon (set by the static
// initialiser, after the strings).
static TPString8Static s_strEscortIdleLp __asm__("lbl_80127560") = "escort_idle_lp";
static TPString8Static s_strFollowMe __asm__("lbl_8012756C") = "follow_me";
static TPString8Static s_strIdleLp __asm__("lbl_80127578") = "idle_lp";
static TColor s_oIconColour __asm__("lbl_801973A0") = TColor(0xFFC4007F);

ASandy::ASandy(const TCHAR *a_szName)
    : AFriendEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName, 0))
{
    m_pUnk2F0 = TNULL;
    m_iUnk2F4 = 0;
    m_strUnk2F8.m_pPtr = TNULL;
    m_pUnk2FC = TNULL;
    m_iUnk308 = 0;

    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F07A5C4(0);

    m_oComponents.m_pMotor->Unk13(2.0f);
    m_fUnk80 = 0.4f;
    Unk7F082B04(TVector4(0.25f, 0.6f, 0.25f, 1.0f));
    Unk7F08461C(1);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
    m_fUnk15C = 2.5f;
    m_fUnk158 = 1.2f;

    m_iUnk17C = m_iUnk180 = TUnk8019599C::ms_pSingleton->m_pUnk00->m_iUnk18;

    Unk7F076680(new TUnk7F01D9B8(this));
    m_pHudElement->Unk7F0181B0(0);

    TUnk7F01D9B8 *pHud = m_pHudElement;
    TUINT32 uiColour = ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk20->m_fUnk2C * 255.0f) << 24) |
                       ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk20->m_fUnk30 * 255.0f) << 16) |
                       ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk20->m_fUnk34 * 255.0f) << 8) | 0xFF;
    pHud->m_pUnk20->m_uiUnk5C = uiColour;
    pHud->m_pUnk20->m_uiUnk58 = uiColour;
    m_pHudElement->m_pUnk20->m_fUnk54 = TUnk8019565C::ms_pSingleton->m_pUnk20->m_fUnk28;

    m_pUnk300 = new TUnk7F1E5D34(this, -0.6f);
    m_strUnk8 = "sandy";
    m_ucUnkB8 |= 0x40;
}

ASandy::~ASandy()
{
    if (m_pUnk300 != TNULL)
        delete m_pUnk300;

    if (m_pUnk2F0 != TNULL)
        delete m_pUnk2F0;
}

void *ASandy::Unk7F079730()
{
    ASandyBehaviourEscort *pBehaviour =
        static_cast<ASandyBehaviourEscort *>(ASandyBehaviourEscort::ms_oClass.CreateObject());
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ASandy::Unk7F0797A4()
{
    ASanyEscortSchedule *pSchedule =
        static_cast<ASanyEscortSchedule *>(ASanyEscortSchedule::ms_oClass.CreateObject());
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void ASandy::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069F8C(m_strUnk2F8, "TargetPath");
}

void ASandy::Unk7F084654()
{
    m_pUnk2FC = ANTWorldEntity::Unk7F0835F0(m_strUnk2F8);
    m_oComponents.m_pBehaviour->Unk7F1B9C04(m_pUnk2FC);
    m_pUnk2F0 = new TUnk7F21B410(this, Unk7F0A99A4());
    m_pUnk2F0->Unk7F21BED8(s_oIconColour.m_uiValue);
    ANTCharEntity::Unk7F084654();
}

void ASandy::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk2E4 == 0 && ASSeqController::ms_pSingleton->Unk7F23AC40() == 0) {
        m_iUnk2E4 = 1;
        Unk7F0A9800();
    }
    if (m_pUnk2F0 != TNULL) {
        TBOOL bFlag = 0;
        if (ASSeqController::ms_pSingleton->Unk7F23AC40() == 0) {
            if (Unk7F084614() != 0 && m_iUnk2F4 != 0)
                bFlag = 1;
        }
        m_pUnk2F0->m_iUnk6C = bFlag;
    }

    if (m_ucUnkB8 & 0x10)
        m_fUnk15C = 2.5f;
    else
        m_fUnk15C = 12.0f;
    m_oComponents.m_pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);

    if (m_iUnk294 != 0) {
        if (m_pHudElement != TNULL)
            m_pHudElement->m_pUnk20->Unk7F20DC08(1, 0);
        Unk7F07D8B4(a_fDeltaTime);
    }
    m_pUnk300->Unk7F1E621C(a_fDeltaTime);

    if (Unk7F084624() == 0x6C ||
        (Unk7F084624() == 2 && ASSeqController::ms_pSingleton->Unk7F23AC40() == 0)) {
        TVector4 vDiff;
        TVector4 vec;
        TUnk80195D14::Unk7F1C7134(vec, TUnk80195D14::ms_pSingleton);
        vDiff = vec;
        vDiff -= m_vTranslation;
        vDiff.NormaliseXZ();
        m_oComponents.m_pMotor->Unk25(vDiff);
    }

    if (!(m_fUnk304 <= 0.0f))
        m_fUnk304 -= a_fDeltaTime;
    AFriendEntity::Unk7F082B5C(a_fDeltaTime);
}


void ASandy::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TPString8 *pAnim = &pFrame->m_strName;
    if (pAnim->m_pPtr == g_strAnimFollowCheck.m_pPtr) {
        m_pAnimD0->PlayAnimation(g_strAnimFollow);
        return;
    }
    if (pAnim->m_pPtr == s_strFollowMe.m_oString.m_pPtr) {
        if (!(m_fUnk304 >= 0.0f))
            m_fUnk304 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(1.0f, 2.0f);
        return;
    }
    ANTCharEntity::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

void ASandy::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    ANTCharEntity::Unk7F084810(a_iState, a_fTime);
    if (a_iState == 0x83 && m_pAnimD0->Unk7F020E64(g_strAnimFollowCheck) == 0)
        m_pAnimD0->PlayAnimation(g_strAnimFollowCheck);
}

void ASandy::Unk7F07C2F0(TINT a_iUnk)
{
    if (Unk7F084624() == 2) {
        m_fUnk304 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(1.0f, 2.0f);
        return;
    }
    ANTCharEntity::Unk7F07C2F0(a_iUnk);
}

void ASandy::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() == 0x6C ||
        (Unk7F084624() == 2 && ASSeqController::ms_pSingleton->Unk7F23AC40() == 0)) {
        if (!(m_fUnk304 >= 0.0f) && Unk7F0A946C() != 0 &&
            static_cast<ASandyBehaviourEscort *>(static_cast<AAIBehaviour *>(m_oComponents.m_pBehaviour))->Unk7F0B5594() == 0 &&
            m_iUnk308 == 0) {
            if (m_pAnimD0->Unk7F020E64(s_strFollowMe.m_oString) == 0) {
                m_pAnimD0->PlayAnimation(s_strFollowMe.m_oString);
                TVector4 vDiff;
                TVector4 vec;
                TUnk80195D14::Unk7F1C7134(vec, TUnk80195D14::ms_pSingleton);
                vDiff = vec;
                vDiff -= m_vTranslation;
                vDiff.NormaliseXZ();
                m_oComponents.m_pMotor->Unk25(vDiff);
                Unk149();
            }
        } else if (m_pAnimD0->Unk7F020E64(s_strEscortIdleLp.m_oString) == 0 &&
                   m_pAnimD0->Unk7F020E64(s_strFollowMe.m_oString) == 0) {
            m_pAnimD0->PlayAnimation(s_strEscortIdleLp.m_oString);
        }
    } else {
        ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
    }
}

// The node search of Unk7F0A946C: at most 10 nodes within 6.0 of a waypoint.
static TINT s_iWaypointMaxNodes __asm__("lbl_80195A48") = 10;
static TFLOAT s_fWaypointNodeRange __asm__("lbl_80195A4C") = 6.0f;

TBOOL ASandy::Unk7F0A946C()
{
    AWaypointEntity *pEntity = static_cast<AWaypointEntity *>(m_oComponents.m_pBehaviour->Unk7F1B9C0C());
    while (pEntity != TNULL) {
        TVector4 vec = pEntity->m_vTranslation;
        AAINetwork::ClosestNodes &rNodes = AAINetwork::GetSingleton()->GetClosestNodes2(vec, s_iWaypointMaxNodes, s_fWaypointNodeRange, 0x80);
        if (rNodes.Size() > 0)
            return 0;
        pEntity = pEntity->m_pUnkD0;
    }
    return TTRUE;
}

static const TFLOAT s_afUnk80059460[4] = { 1.0f, 0.1f, 2.5f, 9.0f };

void ASandy::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    a_rOut = *(const TVector4 *)s_afUnk80059460;
}

void ASandy::Unk7F084690()
{
    if (m_pUnk300->m_iUnk18 == 0)
        m_pUnk300->Unk7F1E5FF8();
    AFriendEntity::Unk7F084690();
    ((ANickToonsWorldState *)TUnk80195958::ms_pSingleton)->Unk7F06E538(TUnk801956A0::ms_pSingleton->Unk7F0279E0());
}

TBOOL ASandy::Unk7F0A95A0()
{
    return m_pAnimD0->Unk7F020E64(s_strFollowMe.m_oString);
}

void ASandy::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    ASandyBehaviourEscort *pBehaviour = static_cast<ASandyBehaviourEscort *>(static_cast<AAIBehaviour *>(m_oComponents.m_pBehaviour));
    TUnk7F0A95CC *pCommand = static_cast<TUnk7F0A95CC *>(a_pUnk2);
    if (pCommand != TNULL) {
        switch (pCommand->m_iCommand) {
        case 0:
            if (pBehaviour->Unk7F0B5594() == 0)
                pBehaviour->Unk7F0B55A8();
            return;
        case 1:
            break;
        case 2: {
            ANTWorldEntity *pTarget = pCommand->m_pTarget;
            Unk7F084118(pTarget->m_vTranslation);
            Unk7F082720();
            m_pUnk2FC = pTarget;
            pBehaviour->Unk7F1B9C04(pTarget);
            pBehaviour->Unk7F0B55A8();
            m_iUnk2F4 = 0;
            return;
        }
        }
    }
    if (pBehaviour->Unk7F0B5594() != 0) {
        pBehaviour->Unk7F0B559C();
        m_iUnk2F4 = 1;
    }
}

TBOOL ASandy::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (a_iUnk1 == TNULL) {
        const TCHAR *szName = a_pUnk2->GetName();
        if (TStringManager::String8CompareNoCase(szName, "L5_CS_TXT2") == 0) {
            ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(),
                                                          "NToons Entity Instance05", 0));
            m_iUnk22C = 1;
            Unk7F08461C(0);
            m_iUnk2F4 = 0;
            Unk147();
            m_iUnk308 = 1;
            if (m_pHudElement != TNULL) {
                TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(m_pHudElement);
                if (m_pHudElement != TNULL)
                    delete m_pHudElement;
                m_pHudElement = TNULL;
            }
        }
    }
    return ANTCharEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

void ASandy::Unk7F0A9800()
{
    m_pHudElement->Unk7F017438(1);
}

template <>
TINT T2Vector<AAINodeHash::NodeRef, AAINetwork::MAX_NODES>::Size() const
{
    return m_iNumElements;
}

// Defined here, not in the header: APatrick's unit has its own "" before
// "Sandy" in .rodata.
inline const TCHAR *ASandy::Unk7F0A99A4() { return "Sandy"; }
