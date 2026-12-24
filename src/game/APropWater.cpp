// Unit 0x7F13AFD4-0x7F13C34C: APropWater (include/game/APropWater.h).
#include <new>
// The original's .rodata has "[ERROR] ..." after "bad_alloc"; this header
// is what puts it in game/APropGlowStatic.cpp and the other prop units.
#include "toshi/TRenderName.h"

#include "game/APropWater.h"
#include "game/AProjectileWaterSpray.h"
#include "game/ABob.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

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
    TUnk8019599CInner *pSettings = TUnk8019599C::ms_pSingleton->m_pUnk24;
    m_fUnk14C = pSettings->m_fUnk00;
    m_fUnk150 = pSettings->m_fUnk04;
    m_iUnk154 = pSettings->m_iUnk08;
    m_fUnk158 = pSettings->m_fUnk0C;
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
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void APropWater::Unk7F13B418(const TVector4 &a_rcPosition, const TVector4 &a_rcColour, const TCHAR *a_szName, TINT a_iLevel, TFLOAT a_f1, TINT a_iInfinite, TFLOAT a_f2, TFLOAT a_f3)
{
    Unk7F082B04(a_rcColour);
    TUnk7F059C10 *pModel = &m_oUnkD0;
    Unk7F0827A0();
    TString8 sName((T2Allocator *)TNULL);
    sName = a_szName;
    TUnk80195870::ms_pSingleton->Unk7F059F60(&sName, pModel);
    if (pModel->m_pUnk2C->Unk7F05C5C4() == 1)
        pModel->m_pUnk2C->Unk7F05CEC8(0, 0);
    Unk7F13BE88(a_iLevel);
    m_fUnk128 = a_f1;
    m_fUnk114 = m_fUnk118;
    m_iUnk148 = a_iInfinite;
    m_pUnk20->m_vUnk20 = a_rcColour;
    m_pUnk20->m_iUnk38 = 0;
    m_oUnk164.Set(a_f2, a_f3);
    Unk7F084118(a_rcPosition);
    Unk7F08461C(0);
    TVector4 v(0.0f, 0.0f, 0.0f, m_fUnk80);
    pModel->m_pUnk2C->Unk7F05D2F0(v);
}

void APropWater::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pSprayClass = &AProjectileWaterSpray::ms_oClass;
    if (a_rObject.GetClass()->IsA(pSprayClass)) {
        m_iUnk140++;
        if (m_iUnk140 > m_iUnk154 && !(m_fUnk144 > 0.0f)) {
            Unk7F084650(&a_rObject, 0x22, TNULL);
            m_iUnk140 = 0;
            m_fUnk144 = m_fUnk150;
        }
    }
    TClass *pBobClass = &ABob::ms_oClass;
    a_rObject.GetClass()->IsA(pBobClass);
}

void APropWater::Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pUnk2)
{
    switch (a_iId) {
    case 0x85:
        if (m_iUnk11C == 1 && m_iUnk148 == 0) {
            m_fUnk110 = m_fUnk14C;
            Unk7F13BECC();
        }
        break;
    case 0x86:
    case 0x22:
        Unk7F08461C(1);
        if (m_iUnk120 != 3)
            Unk7F13BF70();
        break;
    }
}

void APropWater::Unk7F082B5C(TFLOAT a_fDelta)
{
    if (m_iUnk160 == 0) {
        if (m_ucUnkB8 & 0x10) {
            if (m_oUnkD0.GetModel()->Unk7F05C5C4() == 1) {
                m_oUnk164.Unk7F1F6ED4(a_fDelta);
                m_oUnkD0.GetModel()->Unk7F05CFAC(m_oUnk164.m_fUnk0, 0, m_oUnk164.GetUnk4(), 0);
            }
            for (TINT i = 0; i < 3; i++) {
                if (m_aRef178[i]) {
                    if (m_aRef178[i]->Unk7F05C5C4() == 1) {
                        m_aUnk184[i].Unk7F1F6ED4(a_fDelta);
                        m_aRef178[i]->Unk7F05CFAC(m_aUnk184[i].m_fUnk0, 0, m_aUnk184[i].GetUnk4(), 0);
                    }
                }
            }
        }
    }

    if (!(m_fUnk110 <= 0.0f)) {
        m_fUnk110 -= a_fDelta;
    } else {
        switch (m_iUnk124) {
        case 0: {
            m_fUnk114 -= a_fDelta * m_fUnk158;
            if (!(m_fUnk114 <= m_fUnk118)) {
                AWorldPropStatic::Unk7F084118(m_vUnk130 + (TVector4::VEC_POSY * (1.0f - m_fUnk114)) * m_fUnk128);
            } else {
                m_fUnk114 = m_fUnk118;
                m_iUnk124 = 2;
            }
            break;
        }
        case 1: {
            m_fUnk114 += a_fDelta * m_fUnk158;
            if (!(m_fUnk114 < m_fUnk118)) {
                m_fUnk114 = m_fUnk118;
                m_iUnk124 = 2;
            } else {
                AWorldPropStatic::Unk7F084118(m_vUnk130 + (TVector4::VEC_POSY * (1.0f - m_fUnk114)) * m_fUnk128);
            }
            break;
        }
        case 2:
            Unk7F13BE50();
            break;
        }
    }

    if (!(m_fUnk144 <= 0.0f))
        m_fUnk144 -= a_fDelta;
    AWorldPropStatic::Unk7F082B5C(a_fDelta);
}

