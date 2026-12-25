// Unit 0x7F13AFD4-0x7F13C34C: APropWater (include/game/APropWater.h).
#include <new>
// The original's .rodata has "[ERROR] ..." after "bad_alloc"; this header
// is what puts it in game/APropGlowStatic.cpp and the other prop units.
#include "toshi/TRenderName.h"

#include "game/APropWater.h"
#include "game/AProjectileWaterSpray.h"
#include "game/ABob.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AStaticMesh.h"
#include "game/AGameplayData.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"


TDEFINE_CLASS(APropWater, AWorldPropStatic, 0x10000, 16);

static const TFLOAT s_fScrollSpeed = 0.3f;

APropWater::APropWater()
    : m_fHeight(1.0f)
    , m_fTargetHeight(1.0f)
    , m_iHasWater(1)
    , m_iLevel(0)
    , m_iWaterState(2)
    , m_fWaterDepth(0.5f)
    , m_vFullPosition(TVector4::VEC_ZERO)
    , m_iHits(0)
    , m_fRiseCooldown(0.0f)
    , m_iInfiniteWater(0)
    , m_fChangeDelay(s_fScrollSpeed)
    , m_fRiseDelay(1.0f)
    , m_iHitsToRise(0x12C)
    , m_fLevelSpeed(0.5f)
    , m_iToggle(1)
    , m_iFrozen(0)
{
    AWaterTuning *pSettings = AGameplayData::ms_pSingleton->m_pWater;
    m_fChangeDelay = pSettings->m_fChangeDelay;
    m_fRiseDelay = pSettings->m_fRiseDelay;
    m_iHitsToRise = pSettings->m_iHitsToRise;
    m_fLevelSpeed = pSettings->m_fLevelSpeed;
    m_fChangeDelayLeft = m_fChangeDelay;
    for (TINT i = 0; i < 3; i++)
        m_aRef178[i] = TNULL;
}

APropWater::~APropWater()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aRef178[i]) {
            AModelInstance *pModel = m_aRef178[i].Get();
            m_aRef178[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}

void APropWater::Create(const TVector4 &a_rcPosition, const TVector4 &a_rcColour, const TCHAR *a_szName, TINT a_iLevel, TFLOAT a_f1, TINT a_iInfinite, TFLOAT a_f2, TFLOAT a_f3)
{
    SetHalfSize(a_rcColour);
    AStaticMesh *pModel = &m_oStaticMesh;
    UpdateRadius();
    TString8 sName((T2Allocator *)TNULL);
    sName = a_szName;
    AStaticMeshManager::ms_pSingleton->RegisterMesh(&sName, pModel);
    if (pModel->m_pModelInstance->HasFXMaterial() == 1)
        pModel->m_pModelInstance->SetUVWrap(0, 0);
    SetLevel(a_iLevel);
    m_fWaterDepth = a_f1;
    m_fHeight = m_fTargetHeight;
    m_iInfiniteWater = a_iInfinite;
    m_pCollision->m_vHalfSize = a_rcColour;
    m_pCollision->m_iFlags = 0;
    m_oSurfaceScroll.Set(a_f2, a_f3);
    SetPosition(a_rcPosition);
    SetVisible(0);
    TVector4 v(0.0f, 0.0f, 0.0f, m_fEntityRadius);
    pModel->m_pModelInstance->SetBoundingSphere(v);
}

void APropWater::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    TClass *pSprayClass = &AProjectileWaterSpray::ms_oClass;
    if (a_rObject.GetClass()->IsA(pSprayClass)) {
        m_iHits++;
        if (m_iHits > m_iHitsToRise && m_fRiseCooldown <= 0.0f) {
            HandleMessage(&a_rObject, 0x22, TNULL);
            m_iHits = 0;
            m_fRiseCooldown = m_fRiseDelay;
        }
    }
    TClass *pBobClass = &ABob::ms_oClass;
    a_rObject.GetClass()->IsA(pBobClass);
}

void APropWater::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    switch (a_iMessage) {
    case 0x85:
        if (m_iHasWater == 1 && m_iInfiniteWater == 0) {
            m_fChangeDelayLeft = m_fChangeDelay;
            LowerLevel();
        }
        break;
    case 0x86:
    case 0x22:
        SetVisible(1);
        if (m_iLevel != 3)
            RaiseLevel();
        break;
    }
}

