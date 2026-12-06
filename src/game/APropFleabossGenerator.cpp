// Unit 0x7F12B05C-0x7F12C2EC: APropFleabossGenerator
// (include/game/APropFleabossGenerator.h).

#include <new>
// The original's .rodata has TRenderName's "[ERROR]" string and the two
// TTextureFactory HAL names after "bad_alloc", with no code here using them.
#include "toshi/TTextureFactory.h"
#include "game/APropFleabossGenerator.h"
#include "game/ARandom.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk7F05EF50.h"

extern TPString8 lbl_8019703C __asm__("lbl_8019703C");

TDEFINE_CLASS(APropFleabossGenerator, AWorldPropStatic, 0x10000, 16);

APropFleabossGenerator::APropFleabossGenerator()
    : AWorldPropStatic(TPString8::Create(TUnk80196050::GetTPString8Pool(), "jw_fleabossgenerator"))
    , m_oUnk13C(-0.5f, 0.0f)
    , m_oUnk150(-1.0f, 0.0f)
    , m_oUnk164(0.0f, 1.5f)
{
    m_iUnk138 = -1;

    m_fUnk188 = 0.0f;

    TString8 strName;
    for (TINT i = 1; i <= 3; i++) {
        strName.Format("dummy0%d", i);
        m_aiUnk178[i - 1] = m_oUnkD0.m_pUnk2C->Unk7F05C1C0(strName);
    }

    for (TINT i = 3; i > 0; i--)
        m_apUnk12C[i - 1] = TNULL;
}

