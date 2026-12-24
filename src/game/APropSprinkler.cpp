// Unit 0x7F137CA0-0x7F138780: APropSprinkler (include/game/APropSprinkler.h).

#include <new>
#include "game/APropSprinkler.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F19D954.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropSprinkler, AWorldPropAnimated, 0x10000, 16);

APropSprinkler::APropSprinkler()
    : AWorldPropAnimated(g_strSplashShieldImpact)
{
    ACollisionModelSet *pSet;
    ACollisionModelInstance *pList;
    m_iUnk188 = 1;
    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), 0);

    pSet = m_pAnimD0->GetModelRef()->m_pUnk18->m_pCollision;
    pList = TNULL;
    if (pSet) {
        pList = new ACollisionModelInstance();
        pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_pAnimD0->GetModelRef()->m_pUnk04);
        m_pUnk20->m_pList = pList;
    }

    SetVisible(1);
    ResetComponents();
    m_oListener.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F13839C, 0);
    m_pWeapon = new AWeaponWaterSpray();
    m_pWeapon->Unk7F19C988(m_pAnimD0->GetModelRef(), -1);
}

APropSprinkler::~APropSprinkler()
{
    delete m_pWeapon;
    m_oListener.Disconnect();
}

void APropSprinkler::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 *pPos = &m_vTranslation;
    AWorldPropAnimated::SetMatrix(a_rcTransform);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pUnk20->m_vUnk10 = vPos;
}

void APropSprinkler::SetPosition(const TVector4 &a_rcPosition)
{
    const TVector4 *pPos = &a_rcPosition;
    AWorldPropAnimated::SetPosition(a_rcPosition);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * GetHalfSize()->y;
    m_pUnk20->m_vUnk10 = vPos;
}

void APropSprinkler::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);
    m_pWeapon->Unk7F18BA0C(a_fDeltaTime);
}

void APropSprinkler::SetHalfSize(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    AWorldPropAnimated::SetHalfSize(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropSprinkler::ProcessParams(AEntityParams *a_pProperties)
{
    TVector4 oVec;

    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    a_pProperties->Unk7F069EB8(oVec, "AABBDimensions");
    TVector4 *pVec = &oVec;
    pVec->Multiply(0.5f);
    SetHalfSize(*pVec);
}

TBOOL Unk7F13839C(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<APropSprinkler *>(a_pCaller)->Unk7F1383BC(a_pOwner, static_cast<TUnk7F19D954Data *>(a_pData));
}

TINT APropSprinkler::Unk7F1383BC(void *a_pUnk, TUnk7F19D954Data *a_pData)
{
    TINT iCount = a_pData->GetCount();
    for (TINT i = 0; i < iCount; i++) {
        if (a_pData->m_aEntries[i].m_iType == 2)
            Unk7F138434(a_pUnk, a_pData->m_aEntries[i].m_pBreakpoint);
    }
    return 1;
}

void APropSprinkler::Unk7F138434(void *a_pUnk, AAnimationBreakpointFrame *a_pFrame)
{
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (a_pFrame->GetClass() == pClass) {
        if (a_pFrame->m_strName == g_strStartFiring)
            m_pWeapon->Unk7F19CAD4(0);
        else if (a_pFrame->m_strName == g_strStopFiring)
            m_pWeapon->Unk7F19CB40();
    }
}

void APropSprinkler::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk188)
        Unk7F138650();
    else if (m_ucUnkB8 & 0x10)
        Unk7F138628();
    m_iUnk188 ^= 1;
}

void APropSprinkler::Unk7F083758(TVector4 &a_rOut)
{
    TVector4 v(0.5f, 0.5f, 1.4f, 1.0f);
    a_rOut = v;
}

// A stand-in for a stripped member: the original's .rodata has an
// unreferenced -1.0f after Unk7F083758's constants. The real body is unknown.
TSTRIPPED TFLOAT APropSprinkler::UnkStripped()
{
    return -1.0f;
}

void APropSprinkler::Unk7F084714(TINT a_iUnk)
{
    if (a_iUnk) {
        Unk7F138650();
        m_iUnk188 = 0;
    } else {
        Unk7F138628();
        m_iUnk188 = 1;
    }
}

void APropSprinkler::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);

    if (m_iUnk188) {
        if (a_bOn)
            Unk7F138628();
        else
            Unk7F138650();
    }
}

void APropSprinkler::Unk7F138628()
{
    m_pAnimD0->PlayAnimation(g_strAnimMove);
}

void APropSprinkler::Unk7F138650()
{
    m_pWeapon->Unk7F19CB40();
    m_pAnimD0->KillAllAnimations();
}
