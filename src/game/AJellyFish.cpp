// Unit 0x7F0D38A4-0x7F0D531C (was game/Unk7F0D38A4.cpp): AJellyFish
// (include/game/AJellyFish.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TClass.h"
#include "toshi/T2SList.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/AJellyFish.h"
#include "game/TUnk7F129738.h"
#include "game/AJellyFishBehaviour.h"
#include "game/AJellyFishSchedule.h"
#include "game/AStaticMotor.h"
#include "game/AAINavigator.h"
#include "game/APropTramp.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk801958E8.h"

// Pooled strings built by this unit's static initialiser (in this order).
static TPString8Static s_strAJellyFishName = "jellyfish";
static TPString8Static s_strAJellyFishIdle = "idle_lp";
static TPString8Static s_strAJellyFishWalk = "walk_lp";
static TPString8Static s_strAJellyFishRun = "run_lp";
static TPString8Static s_strAJellyFishRecoil = "recoil";
static TPString8Static s_strAJellyFishBounce = "anim_bounce";
static TPString8Static s_strAJellyFishZap = "jellyfishzap";
static TPString8Static s_strAJellyFishStunned = "jellyfish_stunned";
static TPString8Static s_strAJellyFishStunnedLp = "jellyfish_stunned_lp";
static TPString8Static s_strAJellyFishAwake1 = "jellyfish_awake1";
static TPString8Static s_strAJellyFishAwake2 = "jellyfish_awake2";
static TPString8Static s_strAJellyFishMat = "mat";

TDEFINE_CLASS(AJellyFish, APropPlatform, 0x10000, 16);

AJellyFish::AJellyFish()
    : APropPlatform(s_strAJellyFishName.m_oString, 1)
{
    m_iUnk268 = -1;
    Unk7F08461C(1);
    Unk7F0D3C04();
    Unk7F0D3C78();
    Unk7F0D3CE8();
    Unk7F082720();
    APropPlatform::Unk7F082B04(TVector4(0.64f, 1.0f, 0.64f, 1.0f));
    m_fUnk80 = 1.0f;
    m_fUnk190 = 0.9f;
    Unk7F0D4058(0);

    m_pTramp = new APropTramp(TPString8::Create(TUnk80196050::GetTPString8Pool(), "jellyfish_giant", TNULL), 0);
    m_pTramp->m_fUnk190 = 3.5f;
    m_pTramp->Unk7F08461C(0);
    m_pTramp->Unk7F0823C4(0);
    m_pTramp->m_pUnk20->m_iUnk38 = lbl_80197CF8;
    m_pTramp->m_iUnk24 = lbl_80197CF8;
    m_pUnk260 = TNULL;
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 1.85f);
}

AJellyFish::~AJellyFish()
{
    delete m_pTramp;
}

void AJellyFish::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropPlatform::Unk7F0828CC(a_pProperties);
    m_iUnk1D0 = 0;
    m_iUnk170 = 1;
}

void AJellyFish::Unk7F0D3BCC()
{
    m_oComponents.m_pBehaviour->Unk7F1B7760();
}

TObject *AJellyFish::Unk7F0D3C04()
{
    AJellyFishBehaviour *pBehaviour = (AJellyFishBehaviour *)AJellyFishBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AJellyFish::Unk7F0D3C78()
{
    AJellyFishSchedule *pSchedule = (AJellyFishSchedule *)AJellyFishSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void AJellyFish::Unk7F0D3CE8()
{
    AStaticMotor *pMotor = (AStaticMotor *)AStaticMotor::ms_oClass.CreateObject();
    pMotor->Unk10(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pMotor);
}

void AJellyFish::Unk7F0D3D58()
{
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->Unk10(this);
    pNavigator->m_pUnk0C = this;
    pNavigator->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pNavigator);
}

void AJellyFish::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnkCC != 0)
        return;

    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_pTramp->m_iUnk170 == 2) {
        m_pTramp->Unk7F082B5C(a_fDeltaTime);
        return;
    }

    if (m_pUnk260 != TNULL) {
        TVector4 vGoal = m_pUnk260->Unk7F12A1E4();
        if (TVector4::VEC_ZERO.IsEqual(vGoal) != 0) {
            m_pUnk260 = TNULL;
            Unk7F0D4D1C(1);
        }
    }

    Unk7F0D4A50(a_fDeltaTime);
    Unk7F0D4604(a_fDeltaTime);

    switch (Unk7F084624()) {
    case 0x31:
        if (TVector4::VEC_ZERO.IsEqual(m_oUnk1C0) != 1) {
            Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
        }
        break;
    case 0x2D:
        if (m_iUnk264 == 0 || m_iUnk264 == 5)
            Unk7F0D3F80();
        break;
    }
}

