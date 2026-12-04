// Unit 0x7F15C208-0x7F15D3E0 (was game/Unk7F15C208.cpp): APropTramp
// (include/game/APropTramp.h), a trampoline world prop.

#include <new>
// The original's .rodata has these strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/APropTramp.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ACameraCollisionEdge.h"
#include "game/APlayerEntity.h"
#include "game/APlayerInputComponent.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F02496C.h"
#include "game/ASoundManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196E4C __asm__("lbl_80196E4C");
extern TPooledString8 *lbl_80197128 __asm__("lbl_80197128");

// A helper in the named-animation unit; the matrix is built from the prop's
// transform and the model is taken from its animatable object.

TDEFINE_CLASS(APropTramp, AWorldPropAnimated, 0x10000, 16);

APropTramp::APropTramp()
    : AWorldPropAnimated(), m_aUnk174(&lbl_80197624, 4, 4)
{
    m_iUnk170 = 0;
    m_fUnk190 = 3.5f;
    m_pUnk198 = TNULL;
    m_iUnk19C = 0x46;
    m_ucUnkB8 |= 0x80;
    m_pUnk194 = TNULL;
}

APropTramp::APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner)
    : AWorldPropAnimated(a_rName), m_aUnk174(&lbl_80197624, 4, 4)
{
    m_pUnk198 = a_pOwner;
    m_iUnk170 = 0;
    m_pUnk20 = new TUnk7F068444((TObject *)this, -1);
    m_fUnk190 = 3.5f;
    m_pUnk194 = TNULL;
    m_iUnk19C = 0x46;
    m_ucUnkB8 |= 0x80;

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
    TUnk7F067434 *pSet = (TUnk7F067434 *)oModel->m_pUnk18->m_iUnk44;
    if (pSet != TNULL) {
        m_pUnk20->m_pList = new TUnk7F067DE0();
        m_pUnk20->m_pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)oModel->m_pUnk04);
    }
    Unk7F08461C(1);
    Unk7F082720();
    Unk7F07DB8C();
}

APropTramp::~APropTramp()
{
    if (m_pAnimD0 != TNULL && m_pUnk194 != TNULL) {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
        oSet->Unk7F023B6C(m_pUnk194);
    }
    if (m_pUnk194 != TNULL)
        delete m_pUnk194;
}

void APropTramp::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
    TMatrix44 m = Unk7F083F24();
    oModel->Unk7F05BBDC(m);
    TFLOAT f = -13.0f - m.m_f44;

    for (TINT i = 0; i < m_aUnk174.Size(); i++) {
        ANTWorldEntity *pEntity = m_aUnk174[i];
        TBOOL bSkip = TTRUE;
        if (pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass) != TFALSE) {
            TINT iType = pEntity->Unk7F084624();
            if (iType == 0x85 || iType == 0x86)
                bSkip = TFALSE;
        } else {
            bSkip = pEntity->m_oComponents.m_pMotor->Unk7F0BB158();
        }
        if (bSkip == TFALSE)
            continue;

        if (pEntity->GetClass()->IsA(&APlayerEntity::ms_oClass) != TFALSE)
            ((APlayerEntity *)pEntity)->Unk7F0A3240();

        TVector4 vPos;
        pEntity->m_oComponents.m_pMotor->Unk17(vPos);

        APlayerInputComponent *pInput = TNULL;
        T2SList<ANTEntityComponent>::Iterator it = pEntity->m_oComponentList.m_oRoot.Next();
        T2SList<ANTEntityComponent>::Iterator end = &pEntity->m_oComponentList.m_oRoot;
        for (; it != end; it++) {
            if (it->GetClass()->IsA(&APlayerInputComponent::ms_oClass) == TTRUE) {
                pInput = (APlayerInputComponent *)(ANTEntityComponent *)it;
                break;
            }
        }
        if (pInput != TNULL) {
            TFLOAT fLen = pInput->m_vUnk1C.Magnitude();
            TFLOAT fDiv = (TFLOAT)pInput->m_iUnk30;
            if (fLen / fDiv > 0.0f) {
                TVector4 v(0.0f, f, 1.0f, 1.0f);
                pEntity->m_oComponents.m_pMotor->Unk7F0BB154(v, 0.0f, -15.0f);
            } else {
                TVector4 v(-vPos.x, f, -m.m_f22, 1.0f);
                pEntity->m_oComponents.m_pMotor->Unk7F0BB154(v, 0.0f, -15.0f);
            }
        } else {
            TVector4 v(-vPos.x, f, -m.m_f22, 1.0f);
            pEntity->m_oComponents.m_pMotor->Unk7F0BB154(v, 0.0f, -15.0f);
        }
        pEntity->Unk7F084810(0x14, -1.0f);
    }
    m_aUnk174.Clear();
    if (m_pAnimD0->Unk7F020ECC(lbl_80196E4C) != TFALSE && m_iUnk170 != 0)
        m_iUnk170 = 0;
}