void APropWater::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropStatic::Unk7F0828CC(a_pProperties);
    TUnk7F059C10 *pModel = &m_oUnkD0;
    pModel->m_pUnk2C->Unk7F05C808();
    pModel->m_pUnk2C->Unk7F05CD80(1);
    pModel->m_pUnk2C->Unk7F05C010(1);
    if (pModel->m_pUnk2C->Unk7F05C5C4() == 1)
        pModel->m_pUnk2C->Unk7F05CEC8(0, 0);

    TFLOAT fDefault = 0.0f;
    TFLOAT fV = fDefault;
    a_pProperties->Unk7F069C10(fDefault, "UVScroll1_U");
    a_pProperties->Unk7F069C10(fV, "UVScroll1_V");
    m_oUnk164.Set(fDefault, fV);

    TPString8 sModel;
    TString8 sName((T2Allocator *)TNULL);
    for (TINT i = 0; i < 3; i++) {
        sName.Format("Model%d", i + 2);
        if (a_pProperties->Unk7F069F8C(sModel, sName) && sModel.GetString8().Length() > 0 && !m_aRef178[i]) {
            m_aRef178[i] = lbl_801958A0->Unk7F05F25C(sModel.GetString8());
            m_aRef178[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_aRef178[i]->Unk7F05C808();
            m_aRef178[i]->Unk7F05CD80(1);
            m_aRef178[i]->Unk7F05C010(1);
            if (m_aRef178[i]->Unk7F05C5C4() == 1)
                m_aRef178[i]->Unk7F05CEC8(0, 0);
            m_aRef178[i]->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, m_fUnk80));
        }
        fDefault = 0.0f;
        fV = 0.0f;
        sName.Format("UVScroll%d_U", i + 2);
        a_pProperties->Unk7F069C10(fDefault, sName);
        sName.Format("UVScroll%d_V", i + 2);
        a_pProperties->Unk7F069C10(fV, sName);
        m_aUnk184[i].Set(fDefault, fV);
    }
    const TCHAR *szLevel;
    a_pProperties->Unk7F06A0F4(szLevel, "WaterLevel");
    TINT iLevel = Unk7F13C00C(szLevel);
    m_iUnk120 = iLevel;
    Unk7F13BE88(iLevel);
    m_fUnk114 = m_fUnk118;
    a_pProperties->Unk7F069E78(m_fUnk128, "WaterDepth");
    a_pProperties->Unk7F069E98(m_iUnk148, "InfiniteWater");
    m_pUnk20->m_iUnk38 = 0;
    m_oUnkD0.GetModel()->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, m_fUnk80));
}

void APropWater::Unk7F084654()
{
    m_oUnkD0.m_pUnk2C->Unk7F05BBDC(Unk7F083F24());
    for (TINT i = 0; i < 3; i++) {
        AModelInstance *pModel = m_aRef178[i].Get();
        if (pModel)
            pModel->Unk7F05BBDC(Unk7F083F24());
    }
}

TBOOL APropWater::Unk7F13BE50()
{
    if (m_fUnk114 > 0.0f) {
        m_iUnk11C = 1;
        return 1;
    }
    m_iUnk11C = 0;
    return 0;
}

void APropWater::Unk7F13BE88(TINT a_iLevel)
{
    m_iUnk120 = a_iLevel;
    m_fUnk118 = (TFLOAT)a_iLevel * 0.33333334f;
}

void APropWater::Unk7F13BECC()
{
    switch (m_iUnk120) {
    case 3: Unk7F13BE88(2); m_iUnk124 = 0; break;
    case 2: Unk7F13BE88(1); m_iUnk124 = 0; break;
    case 1: Unk7F13BE88(0); m_iUnk124 = 0; break;
    case 0: Unk7F13BE88(0); m_iUnk124 = 2; break;
    }
}

void APropWater::Unk7F13BF70()
{
    TINT iLevel = m_iUnk120;
    switch (iLevel) {
    case 3: Unk7F13BE88(3); m_iUnk124 = 2; break;
    case 2: Unk7F13BE88(3); m_iUnk124 = 1; break;
    case 1: Unk7F13BE88(2); m_iUnk124 = iLevel; break;
    case 0: Unk7F13BE88(1); m_iUnk124 = 1; break;
    }
}

// The level names WaterLevel takes, by level number.
static const TCHAR *s_aszWaterLevels[] = { "WATER_LEVEL_EMPTY", "WATER_LEVEL_ONE", "WATER_LEVEL_TWO", "WATER_LEVEL_FULL" };

TINT APropWater::Unk7F13C00C(const TCHAR *a_szName)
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

void APropWater::Unk7F084118(const TVector4 &a_rcPosition)
{
    TFLOAT fDepth = (3 - m_iUnk120) / 3.0f;
    m_vUnk130 = a_rcPosition + TVector4::VEC_NEGY * (m_fUnk128 * fDepth);
    AWorldPropStatic::Unk7F084118(a_rcPosition);
}

void APropWater::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F08461C(1);
    TINT iLevel = m_iUnk15C;
    if (iLevel == 1) {
        if (m_iUnk120 != 3) {
            Unk7F13BE88(3);
            m_iUnk124 = iLevel;
        }
    } else if (m_iUnk120 != 0) {
        Unk7F13BE88(0);
        m_iUnk124 = 0;
    }
    m_iUnk15C ^= 1;
}

// Inline: the original emits them after the static initialiser, in this order.
inline TBOOL APropWater::Unk7F08469C() { return 0; }
inline TINT APropWater::Unk7F0846B4() { return 1; }
inline void APropWater::Unk7F084714(TINT a_iUnk) { m_iUnk160 = a_iUnk; }
inline TINT APropWater::Unk7F08470C() { return 1; }
inline TINT APropWater::Unk7F08471C() { return 0; }

// A stripped function's constant (-1.0) after Unk7F084118's.
static TSTRIPPED TFLOAT APropWater_StrippedMinusOne() { return -1.0f; }