void AJellyFish::Unk7F0D3F80()
{
    TUnk7F068444 *pResult = TUnk801958E8::ms_pSingleton->Unk7F062DA0(m_vTranslation, Unk7F084640(), m_pUnk20, TNULL, 0, -0x93, 0x27);
    if (pResult == TNULL)
        return;

    if ((TUINT32)(pResult->m_iUnk3C - 1) > 1)
        return;

    // The hit stores the entity's TObject; the entity starts 0x18 before it.
    TObject &rObject = *pResult->m_pUnk34;
    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
    if (m_oComponents.m_pBehaviour->Unk7F1B833C(static_cast<ANTCharEntity *>(&rEntity)) != 0)
        rEntity.Unk7F084650(static_cast<TObject *>(this), 0x41, &m_vTranslation);
}

void AJellyFish::Unk7F0D4058(TINT a_iUnk)
{
    m_iUnk264 = a_iUnk;
    if (a_iUnk == 2) {
        m_pTramp->Unk7F083FF4(Unk7F083F24());
        m_pTramp->Unk7F084118(m_vTranslation);
    }
}

void AJellyFish::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    const TClass *pCharClass = &ANTCharEntity::ms_oClass;
    if (a_rObject.GetClass()->IsA(pCharClass) == 0)
        return;

    TINT iState = m_iUnk264;
    switch (iState) {
    case 0:
    case 5: {
        if (Unk7F084624() == 0x2D)
            break;

        ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
        ((AJellyFishSchedule *)pComponent)->Unk7F1C1548(0x29);
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
        rEntity.Unk7F084650(static_cast<TObject *>(this), 0x41, &m_vTranslation);
        break;
    }
    case 2:
        if (s_strAJellyFishMat.m_oString.m_pPtr != ((TPString8 *)a_pUnk3)->m_pPtr)
            break;
        m_pTramp->Unk7F084118(m_vTranslation);
        m_pTramp->Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
        if (m_pTramp->m_iUnk170 == 1) {
            m_pTramp->m_iUnk170 = iState;

            ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
            ((AJellyFishSchedule *)pComponent)->Unk7F1C1548(0x2C);
        }
        break;
    }
}

void AJellyFish::Unk7F15092C(ANTWorldEntity *a_pEntity)
{
    if (m_iUnk264 != 0 && m_iUnk264 != 5)
        return;
    if (Unk7F084624() == 0x2D)
        return;

    ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
    ((AJellyFishSchedule *)pComponent)->Unk7F1C1548(0x29);
    a_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x41, &m_vTranslation);
}

void AJellyFish::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (Unk7F084624() == 0x83)
        return;
    m_oComponents.m_pBehaviour->Unk7F1B88AC((TObject *)a_pUnk, a_iUnk, *a_pOut);
}

void AJellyFish::Unk7F084810(TINT a_iUnk1, TFLOAT a_fUnk)
{
    if (a_iUnk1 == Unk7F084624())
        return;

    ANTWorldEntity::Unk7F084810(a_iUnk1, a_fUnk);
    Unk7F0D48F4(a_iUnk1);
}

void AJellyFish::Unk7F0D4604(TFLOAT a_fDeltaTime)
{
    TVector4 vDir = m_oComponents.m_pMotor->Unk24();
    vDir.NormaliseXZ();

    TFLOAT fOut = 0.5f;
    this->Unk7F082520(vDir, a_fDeltaTime, fOut, 0.05f, lbl_801984C8, 0.1f, 1.0f, 18.0f);

    m_pAnimD0->GetModelRef()->Unk7F05BD54(m_vTranslation, Unk7F084050());
}

void AJellyFish::Unk7F0D4780(const TVector4 &a_rFrom, const TVector4 &a_rTo, TVector4 &a_rOut)
{
    APropPlatform::Unk7F14FEEC(a_rFrom, a_rTo, &a_rOut, m_fUnk190);

    m_oUnk1B0 = a_rFrom;
    m_oUnk1C0 = a_rTo;
    m_vUnk1E0 = a_rOut;

    TVector4 vDir = a_rTo - a_rFrom;
    vDir.NormaliseXZ();
    m_oComponents.m_pMotor->Unk25(vDir);
}

