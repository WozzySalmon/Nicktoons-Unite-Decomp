// Unit 0x7F1E5474-0x7F1E5D34: the popper's vacuum, APopperVacuum
// (include/game/APopperVacuum.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "game/APopperVacuum.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/AGameplayData.h"
#include "game/ABossData.h"
#include "game/AShockwave.h"

// The model manager (AApplication+0x40).
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

// Left out by the original linker: only its constant (0.0f, before the
// model names) is left.
TSTRIPPED TFLOAT APopperVacuum_UnkStripped()
{
    return 0.0f;
}

APopperVacuum::APopperVacuum()
    : m_iRunning(0)
    , m_iGrowing(1)
    , m_fUnk08(0.0f)
    , m_oBurst(AShockwave::ms_strDustRing, AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount,
               AGameplayData::ms_pSingleton->m_pEffects->m_fDustRingDelay)
{
    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_ppoppervacuum", 0);
        m_pModel1 = pManager->CreateInstance(oName);
    }
    m_pModel1->SetMatrix(TMatrix44::IDENTITY);
    m_pModel1->SetFXMaterialFlag(1);
    m_pModel1->SetUVWrap(0, 0);
    m_pModel1->SetVisible(0);
    m_pModel1->SetOpacity(1.0f);
    m_pModel1->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);

    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_ppoppervacuumadd", 0);
        m_pModel2 = pManager->CreateInstance(oName);
    }
    m_pModel2->SetMatrix(TMatrix44::IDENTITY);
    m_pModel2->SetBlendModeAlpha();
    m_pModel2->SetFXMaterialFlag(1);
    m_pModel2->SetUVWrap(0, 0);
    m_pModel2->SetVisible(0);
    m_pModel2->SetOpacity(1.0f);
    m_pModel2->m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);

    m_aScales[0].Set(0.0f, ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed1 * 3.0f);
    m_aScales[1].Set(0.0f, ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed2 * 3.0f);
}

APopperVacuum::~APopperVacuum()
{
    AModelInstance *pModel = m_pModel1;
    if (pModel) {
        m_pModel1 = (AModelInstance *)TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    pModel = m_pModel2;
    if (pModel) {
        m_pModel2 = (AModelInstance *)TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void APopperVacuum::Start(TVector4 *a_pPosition, TVector4 *a_pDirection, const TVector4 &a_rTarget)
{
    if (m_iRunning == 1)
        return;

    m_iRunning = 1;
    Grow();
    m_pModel1->SetVisible(1);
    m_pModel1->SetPosition(*a_pPosition);
    m_pModel1->SetDirection(*a_pDirection);
    m_pModel2->SetVisible(1);
    m_pModel2->SetPosition(*a_pPosition);
    m_pModel2->SetDirection(*a_pDirection);

    TMatrix44 oMatrix;
    m_pModel2->GetMatrix(oMatrix);
    TMatrix44::TransformVector(oMatrix.GetTranslation(), oMatrix, a_rTarget);
    m_oBurst.Cancel();
    m_oBurst.StartDelayed(oMatrix);
    m_fUnk08 = 0.0f;
}

void APopperVacuum::Hide()
{
    m_iRunning = 0;
    m_pModel1->SetVisible(0);
    m_pModel2->SetVisible(0);
}

void APopperVacuum::Grow()
{
    m_iGrowing = 1;
    m_aScales[0].Set(0.0f, ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed1 * 3.0f);
    m_aScales[1].Set(0.0f, ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed2 * 3.0f);
}

void APopperVacuum::Shrink()
{
    m_iGrowing = 0;
    m_aScales[0].Set(0.0f, -ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed1 * 3.0f);
    m_aScales[1].Set(0.0f, -ABossData::ms_pSingleton->m_pEffects->m_fVacuumScaleSpeed2 * 3.0f);
}

void APopperVacuum::Update(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TVector4 *a_pDirection,
                               const TVector4 &a_rTarget)
{
    if (m_iRunning == 1) {
        ALinearPair *pScale1 = &m_aScales[0];
        ALinearPair *pScale2 = &m_aScales[1];
        m_aScales[0].Update(a_fDeltaTime);
        m_aScales[1].Update(a_fDeltaTime);
        m_pModel1->SetFXMeshValues(0.0f, 0, pScale1->m_fValue2, 0);
        m_pModel1->SetPosition(*a_pPosition);
        m_pModel1->SetDirection(*a_pDirection);
        m_pModel2->SetFXMeshValues(0.0f, 0, pScale2->m_fValue2, 0);
        m_pModel2->SetPosition(*a_pPosition);
        m_pModel2->SetDirection(*a_pDirection);
        m_oBurst.Update(a_fDeltaTime);
    }
}

void APopperVacuum::UpdateBillboards()
{
    if (m_pModel1)
        m_pModel1->UpdateBillboard();
    if (m_pModel2)
        m_pModel2->UpdateBillboard();
}
