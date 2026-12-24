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

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropWater, AWorldPropStatic, 0x10000, 16);

static const TFLOAT s_fScrollSpeed = 0.3f;

APropWater::APropWater()
    : m_fUnk114(1.0f)
    , m_fUnk118(1.0f)
    , m_iUnk11C(1)
    , m_iUnk120(0)
    , m_iUnk124(2)
    , m_fUnk128(0.5f)
    , m_vUnk130(TVector4::VEC_ZERO)
    , m_iUnk140(0)
    , m_fUnk144(0.0f)
    , m_iUnk148(0)
    , m_fUnk14C(s_fScrollSpeed)
    , m_fUnk150(1.0f)
    , m_iUnk154(0x12C)
    , m_fUnk158(0.5f)
    , m_iUnk15C(1)
    , m_iUnk160(0)
{
    APlayerData *pSettings = AGameplayData::ms_pSingleton->m_pUnk24;
    m_fUnk14C = pSettings->m_fUnk00;
    m_fUnk150 = pSettings->m_fUnk04;
    m_iUnk154 = pSettings->m_iUnk08;
    m_fUnk158 = pSettings->m_fEscortDistance;
    m_fUnk110 = m_fUnk14C;
    for (TINT i = 0; i < 3; i++)
        m_aRef178[i] = TNULL;
}

APropWater::~APropWater()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aRef178[i]) {
            AModelInstance *pModel = m_aRef178[i].Get();
            m_aRef178[i] = TNULL;
            lbl_801958A0->DestroyInstance(pModel);
        }
    }
}

void APropWater::Create(const TVector4 &a_rcPosition, const TVector4 &a_rcColour, const TCHAR *a_szName, TINT a_iLevel, TFLOAT a_f1, TINT a_iInfinite, TFLOAT a_f2, TFLOAT a_f3)
{
    SetHalfSize(a_rcColour);
    AStaticMesh *pModel = &m_oUnkD0;
    UpdateRadius();
    TString8 sName((T2Allocator *)TNULL);
    sName = a_szName;
    AStaticMeshManager::ms_pSingleton->RegisterMesh(&sName, pModel);
    if (pModel->m_pUnk2C->HasFXMaterial() == 1)
        pModel->m_pUnk2C->SetUVWrap(0, 0);
    SetLevel(a_iLevel);
    m_fUnk128 = a_f1;
    m_fUnk114 = m_fUnk118;
    m_iUnk148 = a_iInfinite;
    m_pCollision->m_vHalfSize = a_rcColour;
    m_pCollision->m_iFlags = 0;
    m_oUnk164.Set(a_f2, a_f3);
    SetPosition(a_rcPosition);
    SetVisible(0);
    TVector4 v(0.0f, 0.0f, 0.0f, m_fEntityRadius);
    pModel->m_pUnk2C->SetBoundingSphere(v);
}

void APropWater::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pSprayClass = &AProjectileWaterSpray::ms_oClass;
    if (a_rObject.GetClass()->IsA(pSprayClass)) {
        m_iUnk140++;
        if (m_iUnk140 > m_iUnk154 && m_fUnk144 <= 0.0f) {
            HandleMessage(&a_rObject, 0x22, TNULL);
            m_iUnk140 = 0;
            m_fUnk144 = m_fUnk150;
        }
    }
    TClass *pBobClass = &ABob::ms_oClass;
    a_rObject.GetClass()->IsA(pBobClass);
}

void APropWater::HandleMessage(void *a_pUnk, TINT a_iId, TVector4 *a_pUnk2)
{
    switch (a_iId) {
    case 0x85:
        if (m_iUnk11C == 1 && m_iUnk148 == 0) {
            m_fUnk110 = m_fUnk14C;
            LowerLevel();
        }
        break;
    case 0x86:
    case 0x22:
        SetVisible(1);
        if (m_iUnk120 != 3)
            RaiseLevel();
        break;
    }
}

void APropWater::Tick(TFLOAT a_fDelta)
{
    if (m_iUnk160 == 0) {
        if (m_ucEntityBits & 0x10) {
            if (m_oUnkD0.GetModel()->HasFXMaterial() == 1) {
                m_oUnk164.Update(a_fDelta);
                m_oUnkD0.GetModel()->SetFXMeshValues(m_oUnk164.m_fUnk0, 0, m_oUnk164.GetUnk4(), 0);
            }
            for (TINT i = 0; i < 3; i++) {
                if (m_aRef178[i]) {
                    if (m_aRef178[i]->HasFXMaterial() == 1) {
                        m_aUnk184[i].Update(a_fDelta);
                        m_aRef178[i]->SetFXMeshValues(m_aUnk184[i].m_fUnk0, 0, m_aUnk184[i].GetUnk4(), 0);
                    }
                }
            }
        }
    }

    if (m_fUnk110 > 0.0f) {
        m_fUnk110 -= a_fDelta;
    } else {
        switch (m_iUnk124) {
        case 0: {
            m_fUnk114 -= a_fDelta * m_fUnk158;
            if (m_fUnk114 > m_fUnk118) {
                AWorldPropStatic::SetPosition(m_vUnk130 + (TVector4::VEC_POSY * (1.0f - m_fUnk114)) * m_fUnk128);
            } else {
                m_fUnk114 = m_fUnk118;
                m_iUnk124 = 2;
            }
            break;
        }
        case 1: {
            m_fUnk114 += a_fDelta * m_fUnk158;
            if (m_fUnk114 >= m_fUnk118) {
                m_fUnk114 = m_fUnk118;
                m_iUnk124 = 2;
            } else {
                AWorldPropStatic::SetPosition(m_vUnk130 + (TVector4::VEC_POSY * (1.0f - m_fUnk114)) * m_fUnk128);
            }
            break;
        }
        case 2:
            IsDrying();
            break;
        }
    }

    if (m_fUnk144 > 0.0f)
        m_fUnk144 -= a_fDelta;
    AWorldPropStatic::Tick(a_fDelta);
}

