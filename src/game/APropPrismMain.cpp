// Unit 0x7F134934-0x7F135324: APropPrismMain
// (include/game/APropPrismMain.h).

#include <new>
// No code here uses this, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"
#include "game/APropPrismMain.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AStaticMesh.h"

extern const TFLOAT g_fTwoPi;

TDEFINE_CLASS(APropPrismMain, AWorldPropStatic, 0x10000, 16);

APropPrismMain::APropPrismMain()
    : AWorldPropStatic(TPString8::Create(TStringPools::GetTPString8Pool(), "tt_clpriswll")),
      m_pModel110(TNULL), m_pModel114(TNULL), m_fSpinTime(0.0f),
      m_oGlowScroll(0.13333f, 0.13333f), m_oBeamScroll(0.13333f, 0.0f), m_iSound144(-1)
{
    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("tt_clprisin", 0);
        TString8 *pName = &oName;
        m_pModel110 = pManager->CreateInstance(*pName);
    }
    m_pModel110->SetVisible(0);
    m_pModel110->SetMatrix(TMatrix44::IDENTITY);
    m_pModel110->SetUVWrap(0, 0);
    m_pModel110->SetFXMaterialFlag(1);

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("tt_clprisfl", 0);
        TString8 *pName = &oName;
        m_pModel114 = pManager->CreateInstance(*pName);
    }
    m_pModel114->SetVisible(0);
    m_pModel114->SetMatrix(TMatrix44::IDENTITY);
    m_pModel114->SetFXMaterialFlag(0);
    m_pModel114->SetBlendModeAlpha();
}

APropPrismMain::~APropPrismMain()
{
    SetHumSound(TFALSE);

    if (m_pModel110) {
        AModelInstance *pModel = m_pModel110.Get();
        m_pModel110 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    if (m_pModel114) {
        AModelInstance *pModel = m_pModel114.Get();
        m_pModel114 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void APropPrismMain::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    TVector4 vUnk(1.0f, 1.0f, 1.0f, 1.0f);
    SetHalfSize(vUnk);
    UpdateRadius();
    if (m_pCollision)
        m_pCollision->m_vHalfSize = vUnk;

    AStaticMesh *pUnk = &m_oStaticMesh;
    pUnk->m_pModelInstance->SetBlendModeAlpha();
    pUnk->m_pModelInstance->SetUVWrap(0, 0);
    pUnk->m_pModelInstance->SetFXMaterialFlag(0);
}

void APropPrismMain::PostCreate()
{
    if (m_pModel110) {
        AModelInstance *pModel = m_pModel110;
        TMatrix44 mTransform = GetTransform();
        pModel->SetMatrix(mTransform);
        m_pModel110->SetVisible(1);
    }
    if (m_pModel114) {
        AModelInstance *pModel = m_pModel114;
        TMatrix44 mTransform = GetTransform();
        pModel->SetMatrix(mTransform);
        m_pModel114->SetVisible(1);
    }
}

void APropPrismMain::Tick(TFLOAT a_fDelta)
{
    if (TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation) > 625.0f)
        SetHumSound(TFALSE);
    else
        SetHumSound(TTRUE);

    AWorldPropStatic::Tick(a_fDelta);
    ALinearPair *pUnk130 = &m_oBeamScroll;
    pUnk130->ALinearPair::Update(a_fDelta);

    AStaticMesh *pUnk = &m_oStaticMesh;
    pUnk->m_pModelInstance->SetFXMeshValues(pUnk130->m_fValue1, 0, pUnk130->m_fValue2, 0);
    m_fSpinTime += a_fDelta;
    TFLOAT fT = m_fSpinTime * 0.066666f;
        TFLOAT fAngle = g_fTwoPi * fT;
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.RotateY2(-fAngle);
    TVector4 *pTranslation = &m_vTranslation;
    mTransform.GetTranslation() = *pTranslation;
    ALinearPair *pUnk11C = &m_oGlowScroll;
    pUnk11C->ALinearPair::Update(a_fDelta);

    if (m_pModel110) {
        m_pModel110->SetMatrix(mTransform);
        m_pModel110->SetFXMeshValues(pUnk11C->m_fValue1, 0, pUnk11C->m_fValue2, 0);
    }
    if (m_pModel114)
        m_pModel114->SetMatrix(mTransform);
}

void APropPrismMain::SetHumSound(TBOOL a_bEnable)
{
    if (a_bEnable == TTRUE) {
        if (m_iSound144 == -1)
            m_iSound144 = ASoundManager::ms_pSingleton->PlayCue3D(0x273, *(const TVector3 *)&m_vTranslation, -1.0f);
    } else if (m_iSound144 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound144);
        m_iSound144 = -1;
    }
}

// The original's .rodata has a -1.0f after the functions' constants that no
// function here uses: a function the linker removed left it behind.
static TSTRIPPED TFLOAT APropPrismMain_StrippedConstant() { return -1.0f; }
