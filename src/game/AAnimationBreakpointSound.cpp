// Unit 0x7F0269A4-0x7F026E40 (was game/Unk7F0269A4.cpp):
// AAnimationBreakpointSound (include/game/AAnimationBreakpointSound.h).

#include <new>
#include "toshi/TStringManager.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointSound.h"
#include "game/ASoundManager.h"

// The pooled string "Sound" (a TPString8Initialiser table fills it in).
extern TPString8 g_strSound __asm__("lbl_80196D6C");

TDEFINE_CLASS(AAnimationBreakpointSound, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointSound::AAnimationBreakpointSound()
{
    m_iSoundId = -1;
}

TBOOL AAnimationBreakpointSound::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);

    TPString8 strName;
    a_pProperties->GetRequiredPropertyValue(strName, g_strSound);
    if (bResult)
        bResult = Unk7F026B00(strName);
    return bResult;
}

TBOOL AAnimationBreakpointSound::Unk7F026B00(const TPString8 &a_rName)
{
    const TString8 *pString = a_rName;
    TString8 strUpper(*pString);
    strUpper.MakeUpper();
    TPString8 strSound = TPString8::Create(TUnk80196050::GetTPString8Pool(), strUpper);
    m_iSoundId = ASoundManager::ms_pSingleton->Unk7F03CA00(strSound);
    if (m_iSoundId == -1)
        return TFALSE;
    return TTRUE;
}

TBOOL AAnimationBreakpointSound::Unk7F026C10(TFLOAT a_fTime, TINT a_iSound)
{
    AAnimationBreakpoint::SetTime(a_fTime);
    m_iSoundId = a_iSound;
    return TTRUE;
}

void AAnimationBreakpointSound::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
    AModelInstance *pModel;
    {
        TRef<AModelInstance> oModel(a_pObject->GetModelInstance());
        pModel = oModel.Get();
    }
    if (pModel) {
        TMatrix44 oMatrix;
        pModel->Unk7F05BDBC(oMatrix);
        ASoundManager::ms_pSingleton->Unk7F03CE84(m_iSoundId, *(const TVector3 *)&oMatrix.m_f41, 7.0f);
    }
}
