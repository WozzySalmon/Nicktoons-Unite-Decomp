// Unit 0x7F1EE4F8-0x7F1EE95C: the glow Jimmy's shield keeps three of
// (AShieldTurningEffect): a model that is turned to face one of six directions in
// turn. The original's source file ends here; the effect class that follows
// is in game/ATimmyShieldGlow.cpp.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/AShieldTurningEffect.h"

const TCHAR *AShieldTurningEffect::UnkStripped()
{
    return "";
}

const TFLOAT AShieldTurningEffect::ms_aafDirections[3][2][4] = {
    { { 1.0f, 0.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 0.0f, 1.0f } },
    { { 0.0f, -1.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } },
    { { 0.0f, 0.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -1.0f, 1.0f } },
};

AShieldTurningEffect::AShieldTurningEffect() : m_iSecondOfPair(0)
{
    AModelManager *pModels = AModelManager::ms_pSingleton;
    m_refModel = TNULL;
    m_refModel = pModels->CreateInstance(TString8("fx_jnshieldhexagon", TNULL));
    m_refModel->SetMatrix(TMatrix44::IDENTITY);
    m_refModel->SetVisible(0);
    m_refModel->SetBlendModeAlpha();
}

AShieldTurningEffect::~AShieldTurningEffect()
{
    AModelInstance *pModel = m_refModel;
    if (pModel != TNULL) {
        m_refModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AShieldTurningEffect::SetPhase(TINT a_iAxisPair)
{
    m_uiAxisPair = a_iAxisPair;
}

void AShieldTurningEffect::Start(const TVector4 &a_rcVec)
{
    m_fTurnTime = (TFLOAT)m_uiAxisPair * -0.53333336f;
    m_refModel->SetPosition(a_rcVec);
    TurnToNextDirection();
    m_refModel->SetOpacity(GetOpacity());
    m_refModel->SetVisible(1);
}

void AShieldTurningEffect::Stop()
{
    m_refModel->SetVisible(0);
}

void AShieldTurningEffect::Update(TFLOAT a_fDeltaTime)
{
    m_fTurnTime += a_fDeltaTime;
    if (m_fTurnTime >= 1.6f) {
        m_fTurnTime -= 1.6f;
        TurnToNextDirection();
    }
    m_refModel->SetOpacity(GetOpacity());
}

void AShieldTurningEffect::TurnToNextDirection()
{
    TVector4 vDirection;
    TVector4 *pDirection = &vDirection;
    // The table's offset (two pairs of 16-byte vectors per axis) is added
    // to its address after the sum: the original's order of operations.
    pDirection->Copy(*(const TVector4 *)((const TUINT8 *)ms_aafDirections + (m_uiAxisPair * 32 + m_iSecondOfPair * 16)));
    m_iSecondOfPair = (m_iSecondOfPair + 1) & 1;
    TMatrix44 oMatrix;
    m_refModel->GetMatrix(oMatrix);
    const TVector4 &rNegY = TVector4::VEC_NEGY;
    if (TMath::Abs(pDirection->DotProduct3(rNegY)) > 0.9f)
        oMatrix.LookAtDirection(*pDirection, TVector4::VEC_POSZ);
    else
        oMatrix.LookAtDirection(*pDirection, rNegY);
    m_refModel->SetMatrix(oMatrix);
}

TFLOAT AShieldTurningEffect::GetOpacity()
{
    TFLOAT fAlpha = m_fTurnTime;
    if (fAlpha <= 0.0f)
        return 0.0f;
    if (fAlpha > 0.8f)
        fAlpha = 1.6f - fAlpha;
    return fAlpha;
}

void AShieldTurningEffect::SetPosition(const TVector4 &a_rcVec)
{
    m_refModel->SetPosition(a_rcVec);
}
