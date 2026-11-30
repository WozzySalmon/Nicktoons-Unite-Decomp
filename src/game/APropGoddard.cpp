// Unit 0x7F12FBC8-0x7F1304F4 (was game/Unk7F12FBC8.cpp): APropGoddard
// (include/game/APropGoddard.h).

#include <new>
#include "game/TUnk7F12FBC8.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/ANamedAnimationSet.h"
#include "game/APropGoddard.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195F00.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator lbl_80197624;

// The pooled name passed to the parent's constructor.
extern TPString8Static s_strAPropGoddard;

// The six animation names, used when the animations are built.
static TCHAR *s_aAPropGoddardAnimations[6] = { "Idle", "Land", "Idle_Ground", "Open", "Close", "TakeOff" };

TDEFINE_CLASS(APropGoddard, AWorldPropAnimated, 0x10000, 16);

APropGoddard::APropGoddard()
    : AWorldPropAnimated(s_strAPropGoddard.m_oString)
{
    m_iState188 = 0;
    TUtil::MemClear(m_apAnimation170, sizeof(m_apAnimation170));

    Unk7F08461C(1);

    m_strUnk8 = "Goddard";
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
}

APropGoddard::~APropGoddard()
{
    if (m_pAnimD0) {
        TUnk7F022F6C **ppAnim = m_apAnimation170;
        for (TINT i = 6; i > 0; i--, ppAnim++) {
            if (!*ppAnim)
                continue;
            ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            {
                TRef<ANamedAnimationSet> oSet(pSet);
                oSet->Unk7F023B6C(*ppAnim);
            }
            delete *ppAnim;
        }
    }
}

void APropGoddard::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() == TTRUE) {
        ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
        return;
    }

    if (!(m_fTimer18C <= 0.0f))
        m_fTimer18C -= a_fDeltaTime;

    switch (m_iState188) {
    case 0:
        if (m_fTimer18C > 0.0f)
            break;
        if (TUnk80195D14::ms_pSingleton->Unk7F1C67D4(m_vTranslation, 1, 0, 25.0f) != TNULL)
            Unk7F130000(1);
        else
            m_fTimer18C = 0.2f;
        break;
    case 2:
        if (m_fTimer18C > 0.0f)
            break;
        if (TUnk80195D14::ms_pSingleton->Unk7F1C67D4(m_vTranslation, 1, 0, 25.0f) == TNULL) {
            Unk7F130000(6);
            break;
        }
        m_fTimer18C = 0.2f;
        break;
    case 3:
        if (m_fTimer18C > 0.0f)
            break;
        Unk7F130000(4);
        break;
    case 4:
        if (m_fTimer18C > 0.0f)
            break;
        TUnk80195958::ms_pSingleton->m_iUnk98--;
        Unk7F130000(5);
        break;
    case 1:
        if (m_fTimer18C > 0.0f)
            break;
        Unk7F130000(2);
        break;
    case 5:
        if (m_fTimer18C > 0.0f)
            break;
        Unk7F130000(2);
        break;
    case 6:
        if (m_fTimer18C > 0.0f)
            break;
        Unk7F130000(0);
        break;
    }

    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
}

void APropGoddard::Unk7F130000(TINT a_iState)
{
    switch (a_iState) {
    case 0:
        m_pAnimD0->PlayAnimation(m_apAnimation170[0]->m_oExportedName);
        m_fTimer18C = 0.2f;
        break;
    case 1:
        m_pAnimD0->PlayAnimation(m_apAnimation170[1]->m_oExportedName);
        m_fTimer18C = m_apAnimation170[1]->m_fUnk28;
        break;
    case 2:
        m_pAnimD0->PlayAnimation(m_apAnimation170[2]->m_oExportedName);
        m_fTimer18C = 0.2f;
        break;
    case 3:
        TUnk80195958::ms_pSingleton->m_iUnk98++;
        m_pAnimD0->PlayAnimation(m_apAnimation170[3]->m_oExportedName);
        m_fTimer18C = m_apAnimation170[3]->m_fUnk28;
        break;
    case 5:
        m_pAnimD0->PlayAnimation(m_apAnimation170[4]->m_oExportedName);
        m_fTimer18C = m_apAnimation170[4]->m_fUnk28;
        break;
    case 4:
        m_fTimer18C = 0.1f;
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(new AWeaponUpgradeState());
        break;
    case 6:
        m_pAnimD0->PlayAnimation(m_apAnimation170[5]->m_oExportedName);
        m_fTimer18C = m_apAnimation170[5]->m_fUnk28;
        break;
    }

    m_iState188 = a_iState;
}

void APropGoddard::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x72 && m_iState188 == 2)
        Unk7F130000(3);
}

void APropGoddard::Unk7F084654()
{
    TUnk7F023748 oVec;
    oVec.Initialise();

    TUnk7F022F6C **ppAnim = m_apAnimation170;
    for (TINT i = 0; i < 6; i++, ppAnim++) {
        TUnk7F022F6C *pAnimation = new TUnk7F022F6C(&lbl_80197624);
        *ppAnim = pAnimation;
        oVec.m_iUnk10 = ((i == 0) || (i == 2)) ? 1 : 0;

        TBOOL bResult;
        {
            TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), s_aAPropGoddardAnimations[i]);
            AModelInstance *pModel = m_pAnimD0->GetModelInstance();
            {
                TRef<AModelInstance> oRef;
                oRef = pModel;
                bResult = pAnimation->Unk7F02322C(&strName, oRef->Unk7F05BBAC(), oVec);
            }
        }

        if (bResult) {
            TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
            oSet->Unk7F023B34(pAnimation);
        }
    }

    m_pAnimD0->PlayAnimation(m_apAnimation170[0]->m_oExportedName);
    AWorldPropAnimated::Unk7F084654();
}

TPString8Static s_strAPropGoddard("goddard");