void APropWater::Tick(TFLOAT a_fDelta)
{
    if (m_iFrozen == 0) {
        if (m_ucEntityBits & 0x10) {
            if (m_oStaticMesh.GetModel()->HasFXMaterial() == 1) {
                m_oSurfaceScroll.Update(a_fDelta);
                m_oStaticMesh.GetModel()->SetFXMeshValues(m_oSurfaceScroll.m_fValue1, 0, m_oSurfaceScroll.GetValue2(), 0);
            }
            for (TINT i = 0; i < 3; i++) {
                if (m_aRef178[i]) {
                    if (m_aRef178[i]->HasFXMaterial() == 1) {
                        m_aLayerScrolls[i].Update(a_fDelta);
                        m_aRef178[i]->SetFXMeshValues(m_aLayerScrolls[i].m_fValue1, 0, m_aLayerScrolls[i].GetValue2(), 0);
                    }
                }
            }
        }
    }

    if (m_fChangeDelayLeft > 0.0f) {
        m_fChangeDelayLeft -= a_fDelta;
    } else {
        switch (m_iWaterState) {
        case 0: {
            m_fHeight -= a_fDelta * m_fLevelSpeed;
            if (m_fHeight > m_fTargetHeight) {
                AWorldPropStatic::SetPosition(m_vFullPosition + (TVector4::VEC_POSY * (1.0f - m_fHeight)) * m_fWaterDepth);
            } else {
                m_fHeight = m_fTargetHeight;
                m_iWaterState = 2;
            }
            break;
        }
        case 1: {
            m_fHeight += a_fDelta * m_fLevelSpeed;
            if (m_fHeight >= m_fTargetHeight) {
                m_fHeight = m_fTargetHeight;
                m_iWaterState = 2;
            } else {
                AWorldPropStatic::SetPosition(m_vFullPosition + (TVector4::VEC_POSY * (1.0f - m_fHeight)) * m_fWaterDepth);
            }
            break;
        }
        case 2:
            IsDrying();
            break;
        }
    }

    if (m_fRiseCooldown > 0.0f)
        m_fRiseCooldown -= a_fDelta;
    AWorldPropStatic::Tick(a_fDelta);
}

void APropWater::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);
    AStaticMesh *pModel = &m_oStaticMesh;
    pModel->m_pModelInstance->SetBlendModeAlpha();
    pModel->m_pModelInstance->SetFXMaterialFlag(1);
    pModel->m_pModelInstance->SetVisible(1);
    if (pModel->m_pModelInstance->HasFXMaterial() == 1)
        pModel->m_pModelInstance->SetUVWrap(0, 0);

    TFLOAT fDefault = 0.0f;
    TFLOAT fV = fDefault;
    a_pProperties->GetFloat(fDefault, "UVScroll1_U");
    a_pProperties->GetFloat(fV, "UVScroll1_V");
    m_oSurfaceScroll.Set(fDefault, fV);

    TPString8 sModel;
    TString8 sName((T2Allocator *)TNULL);
    for (TINT i = 0; i < 3; i++) {
        sName.Format("Model%d", i + 2);
        if (a_pProperties->GetString(sModel, sName) && sModel.GetString8().Length() > 0 && !m_aRef178[i]) {
            m_aRef178[i] = AModelManager::ms_pSingleton->CreateInstance(sModel.GetString8());
            m_aRef178[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aRef178[i]->SetBlendModeAlpha();
            m_aRef178[i]->SetFXMaterialFlag(1);
            m_aRef178[i]->SetVisible(1);
            if (m_aRef178[i]->HasFXMaterial() == 1)
                m_aRef178[i]->SetUVWrap(0, 0);
            m_aRef178[i]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, m_fEntityRadius));
        }
        fDefault = 0.0f;
        fV = 0.0f;
        sName.Format("UVScroll%d_U", i + 2);
        a_pProperties->GetFloat(fDefault, sName);
        sName.Format("UVScroll%d_V", i + 2);
        a_pProperties->GetFloat(fV, sName);
        m_aLayerScrolls[i].Set(fDefault, fV);
    }
    const TCHAR *szLevel;
    a_pProperties->GetValue(szLevel, "WaterLevel");
    TINT iLevel = GetLevelByName(szLevel);
    m_iLevel = iLevel;
    SetLevel(iLevel);
    m_fHeight = m_fTargetHeight;
    a_pProperties->GetValue(m_fWaterDepth, "WaterDepth");
    a_pProperties->GetFlag(m_iInfiniteWater, "InfiniteWater");
    m_pCollision->m_iFlags = 0;
    m_oStaticMesh.GetModel()->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, m_fEntityRadius));
}