void AJellyFish::Unk7F0D48F4(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 2:
        switch (m_iUnk264) {
        case 2: Unk7F0D4A00(s_strAJellyFishStunnedLp.m_oString); break;
        case 3: Unk7F0D4A00(s_strAJellyFishAwake1.m_oString); break;
        case 4: Unk7F0D4A00(s_strAJellyFishAwake2.m_oString); break;
        }
        break;
    case 0x2F: Unk7F0D4A00(s_strAJellyFishAwake2.m_oString); break;
    case 3: Unk7F0D4A00(s_strAJellyFishRecoil.m_oString); break;
    case 0x2E: Unk7F0D4A00(s_strAJellyFishStunned.m_oString); break;
    case 0x2D: Unk7F0D4A00(s_strAJellyFishZap.m_oString); break;
    case 0x31: Unk7F0D4A00(s_strAJellyFishWalk.m_oString); break;
    case 0x30: m_pAnimD0->PlayAnimation(s_strAJellyFishBounce.m_oString); break;
    }
}

TBOOL AJellyFish::Unk7F0D4A00(const TPString8 &a_rName)
{
    if (m_pAnimD0->Unk7F020E64(a_rName) == 0) {
        m_pAnimD0->PlayAnimation(a_rName);
        return TFALSE;
    }
    return TTRUE;
}

void AJellyFish::Unk7F0D4A50(TFLOAT a_fDeltaTime)
{
    if (Unk7F084624() != 2)
        return;
    switch (m_iUnk264) {
    case 2: Unk7F0D4A00(s_strAJellyFishStunnedLp.m_oString); break;
    case 0: Unk7F0D4A00(s_strAJellyFishIdle.m_oString); break;
    case 3: Unk7F0D4A00(s_strAJellyFishAwake1.m_oString); break;
    case 4: Unk7F0D4A00(s_strAJellyFishAwake2.m_oString); break;
    }
}

TINT AJellyFish::Unk7F0D4B14()
{
    if (m_pUnk260 != TNULL) {
        TVector4 vDir = GetTranslation() - m_pUnk260->Unk7F12A1E4();
        vDir.Normalise();
        vDir.Multiply(m_fUnk80);
        TVector4 vResult = m_pUnk260->Unk7F12A1E4() + vDir;
        m_oUnk1C0 = vResult;
        m_iUnk268 = 2;
        return 1;
    }

    if (m_oEntries.Unk7F0D5074() > 1) {
        if (m_iUnk194 + 1 >= m_oEntries.Unk7F0D5074())
            m_oUnk1C0 = m_oEntries.GetEntries()[0].m_oUnk10.m_oPos;
        else
            m_oUnk1C0 = m_oEntries.GetEntries()[m_iUnk194 + 1].m_oUnk10.m_oPos;
        m_iUnk268 = 1;
        return 1;
    }

    m_oUnk1C0 = TVector4::VEC_ZERO;
    m_iUnk268 = -1;
    return 0;
}

void AJellyFish::Unk7F0D4D1C(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_pUnk260 != TNULL)
            Unk7F0D505C(m_pUnk260);
        if (m_iUnk268 == 1) {
            m_iUnk194++;
            if (m_iUnk194 >= m_oEntries.Unk7F0D5074() - 1)
                m_iUnk194 = 0;
        }
    }
    Unk7F150388();
    m_iUnk268 = -1;
    m_iUnk1F0 = 0;
    m_vUnk1E0 = TVector4::VEC_ZERO;
    m_oUnk1B0 = TVector4::VEC_ZERO;
    m_oUnk1C0 = TVector4::VEC_ZERO;
    Unk7F084810(2, -1.0f);
}

void AJellyFish::Unk7F0D4E44(TUnk7F129738 *a_pUnk)
{
    if (m_pUnk260 == TNULL) {
        m_pUnk260 = a_pUnk;
        m_iUnk1F0 = 0;

        ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
        ((AJellyFishSchedule *)pComponent)->Unk7F1C1548(0x2E);
        return;
    }

    TVector4 vNew = a_pUnk->Unk7F12A1E4();
    TFLOAT fNew = TVector4::DistanceSq(vNew, m_vTranslation);
    TVector4 vOld = m_pUnk260->Unk7F12A1E4();
    TFLOAT fOld = TVector4::DistanceSq(vOld, m_vTranslation);
    if (fNew >= fOld)
        return;

    m_pUnk260 = a_pUnk;
    m_iUnk1F0 = 0;

    ANTEntityComponent *pComponent = FindComponent<AJellyFishSchedule>();
    ((AJellyFishSchedule *)pComponent)->Unk7F1C1548(0x2E);
}

void AJellyFish::Unk7F0D505C(TUnk7F129738 *a_pUnk)
{
    if (m_pUnk260 == a_pUnk)
        m_pUnk260 = TNULL;
}

TINT TUnk7F0D5074::Unk7F0D5074()
{
    return m_iNumElements;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT AJellyFish_StrippedMinusOne() { return -1.0f; }