APropFleabossGenerator::~APropFleabossGenerator()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aUnk118[i]) {
            AModelInstance *pModel = m_aUnk118[i].Get();
            m_aUnk118[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
        if (m_apUnk12C[i]) {
            m_apUnk12C[i]->Unk7F22CF78();
            m_apUnk12C[i] = TNULL;
        }
    }

    if (m_oUnk110) {
        AModelInstance *pModel = m_oUnk110.Get();
        m_oUnk110 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oUnk114) {
        AModelInstance *pModel = m_oUnk114.Get();
        m_oUnk114 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oUnk124) {
        AModelInstance *pModel = m_oUnk124.Get();
        m_oUnk124 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
    if (m_oUnk128) {
        AModelInstance *pModel = m_oUnk128.Get();
        m_oUnk128 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APropFleabossGenerator::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropStatic::Unk7F0828CC(a_pProperties);

    for (TINT i = 0; i < 3; i++) {
        if (!m_aUnk118[i]) {
            TString8 strName("fx_fleabossgenimpact");
            AModelInstance *pModel = lbl_801958A0->Unk7F05F25C(strName);
            m_aUnk118[i] = pModel;
            pModel->Unk7F05C010(1);
            pModel->Unk7F05C808();
            pModel->Unk7F05BBDC(TMatrix44::IDENTITY);
        }
    }

    if (m_aUnk118[0]) {
        TString8 strDummy("dummy05");
        m_iUnk138 = m_aUnk118[0]->Unk7F05C1C0(strDummy);
    }

    if (!m_oUnk110) {
        TString8 strName("fx_fleabossgencharge");
        m_oUnk110 = lbl_801958A0->Unk7F05F25C(strName);
        m_oUnk110->Unk7F05C010(1);
        m_oUnk110->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_oUnk110->Unk7F05C808();
        m_oUnk110->Unk7F05CEC8(0, 0);
        m_oUnk110->Unk7F05CD80(0);
    }
    if (!m_oUnk114) {
        TString8 strName("fx_fleabossgenchargeadd");
        m_oUnk114 = lbl_801958A0->Unk7F05F25C(strName);
        m_oUnk114->Unk7F05C010(1);
        m_oUnk114->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_oUnk114->Unk7F05C808();
        m_oUnk114->Unk7F05CEC8(0, 0);
        m_oUnk114->Unk7F05CD80(0);
    }
    if (!m_oUnk124) {
        TString8 strName("fx_fleabossgenglow");
        m_oUnk124 = lbl_801958A0->Unk7F05F25C(strName);
        m_oUnk124->Unk7F05C010(1);
        m_oUnk124->Unk7F05C808();
        m_oUnk124->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_oUnk124->m_uiUnk14 |= 0x10;
    }
    if (!m_oUnk128) {
        TString8 strName("fx_fleabossgensphere");
        m_oUnk128 = lbl_801958A0->Unk7F05F25C(strName);
        m_oUnk128->Unk7F05C010(1);
        m_oUnk128->Unk7F05C808();
        m_oUnk128->Unk7F05BBDC(TMatrix44::IDENTITY);
    }

    Unk7F082B04(TVector4(1.7f, 2.8f, 1.7f));
    Unk7F0827A0();
}

void APropFleabossGenerator::Unk7F084654()
{
    TINT i;
    {
        AModelInstance *pOwnerModel = m_oUnkD0.m_pUnk2C;
        TMatrix44 oTransform = Unk7F083F24();
        pOwnerModel->Unk7F05BBDC(oTransform);
    }
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    TUnk7F059C10 *pD0 = &m_oUnkD0;

    for (i = 0; i < 3; i++) {
        if (m_aUnk118[i]) {
            pD0->m_pUnk2C->Unk7F05C25C(m_aiUnk178[i + 1], oMatrix);
            m_aUnk118[i]->Unk7F05BBDC(oMatrix);
        }
    }
    oMatrix.Identity();
    pD0->m_pUnk2C->Unk7F05C25C(m_aiUnk178[0], oMatrix);

    if (m_oUnk110)
        m_oUnk110->Unk7F05BBDC(Unk7F083F24());
    if (m_oUnk114)
        m_oUnk114->Unk7F05BBDC(Unk7F083F24());
    if (m_oUnk124)
        m_oUnk124->Unk7F05BEC0(oMatrix.GetTranslation());
    if (m_oUnk128) {
        m_oUnk128->Unk7F05BBDC(Unk7F083F24());
        m_oUnk128->Unk7F05BEC0(oMatrix.GetTranslation());
    }
}

void APropFleabossGenerator::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);

    m_fUnk188 += a_fDeltaTime;
    if (!(m_fUnk188 < 0.05f)) {
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        TFLOAT fMin = 0.75f;
        TFLOAT fMax = 1.0f;
        for (TINT i = 0; i < 3; i++) {
            if (m_aUnk118[i]) {
                TFLOAT fValue = (fMax - fMin) * pRandom->GetFloat() + fMin;
                m_aUnk118[i]->Unk7F05C5A0(fValue);
            }
        }
        m_fUnk188 = 0.0f;
    }

    if (m_oUnk110) {
        TUnk7F1F6E64 *pUnk = &m_oUnk13C;
        pUnk->TUnk7F1F6E64::Unk7F1F6ED4(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk110;
        pModel->Unk7F05CFAC(0, 0, pUnk->m_fUnk0, pUnk->m_fUnk4);
    }
    if (m_oUnk114) {
        TUnk7F1F6E64 *pUnk = &m_oUnk150;
        pUnk->TUnk7F1F6E64::Unk7F1F6ED4(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk114;
        pModel->Unk7F05CFAC(0, 0, pUnk->m_fUnk0, pUnk->m_fUnk4);
    }
    if (m_oUnk128) {
        TUnk7F1F6E64 *pUnk = &m_oUnk164;
        pUnk->TUnk7F1F6E64::Unk7F1F6ED4(a_fDeltaTime);
        AModelInstance *pModel = m_oUnk128;
        pModel->Unk7F05CFAC(0, 0, pUnk->m_fUnk0, pUnk->m_fUnk4);
    }
}

void APropFleabossGenerator::Unk7F083C50()
{
    AWorldPropStatic::Unk7F083C50();
    if (m_oUnk124)
        m_oUnk124->Unk7F05D8B4();
}

void APropFleabossGenerator::Unk7F082814(TBOOL a_bOn)
{
    TRef<AModelInstance> *pModels = m_aUnk118;
    AParticleSystemGeneric **ppEffects = m_apUnk12C;
    if (a_bOn == 1) {
        for (TINT i = 0; i < 3; i++) {
            if (pModels[i] && !ppEffects[i]) {
                TMatrix44 oMatrix;
                pModels[i]->Unk7F05C25C(m_iUnk138, oMatrix);
                TVector4 vUnk = oMatrix.GetTranslation();
                vUnk.w = 1.0f;
                TVector4 vDir(-vUnk.x, -vUnk.y, -vUnk.z, 1.0f);
                ppEffects[i] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019703C, vUnk, vDir, 1);
            }
        }
        return;
    }

    for (TINT i = 0; i < 3; i++) {
        if (ppEffects[i]) {
            ppEffects[i]->Unk7F22CF48(0, 1);
            ppEffects[i] = TNULL;
        }
    }
}