void APropWater::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropStatic::ProcessParams(a_pProperties);
    AStaticMesh *pModel = &m_oUnkD0;
    pModel->m_pUnk2C->SetBlendModeAlpha();
    pModel->m_pUnk2C->SetFXMaterialFlag(1);
    pModel->m_pUnk2C->SetVisible(1);
    if (pModel->m_pUnk2C->HasFXMaterial() == 1)
        pModel->m_pUnk2C->SetUVWrap(0, 0);

    TFLOAT fDefault = 0.0f;
    TFLOAT fV = fDefault;
    a_pProperties->GetFloat(fDefault, "UVScroll1_U");
    a_pProperties->GetFloat(fV, "UVScroll1_V");
    m_oUnk164.Set(fDefault, fV);

    TPString8 sModel;
    TString8 sName((T2Allocator *)TNULL);
    for (TINT i = 0; i < 3; i++) {
        sName.Format("Model%d", i + 2);
        if (a_pProperties->GetString(sModel, sName) && sModel.GetString8().Length() > 0 && !m_aRef178[i]) {
            m_aRef178[i] = lbl_801958A0->CreateInstance(sModel.GetString8());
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
        m_aUnk184[i].Set(fDefault, fV);
    }
    const TCHAR *szLevel;
    a_pProperties->GetValue(szLevel, "WaterLevel");
    TINT iLevel = GetLevelByName(szLevel);
    m_iUnk120 = iLevel;
    SetLevel(iLevel);
    m_fUnk114 = m_fUnk118;
    a_pProperties->GetValue(m_fUnk128, "WaterDepth");
    a_pProperties->GetFlag(m_iUnk148, "InfiniteWater");
    m_pCollision->m_iFlags = 0;
    m_oUnkD0.GetModel()->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, m_fEntityRadius));
}

void APropWater::PostCreate()
{
    m_oUnkD0.m_pUnk2C->SetMatrix(GetTransform());
    for (TINT i = 0; i < 3; i++) {
        AModelInstance *pModel = m_aRef178[i].Get();
        if (pModel)
            pModel->SetMatrix(GetTransform());
    }
}

TBOOL APropWater::IsDrying()
{
    if (m_fUnk114 > 0.0f) {
        m_iUnk11C = 1;
        return 1;
    }
    m_iUnk11C = 0;
    return 0;
}

void APropWater::SetLevel(TINT a_iLevel)
{
    m_iUnk120 = a_iLevel;
    m_fUnk118 = (TFLOAT)a_iLevel * 0.33333334f;
}

void APropWater::LowerLevel()
{
    switch (m_iUnk120) {
    case 3: SetLevel(2); m_iUnk124 = 0; break;
    case 2: SetLevel(1); m_iUnk124 = 0; break;
    case 1: SetLevel(0); m_iUnk124 = 0; break;
    case 0: SetLevel(0); m_iUnk124 = 2; break;
    }
}

void APropWater::RaiseLevel()
{
    TINT iLevel = m_iUnk120;
    switch (iLevel) {
    case 3: SetLevel(3); m_iUnk124 = 2; break;
    case 2: SetLevel(3); m_iUnk124 = 1; break;
    case 1: SetLevel(2); m_iUnk124 = iLevel; break;
    case 0: SetLevel(1); m_iUnk124 = 1; break;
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
    TFLOAT fDepth = (3 - m_iUnk120) / 3.0f;
    m_vUnk130 = a_rcPosition + TVector4::VEC_NEGY * (m_fUnk128 * fDepth);
    AWorldPropStatic::SetPosition(a_rcPosition);
}

void APropWater::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    SetVisible(1);
    TINT iLevel = m_iUnk15C;
    if (iLevel == 1) {
        if (m_iUnk120 != 3) {
            SetLevel(3);
            m_iUnk124 = iLevel;
        }
    } else if (m_iUnk120 != 0) {
        SetLevel(0);
        m_iUnk124 = 0;
    }
    m_iUnk15C ^= 1;
}

// Inline: the original emits them after the static initialiser, in this order.
inline TBOOL APropWater::CanInteract() { return 0; }
inline TINT APropWater::IsWater() { return 1; }
inline void APropWater::OnFrozen(TINT a_iUnk) { m_iUnk160 = a_iUnk; }
inline TINT APropWater::CanBeFrozen() { return 1; }
inline TINT APropWater::ShowsIceCube() { return 0; }

// A stripped function's constant (-1.0) after SetPosition's.
static TSTRIPPED TFLOAT APropWater_StrippedMinusOne() { return -1.0f; }
