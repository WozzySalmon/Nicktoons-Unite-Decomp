// Unit 0x7F159C30-0x7F15A8FC: APropAnemone (include/game/APropAnemone.cpp).
#include <new>
// Nothing here uses it, but the original's .rodata has its strings right
// after "bad_alloc", so the original includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropAnemone.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/AProjectileWaterSpray.h"
#include "game/TUnk7F069E78.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

extern TPString8 lbl_80196E80;
extern TPString8 lbl_80196E4C;
extern TPString8 lbl_8019709C;
extern T2GlobalAllocator lbl_80197624;
TDEFINE_CLASS(APropAnemone, APropTramp, 0x10000, 16);

APropAnemone::APropAnemone()
{
    m_iUnk1AC = 0;
    m_fUnk190 = 2.0f;
    m_pAnimation1 = TNULL;
    m_pAnimation2 = TNULL;
    m_pFound = TNULL;
}

APropAnemone::~APropAnemone()
{
    AAnimatableObject *pObject = m_pAnimD0;
    if (pObject != TNULL) {
        {
            TRef<ANamedAnimationSet> oSet(pObject->m_oUnk18.m_pNamedAnimationSet);
            oSet->Unk7F023B6C(m_pAnimation1);
        }
        delete m_pAnimation1;

        {
            TRef<ANamedAnimationSet> oSet(pObject->m_oUnk18.m_pNamedAnimationSet);
            oSet->Unk7F023B6C(m_pAnimation2);
        }
        delete m_pAnimation2;
    }
}

void APropAnemone::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropTramp::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk1AC != 1)
        return;
    if (!m_pAnimD0->Unk7F020ECC(lbl_80196E80))
        return;
    if (!m_pAnimD0->Unk7F020ECC(lbl_80196E4C))
        return;
    if (m_iUnk170 != 0)
        return;
    if (!m_pAnimD0->Unk7F020C54(lbl_8019709C))
        return;
    m_pAnimD0->PlayAnimation(lbl_8019709C);
}

void APropAnemone::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iUnk1AC == 1)
        APropTramp::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, a_pUnk3);
}

void APropAnemone::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x22 && m_iUnk1AC == 0) {
        const TClass *pWaterSprayClass = &AProjectileWaterSpray::ms_oClass;
        const TClass *pClass = ((const TObject *)a_pUnk)->GetClass();
        if (pClass->IsA(pWaterSprayClass)) {
            Unk7F15A3D4(1);
            m_iUnk1AC = 1;

            TUnk7F02496C *pAnimation = m_pAnimD0->PlayAnimation(lbl_80196E80);
            if (pAnimation)
                pAnimation->Unk7F0246C8(0.5f);

            m_pAnimD0->Unk7F020F98(lbl_80196E80);

            {
                TRef<AModelInstance> oModel;
                oModel = m_pAnimD0->GetModelInstance();
                oModel->Unk7F05D9BC(0, 0.5f);
            }
        }
    }
}

void APropAnemone::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    a_pProperties->Unk7F069CC4(m_iUnk1AC, "Alive");
    APropTramp::Unk7F0828CC(a_pProperties);
    APropAnemone::Unk03();

    TINT iMode = m_iUnk1AC != 0 ? 0 : 1;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05D9BC(iMode, 0.2f);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05CA5C();
    }
}

void APropAnemone::Unk7F084658()
{
    m_pFound = TNULL;
}

void APropAnemone::Unk7F08465C()
{
}

void APropAnemone::Unk7F084660()
{
    APropAnemone::Unk03();
    Unk7F15A3D4(m_iUnk1AC);
}

void APropAnemone::Unk7F07DB8C()
{
    APropTramp::Unk7F07DB8C();

    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
    }

    m_pAnimation1 = new TUnk7F022F6C(&lbl_80197624);
    m_pAnimation2 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bAdded1;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        bAdded1 = m_pAnimation1->Unk7F02322C(&lbl_80196E80, oModel->Unk7F05BBAC(), oVec);
    }
    if (bAdded1) {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pAnimation1);
    } else {
        delete m_pAnimation1;
        m_pAnimation1 = TNULL;
    }

    TBOOL bAdded2;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        bAdded2 = m_pAnimation2->Unk7F02322C(&lbl_8019709C, oModel->Unk7F05BBAC(), oVec);
    }
    if (bAdded2) {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pAnimation2);
    } else {
        delete m_pAnimation2;
        m_pAnimation2 = TNULL;
    }

    if (m_iUnk1AC == 0) {
        TUnk7F02496C *pAnimation = m_pAnimD0->PlayAnimation(lbl_80196E80);
        if (pAnimation)
            pAnimation->Unk7F0246C8(-1.0f);
    } else {
        TUnk7F02496C *pAnimation = m_pAnimD0->PlayAnimation(lbl_80196E4C);
        if (pAnimation)
            pAnimation->Unk7F0246C8(-1.0f);
    }
}

void APropAnemone::Unk03()
{
    TFLOAT fTolerance = 0.2f;
    TVector4 oPoint = m_vTranslation + TVector4(0.0f, -1.0f, 0.0f, 1.0f);
    m_pFound = TUnk80195C58::ms_pSingleton->Unk7F1AE040(oPoint, TNULL, 0, fTolerance);
    Unk7F15A3D4(m_iUnk1AC);
}

void APropAnemone::Unk7F15A3D4(TINT a_iState)
{
    TUnk7F1B4744 *pFound = m_pFound;
    if (pFound == TNULL)
        return;

    TUnk7F0B4748Vector *pVector = &pFound->m_oVector20;
    TUnk7F0B4748 oBegin(pVector);
    TUnk7F0B4748 oEnd(pVector, 1);

    while (oBegin != oEnd) {
        TUnk7F15A3D4 *pElement = oBegin.m_pVector->m_pElements[oBegin.m_iIndex];
        if (a_iState == 1) {
            pElement->m_uFlags0C |= 0x10;
        } else {
            TINT iFlags = pElement->m_uFlags0C;
            iFlags &= ~0x10;
            pElement->m_uFlags0C = (TUINT8)iFlags;
        }
        oBegin.m_iIndex++;
    }

    if (m_iUnk1AC != 0)
        m_pFound->m_uFlags3C |= 8;
    else {
        TINT iFlags = m_pFound->m_uFlags3C;
        iFlags &= ~8;
        m_pFound->m_uFlags3C = (TUINT16)iFlags;
    }
}

TUnk7F0B4748::TUnk7F0B4748(TUnk7F0B4748Vector *a_pVector, TINT a_iEnd)
{
    m_iIndex = a_pVector->m_iNumElements;
    m_pVector = a_pVector;
}

// Inline: the original emits these after the static initialiser, in this
// order (slot 48, then slot 47, then slot 85).
inline TBOOL APropAnemone::Unk7F15A88C() { return 0; }
inline TBOOL APropAnemone::Unk7F084694() { return 1; }
inline TINT APropAnemone::Unk85() { return m_iUnk1AC; }
