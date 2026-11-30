// Unit 0x7F1EC14C-0x7F1ED53C (was game/Unk7F1EC14C.cpp): AShield
// (include/game/AShield.h), the base of the game's shields.

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc", although no code in this unit uses them.
#include "toshi/TTextureFactory.h"
#include "game/AShield.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ATimmyWeapon.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/APlayerEntity.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F1ED53C.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

TINT Unk7F0768D4(TINT a_iUnk) __asm__("fn_7F0768D4");
TBOOL Unk7F077700(TINT a_iUnk) __asm__("fn_7F077700");

extern TPString8 lbl_80196E60;
extern T2GlobalAllocator lbl_80197624;
extern const TFLOAT lbl_80198388;
extern const TFLOAT lbl_80198398;

TDEFINE_CLASS_NORUNTIME(AShield, ANTWorldEntityAnimated, 0x10000, 1);

AShield::AShield(const TPString8 &a_rName, const TString8 &a_rGlowName, void *a_pOwner, TFLOAT a_fUnk)
    : ANTWorldEntityAnimated(a_rName)
{
    m_pUnk160 = static_cast<ANTWorldEntity *>(a_pOwner);
    m_iUnk15C = 0;
    m_iUnk164 = 0;
    m_pModel168 = TNULL;
    m_fUnk174 = a_fUnk;
    m_iUnk170 = -1;
    m_iUnk16C = -1;
    ANTWorldEntityAnimated::Unk7F083FF4(TMatrix44::IDENTITY);
    m_pUnk20 = new TUnk7F068444(static_cast<TObject *>(this), 0);

    TUnk7F067434 *pSet;
    {
        TRef<AModelInstance> oModel1(m_pAnimD0->GetModelRef());
        pSet = (TUnk7F067434 *)oModel1->m_pUnk18->m_iUnk44;
    }
    if (pSet) {
        TUnk7F067DE0 *pList = new TUnk7F067DE0();
        {
            TRef<AModelInstance> oModel2(m_pAnimD0->GetModelRef());
            pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)oModel2->m_pUnk04);
        }
        m_pUnk20->m_pList = pList;
    }

    TVector4 vColour(lbl_80198388, lbl_80198388, lbl_80198388, 1.0f);
    Unk7F082B04(vColour);
    ANTWorldEntityAnimated::Unk7F08461C(0);

    {
        TRef<AModelInstance> oModel3(m_pAnimD0->GetModelRef());
        oModel3->Unk7F05C808();
    }
    {
        TRef<AModelInstance> oModel4(m_pAnimD0->GetModelRef());
        oModel4->Unk7F05CD80(1);
    }
    TVector4 vUnk;
    vUnk.z = a_fUnk;
    vUnk.w = lbl_80198388;
    vUnk.x = a_fUnk;
    vUnk.y = a_fUnk;
    {
        TRef<AModelInstance> oModel5(m_pAnimD0->GetModelRef());
        oModel5->m_vUnk20 = vUnk;
    }

    Unk7F1EC8E0();

    m_pModel168 = (AModelInstance *)TUnk801958A0::ms_pSingleton->Unk7F05F25C(a_rGlowName);
    m_pModel168->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_pModel168->m_uiUnk14 |= 0x10;
    m_pModel168->Unk7F05C010(0);
    m_pModel168->Unk7F05C808();
    m_pModel168->Unk7F05CD80(1);
    {
        TRef<AModelInstance> oModel(m_pModel168);
        oModel->m_vUnk20 = vUnk;
    }
    Unk7F0823C4(0);
}

AShield::~AShield()
{
    Unk7F1ECCA4(0);
    if (m_pModel168) {
        AModelInstance *pModel = m_pModel168.Get();
        m_pModel168 = TNULL;
        TUnk801958A0::ms_pSingleton->Unk7F05F410((TUnk7F05F25C *)pModel);
    }
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet.Get();
    }
    pSet->Unk7F023B6C(m_pAnimation);
    if (m_pAnimation)
        delete m_pAnimation;
    if (m_pUnk20) {
        if (m_pUnk20->m_pList)
            m_pUnk20->m_pList->Unk7F067DFC(3);
        delete m_pUnk20;
    }
    this->ANTWorldEntityAnimated::~ANTWorldEntityAnimated();
}

void AShield::Unk7F1EC8E0()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        pSet = oSet.Get();
    }
    m_pAnimation = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    TUnk7F022F6C *pAnimation = m_pAnimation;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        pAnimation->Unk7F02322C(&lbl_80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pAnimation);
}

void AShield::Unk7F082B04(const TVector4 &a_rcColour)
{
    m_pUnk20->m_vUnk20 = a_rcColour;
    ANTWorldEntity::Unk7F082B04(a_rcColour);
}

void AShield::Unk7F1ECAC4()
{
    m_pAnimD0->PlayAnimation(lbl_80196E60);
    m_iUnk15C = 1;
    Unk7F08461C(1);
    m_pUnk20->m_iUnk38 = 0x20;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C5A0(lbl_80198398);
    }
    Unk7F1ED36C();
    m_pModel168->Unk7F05C010(1);
    Unk7F0823C4(1);
    Unk7F1ECCA4(1);
}

void AShield::Unk7F1ECBF8()
{
    Unk7F1ECCA4(0);
    Unk7F0823C4(0);
    m_iUnk15C = 0;
    Unk7F08461C(0);
    m_pUnk20->m_iUnk38 = 0;
    m_pModel168->Unk7F05C010(0);
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        (*pp++)->Unk7F1EDC80();
    } while (--i);
    m_pAnimD0->Unk7F0210AC();
}

