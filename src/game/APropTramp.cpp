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

extern TPString8 lbl_80197128 __asm__("lbl_80197128");

// A helper in the named-animation unit; the matrix is built from the prop's
// transform and the model is taken from its animatable object.

TDEFINE_CLASS(APropTramp, AWorldPropAnimated, 0x10000, 16);

APropTramp::APropTramp()
    : AWorldPropAnimated(), m_iUnk170(0), m_aUnk174(&lbl_80197624, 4, 4), m_fUnk190(3.5f), m_pUnk194(TNULL), m_pUnk198(TNULL), m_iUnk19C(0x46)
{
    m_ucUnkB8 |= 0x80;
}

APropTramp::APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner)
    : AWorldPropAnimated(a_rName), m_iUnk170(0), m_aUnk174(&lbl_80197624, 4, 4), m_fUnk190(3.5f),
      m_pUnk194(TNULL), m_pUnk198(a_pOwner), m_iUnk19C(0x46)
{
    m_ucUnkB8 |= 0x80;
    m_pUnk20 = new TUnk7F068444(this, -1);
    TUnk7F067434 *pSet = m_pAnimD0->GetModelRef()->m_pUnk18->m_pCollision;
    if (pSet) {
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_pAnimD0->GetModelRef()->m_pUnk04);
        m_pUnk20->m_pList = pList;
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

void APropTramp::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    m_pAnimD0->GetModelRef()->Unk7F05BBDC(Unk7F083F24());

    // Bounces every character that landed on the trampoline this frame.
    for (TINT i = 0; i < m_aUnk174.Size(); i++) {
        ANTCharEntity *pEntity = m_aUnk174.At(i);
        AMotorComponent *pMotor = pEntity->m_oComponents.m_pMotor;
        TBOOL bBounce = TTRUE;
        if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
            if (m_aUnk174.At(i)->Unk7F084624() == 0x85 || m_aUnk174.At(i)->Unk7F084624() == 0x86)
                bBounce = TFALSE;
        } else {
            bBounce = pMotor->Unk7F0BB158();
        }
        if (!bBounce)
            continue;

        if (m_aUnk174.At(i)->IsA(&APlayerEntity::ms_oClass))
            ((APlayerEntity *)(ANTCharEntity *)m_aUnk174.At(i))->Unk7F0A3240();

        // FRAMEGAP: the original leaves 0x18..0x27 unused here, so its
        // FindComponent iterator and vector temporaries sit at 0x28 where
        // ours sit at 0x18. Frame size and every instruction otherwise match.
        // Diagnosis (tested): a 16-byte temporary that nothing writes (a
        // TVector4() from the empty constructor) made in the condition of
        // `if (...->Unk7F080388())` below gives the original exactly; an
        // unused local at the start of that block leaves 4 differences.
        // The natural source of that temporary is not found yet.
        // AGiantClam::Unk7F082B5C has the same gap right after its Unk17
        // vector, before the same bounce calls: one source form for both.
        TVector4 vPos;
        pMotor->Unk17(vPos);
        TFLOAT fUp = -13.0f - vPos.y;

        if (m_aUnk174.At(i)->Unk7F080388()) {
            APlayerInputComponent *pInput = m_aUnk174.At(i)->FindComponent<APlayerInputComponent>();
            if (pInput && !(pInput->m_vUnk1C.Magnitude() / (TFLOAT)pInput->m_iUnk30 <= 0.0f)) {
                // Steering: straight up.
                pMotor->Unk7F0BB154(TVector4(0.0f, fUp, 0.0f, 1.0f), 0.0f, -15.0f);
            } else {
                pMotor->Unk7F0BB154(TVector4(-vPos.x, fUp, -vPos.z, 1.0f), 0.0f, -15.0f);
            }
        } else {
            pMotor->Unk7F0BB154(TVector4(-vPos.x, fUp, -vPos.z, 1.0f), 0.0f, -15.0f);
        }
        m_aUnk174.At(i)->Unk7F084810(0x14, -1.0f);
    }
    m_aUnk174.Clear();
    if (m_pAnimD0->Unk7F020ECC(lbl_80196E4C) != TFALSE && m_iUnk170 != 0)
        m_iUnk170 = 0;
}

void APropTramp::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk,
                             void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    TBOOL bMaterial = lbl_80197128 != *pName;
    if (bMaterial)
        return;
    if (a_rObject.IsA(&ANTCharEntity::ms_oClass) == TFALSE)
        return;
    T2DynamicVector<ANTCharEntity *>::Iterator it = m_aUnk174.Begin();
    T2DynamicVector<ANTCharEntity *>::Iterator itEnd = m_aUnk174.End();
    for (; it != itEnd; ++it) {
        if (a_rObject.GetClass()->operator==(*it.Value()->GetClass()))
            return;
    }
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(&a_rObject);
    const TVector4 &rPosition = m_vTranslation;
    if (!(static_cast<ANTCharEntity &>(a_rObject).m_vTranslation.y > rPosition.y)
        && !(static_cast<TVector4 *>(a_pUnk2)->Unk7F299154(TVector4::VEC_NEGY) <= 0.0f)) {
        m_aUnk174.PushBack(pEntity);
        if (m_pUnk198 != TNULL) {
            if (m_pUnk198->IsA(&APropPlatform::ms_oClass))
                m_pUnk198->Unk7F150928();
            ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk19C, rPosition.AsVector3(), -1.0f);
        }
        if (m_pUnk194 != TNULL) {
            m_pAnimD0->PlayAnimation(lbl_80196E4C);
            TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
            if (pAnim != TNULL)
                pAnim->Unk7F0246C8(m_fUnk190);
        }
        m_iUnk170 = 1;
    }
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
                             const TCHAR *a_szName)
{
    TMatrix44 oMatrix = *a_pTransform;
    TVector4 oVec = *a_pAABB;
    AWorldPropAnimated::Unk7F13D4A4(&oMatrix, &oVec, a_szName);
    m_pUnk20->m_iUnk38 = lbl_80197CF8 | 0x10;
    m_iUnk19C = 0x46;
    Unk7F07DB8C();
}

void APropTramp::Unk7F07DB8C()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();

    m_pUnk194 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 vec;
    if (m_pUnk194->Unk7F02322C(&lbl_80196E4C, m_pAnimD0->GetModelRef()->Unk7F05BBAC(), vec) == 1) {
        pSet->Unk7F023B34(m_pUnk194);
    } else {
        delete m_pUnk194;
        m_pUnk194 = TNULL;
    }
}

void APropTramp::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20 != TNULL)
        m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT APropTramp_StrippedMinusOne() { return -1.0f; }