void APropWater::PostCreate()
{
    m_oStaticMesh.m_pModelInstance->SetMatrix(GetTransform());
    for (TINT i = 0; i < 3; i++) {
        AModelInstance *pModel = m_aRef178[i].Get();
        if (pModel)
            pModel->SetMatrix(GetTransform());
    }
}

TBOOL APropWater::IsDrying()
{
    if (m_fHeight > 0.0f) {
        m_iHasWater = 1;
        return 1;
    }
    m_iHasWater = 0;
    return 0;
}

void APropWater::SetLevel(TINT a_iLevel)
{
    m_iLevel = a_iLevel;
    m_fTargetHeight = (TFLOAT)a_iLevel * 0.33333334f;
}

void APropWater::LowerLevel()
{
    switch (m_iLevel) {
    case 3: SetLevel(2); m_iWaterState = 0; break;
    case 2: SetLevel(1); m_iWaterState = 0; break;
    case 1: SetLevel(0); m_iWaterState = 0; break;
    case 0: SetLevel(0); m_iWaterState = 2; break;
    }
}

void APropWater::RaiseLevel()
{
    TINT iLevel = m_iLevel;
    switch (iLevel) {
    case 3: SetLevel(3); m_iWaterState = 2; break;
    case 2: SetLevel(3); m_iWaterState = 1; break;
    case 1: SetLevel(2); m_iWaterState = iLevel; break;
    case 0: SetLevel(1); m_iWaterState = 1; break;
    }
}

// The level names WaterLevel takes, by level number.
static const TCHAR *s_aszWaterLevels[] = { "WATER_LEVEL_EMPTY", "WATER_LEVEL_ONE", "WATER_LEVEL_TWO", "WATER_LEVEL_FULL" };

TINT APropWater::GetLevelByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 4; i++) {
        if (TStringManager::String8CompareNoCase(s_aszWaterLevels[i], a_szName, -1) == 0)
            return i;
    }
    return 5;
}

TSTRIPPED const TCHAR *APropWater::UnkStripped(TINT a_iLevel)
{
    if (a_iLevel == 0)
        return "WATER_LEVEL_EMPTY";
    if (a_iLevel == 1)
        return "WATER_LEVEL_ONE";
    if (a_iLevel == 2)
        return "WATER_LEVEL_TWO";
    return "WATER_LEVEL_FULL";
}

void APropWater::SetPosition(const TVector4 &a_rcPosition)
{
    TFLOAT fDepth = (3 - m_iLevel) / 3.0f;
    m_vFullPosition = a_rcPosition + TVector4::VEC_NEGY * (m_fWaterDepth * fDepth);
    AWorldPropStatic::SetPosition(a_rcPosition);
}

void APropWater::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    SetVisible(1);
    TINT iLevel = m_iToggle;
    if (iLevel == 1) {
        if (m_iLevel != 3) {
            SetLevel(3);
            m_iWaterState = iLevel;
        }
    } else if (m_iLevel != 0) {
        SetLevel(0);
        m_iWaterState = 0;
    }
    m_iToggle ^= 1;
}

// Inline: the original emits them after the static initialiser, in this order.
inline TBOOL APropWater::CanInteract() { return 0; }
inline TINT APropWater::IsWater() { return 1; }
inline void APropWater::OnFrozen(TINT a_iFrozen) { m_iFrozen = a_iFrozen; }
inline TINT APropWater::CanBeFrozen() { return 1; }
inline TINT APropWater::ShowsIceCube() { return 0; }

// A stripped function's constant (-1.0) after SetPosition's.
static TSTRIPPED TFLOAT APropWater_StrippedMinusOne() { return -1.0f; }