void AShield::Unk7F1ECCA4(TBOOL a_bSet)
{
    if (a_bSet == 1) {
        if (m_iUnk170 != -1 && m_iUnk16C == -1)
            m_iUnk16C = ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk170, *(TVector3 *)&m_vTranslation, -1.0f);
    } else if (m_iUnk16C != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk16C);
        m_iUnk16C = -1;
    }
}

void AShield::Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    ANTWorldEntity *pOwner = m_pUnk160;
    Unk7F1ECBF8();
    static_cast<APlayerEntity *>(pOwner)->Unk7F0A0190(-5);
    static_cast<APlayerEntity *>(pOwner)->Unk7F0A5668(0);
    pOwner->Unk7F084810(2, -1.0f);
}

void AShield::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk15C != 0) {
        TObject *pObject = static_cast<TObject *>(a_pUnk);
        if (!pObject->GetClass()->IsA(&APlayerEntity::ms_oClass) && !Unk7F1ED224(a_pUnk)) {
            TUnk7F1ED53C *pEffect = Unk7F1ED1F8();
            if (pEffect) {
                TVector4 v(m_vTranslation);
                v.y += m_fUnk174 * -0.65f;
                pEffect->Unk7F1ED9E0(v, a_pOut, a_pUnk);
            }
        }
        if (m_pUnk160->GetClass()->IsA(&APlayerEntity::ms_oClass)) {
            if (Unk7F077700(a_iUnk) == 1) {
                static_cast<APlayerEntity *>(m_pUnk160)->Unk7F0A0190(
                    -(TINT)((TFLOAT)(TUINT)Unk7F0768D4(a_iUnk) * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk88));
            }
            if (a_iUnk == 0x4A) {
                TVector4 vDirection(a_pOut->x - m_vTranslation.x, a_pOut->y - m_vTranslation.y,
                                    a_pOut->z - m_vTranslation.z, a_pOut->w);
                vDirection.Normalise();
                TVector4 vScaled = vDirection * 0.775f;
                TVector4 vHit(m_vTranslation.x + vScaled.x, m_vTranslation.y + vScaled.y,
                              m_vTranslation.z + vScaled.z, m_vTranslation.w);
                Unk7F1ECD24(vHit, vDirection);
            }
        }
    }
}

void AShield::Unk7F1ED048()
{
    if (m_pUnk160->m_pUnkCC == (void *)2) {
        Unk7F1ECCA4(0);
    } else if (m_iUnk15C == 1) {
        Unk7F1ECCA4(1);
    }
}

void AShield::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    Unk7F1ED048();
    Unk7F1ED36C();
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    TFLOAT fLargest = m_apUnk150[0]->Unk7F1EDE8C();
    for (TINT i = 1; i < 3; i++) {
        TFLOAT f = m_apUnk150[i]->Unk7F1EDE8C();
        if (!(fLargest >= f))
            fLargest = f;
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C5A0(fLargest);
    }
    for (TINT i = 0; i < 3; i++)
        m_apUnk150[i]->Unk7F1EDCD8(a_fDeltaTime);
}

TUnk7F1ED53C *AShield::Unk7F1ED1F8()
{
    for (TINT i = 0; i < 3; i++) {
        TUnk7F1ED53C *pEffect = m_apUnk150[i];
        if (pEffect->m_iUnk8 == 0)
            return pEffect;
    }
    return TNULL;
}

TBOOL AShield::Unk7F1ED224(void *a_pUnk)
{
    for (TINT i = 0; i < 3; i++) {
        if (m_apUnk150[i]->m_iUnk14 == (TINT)a_pUnk)
            return 1;
    }
    return 0;
}

void AShield::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    TVector4 v(a_rcPosition);
    v.y += m_fUnk174 * -0.65f;
    m_pUnk20->m_vUnk10 = v;
    m_pModel168->Unk7F05BEC0(v);
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        if ((*pp)->m_iUnk8 != 0)
            (*pp)->Unk7F1ED944(v);
        pp++;
    } while (--i);
}

void AShield::Unk7F083C50()
{
    ANTWorldEntityAnimated::Unk7F083C50();
    m_pModel168->Unk7F05D8B4();
}

void AShield::Unk7F1ED36C()
{
    // The shared slot 77 has no arguments in the other units' headers; here
    // it writes the vector through r4 (a by-value return the header cannot
    // show without changing that shared declaration).
    TVector4 vOffset;
    static_cast<ANTWorldEntityAnimated *>(m_pUnk160)->Unk7F086BE8();
    ANTWorldEntity *pOwner = m_pUnk160;
    TVector4 vTemp;
    vTemp.x = pOwner->m_vTranslation.x + vOffset.x;
    vTemp.y = pOwner->m_vTranslation.y + vOffset.y;
    vTemp.z = pOwner->m_vTranslation.z + vOffset.z;
    vTemp.w = pOwner->m_vTranslation.w;
    TVector4 v(vTemp);
    Unk7F084118(v);
}

inline void AShield::Unk7F1ED4CC(TINT a_iUnk) { m_iUnk164 = a_iUnk; }
inline TINT AShield::Unk7F1ED4D4() { return m_iUnk164; }
inline TBOOL AShield::Unk7F1ED4DC() { return m_iUnk15C; }