void APropTramp::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);
    TVector4 v = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = v;
}

void APropTramp::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);
    TVector4 v = Unk7F0847A8();
    m_pUnk20->m_vUnk10 = v;
}

void APropTramp::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk,
                             void *a_pUnk2, void *a_pUnk3)
{
    TVector4 *a_pVelocity = (TVector4 *)a_pUnk2;
    TPooledString8 **a_ppMaterial = (TPooledString8 **)a_pUnk3;
    if (lbl_80197128 == *a_ppMaterial)
        return;

    if (a_rObject.GetClass()->IsA(&ANTCharEntity::ms_oClass) == TFALSE)
        return;
    T2DynamicVector<ANTWorldEntity *>::Iterator begin = m_aUnk174.Begin();
    T2DynamicVector<ANTWorldEntity *>::Iterator end = m_aUnk174.End();
    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(a_rObject);
    for (; begin.Index() != end.Index() || begin.m_pVector != end.m_pVector; begin.m_iIndex++) {
        ANTWorldEntity *pEntity = begin.Value();
        if (rEntity.GetClass()->operator==(*pEntity->GetClass()) != TFALSE)
            return;
    }
    if (rEntity.m_vTranslation.y > m_vTranslation.y)
        return;
    if (a_pVelocity->Unk7F299154(TVector4::VEC_NEGY) <= -1.0f)
        return;
    m_aUnk174.PushBack(&rEntity);
    if (m_pUnk198 != TNULL && m_pUnk198->GetClass()->IsA(&APropPlatform::ms_oClass) != TFALSE) {
        m_pUnk198->Unk7F150928();
    }
    if (m_pUnk198 != TNULL)
        ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk19C, m_vTranslation.AsVector3(), -1.0f);
    if (m_pUnk194 != TNULL) {
        m_pAnimD0->PlayAnimation(lbl_80196E4C);
        TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
        if (pAnim != TNULL)
            pAnim->Unk7F0246C8(m_fUnk190);
    }
    m_iUnk170 = 1;
}

void APropTramp::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TINT iSound = -1;
    a_pProperties->Unk7F069AA8(iSound, "BounceSound");
    m_iUnk19C = iSound;
    if (iSound == -1)
        m_iUnk19C = 0x46;
    Unk7F07DB8C();
    TVector4 v;
    const TCHAR *szDims = "AABBDimensions";
    TUnk7F069E78 *pProps = a_pProperties;
    pProps->Unk7F069EB8(v, szDims);
    Unk7F082B04(v);
    m_pUnk20->m_iUnk38 = lbl_80197CF8 | 0x10;
}

void APropTramp::Unk7F13D4A4(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB,
                             const TCHAR *a_szName, void *a_pUnk)
{
    TVector4 a[3];
    for (TINT i = 0; i < 3; i++)
        a[i] = ((const TVector4 *)a_pTransform)[i];
    TVector4 v = *a_pAABB;
    AWorldPropAnimated::Unk7F13D4A4((const TMatrix44 *)a, &v, a_szName, a_pUnk);
    m_pUnk20->m_iUnk38 = lbl_80197CF8 | 0x10;
    m_iUnk19C = 0x46;
    Unk7F07DB8C();
}

void APropTramp::Unk7F07DB8C()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet;
    }

    m_pUnk194 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 vec;
    TBOOL bAdded;
    {
        TRef<AModelInstance> oModel;
        oModel = m_pAnimD0->GetModelInstance();
        bAdded = m_pUnk194->Unk7F02322C(&lbl_80196E4C, oModel->Unk7F05BBAC(), vec);
    }
    if (bAdded == TTRUE) {
        pSet->Unk7F023B34(m_pUnk194);
        return;
    }
    delete m_pUnk194;
    m_pUnk194 = TNULL;
}

void APropTramp::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20 != TNULL)
        m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}
