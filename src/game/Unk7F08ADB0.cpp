// Unit 0x7F08ADB0-0x7F08B260: a marker object that shows a model scaled by
// an animated value (include/game/TUnk7F08ADB0.h).

#include <new>
// The original's .rodata is "bad_alloc", the error string and "".
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F08ADB0.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"

TUnk7F08ADB0::TUnk7F08ADB0(TINT a_iKind, TPString8 a_oName, TINT a_iCount, TFLOAT a_fDuration, TFLOAT a_fUnk60)
    : TUnk7F0882E4(a_iKind)
    , m_oCurve(a_fDuration)
{
    m_fUnk60 = a_fUnk60;
    TFLOAT fStep = 1.0f / (TFLOAT)(TUINT)a_iCount;
    for (TUINT i = 0; i < (TUINT)a_iCount; i++)
        m_oCurve.Add((TFLOAT)i * fStep, 0.0f);
    CreateIconModel(a_oName);
}

TUnk7F08ADB0::~TUnk7F08ADB0()
{
    if (m_pUnk64)
        TUnk7F05EF50::ms_pSingleton->DestroyInstance(m_pUnk64);
}

void TUnk7F08ADB0::CreateIconModel(TPString8 a_oName)
{
    m_pUnk64 = TUnk7F05EF50::ms_pSingleton->CreateInstance(*a_oName);
    m_pUnk64->m_uiUnk14 |= 0x10;
    m_pUnk64->m_vUnk50 = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
    m_pUnk64->Unk7F05CEC8(0, 0);
}

void TUnk7F08ADB0::Reset()
{
    SetUnk18(0);
    TUnk7F0882E4::Reset();
}

void TUnk7F08ADB0::UpdateModel()
{
    m_pUnk64->SetPosition(m_vPos);
    TFLOAT fScale = GetDistanceScale() * m_fUnk60;
    m_pUnk64->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
    m_pUnk64->SetOpacity(m_fUnk10);
    m_pUnk64->SetFXMeshValues(m_oCurve.m_fUnk0, 0, m_oCurve.m_fUnk4, 0);
    m_pUnk64->UpdateBillboard();
}

void TUnk7F08ADB0::Update(TFLOAT a_fDeltaTime)
{
    m_oCurve.Update(a_fDeltaTime);
}

void TUnk7F08ADB0::SetUnk18(TINT a_iUnk)
{
    m_pUnk64->SetVisible(a_iUnk);
    m_iUnk18 = a_iUnk;
}
