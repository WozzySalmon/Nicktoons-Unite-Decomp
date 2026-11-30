// Unit 0x7F137CA0-0x7F138780: APropSprinkler (include/game/APropSprinkler.h).

#include <new>
#include "game/APropSprinkler.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F19D954.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F069E78.h"

TDEFINE_CLASS(APropSprinkler, AWorldPropAnimated, 0x10000, 16);

APropSprinkler::APropSprinkler()
    : AWorldPropAnimated(g_strSplashShieldImpact)
{
    TUnk7F067434 *pSet;
    TUnk7F067DE0 *pList;
    m_iUnk188 = 1;
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        pSet = (TUnk7F067434 *)(TUINT)oModel->m_pUnk18->m_iUnk44;
    }
    pList = TNULL;
    if (pSet) {
        pList = new TUnk7F067DE0();
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
            pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)oModel->m_pUnk04);
        }
        m_pUnk20->m_pList = pList;
    }

    Unk7F08461C(1);
    Unk7F082720();
    m_oListener.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F13839C, 0);
    m_pWeapon = new AWeaponWaterSpray();
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        m_pWeapon->Unk7F19C988(oModel, -1);
    }
}

APropSprinkler::~APropSprinkler()
{
    delete m_pWeapon;
    m_oListener.Disconnect();
}

void APropSprinkler::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
    m_pWeapon->Unk7F18BA0C(a_fDeltaTime);
}

void APropSprinkler::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TVector4 *pPos = &m_vTranslation;
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * Unk7F084640()->y;
    m_pUnk20->m_vUnk10 = vPos;
    m_pUnk20->m_vUnk20 = vPos;
}

void APropSprinkler::Unk7F084118(const TVector4 &a_rcPosition)
{
    const TVector4 *pPos = &a_rcPosition;
    AWorldPropAnimated::Unk7F084118(a_rcPosition);

    TVector4 vPos = *pPos + TVector4::VEC_NEGY * Unk7F084640()->y;
    m_pUnk20->m_vUnk10 = vPos;
    m_pUnk20->m_vUnk20 = vPos;
}

void APropSprinkler::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    AWorldPropAnimated::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropSprinkler::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TVector4 oVec;
    TVector4 *pVec = &oVec;

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    a_pProperties->Unk7F069EB8(*pVec, "AABBDimensions");
    pVec->Multiply(0.5f);
    Unk7F082B04(*pVec);
}

TBOOL Unk7F13839C(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<APropSprinkler *>(a_pCaller)->Unk7F1383BC(a_pOwner, static_cast<TUnk7F19D954Data *>(a_pData));
}

TINT APropSprinkler::Unk7F1383BC(void *a_pUnk, TUnk7F19D954Data *a_pData)
{
    TINT iCount = a_pData->GetCount();
    TUnk7F19D954Entry *pEntry = &a_pData->m_aEntries[0];

    for (TINT i = 0; i < iCount; i++, pEntry++) {
        if (pEntry->m_iType == 2)
            Unk7F138434(a_pUnk, pEntry->m_pBreakpoint);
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

void APropSprinkler::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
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

void APropSprinkler::Unk7F082814(TBOOL a_bOn)
{
    ANTWorldEntity::Unk7F082814(a_bOn);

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
    m_pAnimD0->Unk7F0210AC();
}
