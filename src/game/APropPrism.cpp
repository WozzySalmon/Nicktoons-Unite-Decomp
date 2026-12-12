// Unit 0x7F1339CC-0x7F134934 (was game/Unk7F1339CC.cpp): APropPrism
// (include/game/APropPrism.h).
#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/APropPrism.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195670.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

TDEFINE_CLASS(APropPrism, AWorldPropStatic, 0x10000, 16);

APropPrism::APropPrism()
    : m_fUnk140(0.0f), m_fUnk144(0.0f), m_oUnk148(0.0f, -1.5f),
      m_oUnk15C(0.6f, 0.6f), m_iUnk170(0), m_iUnk174(-1)
{
    // The original clears the eleven model references once more after the
    // two controllers have been constructed.
    for (TINT i = 0; i < 11; i++)
        m_arefUnk110[i] = TNULL;
}

APropPrism::~APropPrism()
{
    Unk7F1347CC(0);
    for (TINT i = 0; i < 11; i++) {
        if (m_arefUnk110[i]) {
            AModelInstance *pModel = m_arefUnk110[i];
            m_arefUnk110[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
    if (m_refUnk13C) {
        AModelInstance *pModel = m_refUnk13C;
        m_refUnk13C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APropPrism::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    this->TUnk7F13ED24::Unk7F0828CC(a_pProperties);

    TVector4 oColour(0.1f, 0.1f, 0.1f, 1.0f);
    Unk7F082B04(oColour);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = oColour;

    TPString8 strType;
    a_pProperties->Unk7F06A0D4(strType, "PrismType");

    TString8 strBase(strType.GetString8().m_pBuffer, 0);
    TString8 strPrism = strBase.MakeLower() + "prism";
    strBase = strPrism;
    TString8 strBeam = "tt_" + strBase;
    strPrism = strBeam + "beam";
    TString8 strOn = "tt_" + strBase;
    strBeam = strOn + "on";

    for (TUINT i = 0; i < 11; i++) {
        if (m_arefUnk110[i] == TNULL) {
            m_arefUnk110[i] = lbl_801958A0->Unk7F05F25C(strPrism);
            AModelInstance *pModel = m_arefUnk110[i];
            pModel->Unk7F05C010(0);
            pModel->Unk7F05C808();
            pModel->Unk7F05BBDC(TMatrix44::IDENTITY);
            pModel->Unk7F05CEC8(0, 0);
            pModel->m_uiUnk14 |= 0x10;
            TVector4 oGlow(1.0f, 0.938719213f, 1.0f, 1.0f);
            pModel->m_vUnk20 = oGlow;
        }
    }
    for (TINT i = 0; i < 5; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->Unk7F05D584(TVector4::VEC_NEGY);
    }
    TVector4 oBeam(0.0f, 0.0f, 0.0f, 9.65566635f);
    for (TINT i = 0; i < 6; i++) {
        AModelInstance *pModel = m_arefUnk110[i + 5];
        if (pModel) {
            pModel->Unk7F05D2F0(oBeam);
            pModel->Unk7F05D584(TVector4::VEC_POSZ);
        }
    }
    if (m_refUnk13C == TNULL) {
        m_refUnk13C = lbl_801958A0->Unk7F05F25C(strBeam);
        m_refUnk13C->Unk7F05C010(1);
        m_refUnk13C->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_refUnk13C->Unk7F05CEC8(0, 0);
    }
}

void APropPrism::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 != 1) {
        Unk7F134740();
        this->TUnk7F13ED24::Unk7F13F230(this);
    }
}

void APropPrism::Unk7F084654()
{
    TINT i;
    {
        TVector4 oPos = m_vTranslation;
        oPos.y -= 1.0f;
        for (i = 0; i < 5; i++) {
            if (m_arefUnk110[i]) {
                m_arefUnk110[i]->Unk7F05BBDC(Unk7F083F24());
                m_arefUnk110[i]->Unk7F05BEC0(oPos);
                oPos.y -= 4.827833176f;
            }
        }
    }
    {
        TVector4 oPos = m_vTranslation;
        TVector4 oDir;
        {
            TMatrix44 oMatrix = Unk7F083F24();
            oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, oDir);
        }
        oDir.w = 1.0f;
        oPos.y -= 0.75f;
        for (i = 0; i < 6; i++) {
            if (m_arefUnk110[i + 5]) {
                m_arefUnk110[i + 5]->Unk7F05BEC0(oPos);
                m_arefUnk110[i + 5]->Unk7F05D584(oDir);
                TVector4 oScaled = oDir * 4.827833176f;
                oPos.Add(oScaled);
            }
        }
        if (m_refUnk13C)
            m_refUnk13C->Unk7F05BBDC(Unk7F083F24());
    }
}

void APropPrism::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (!(TVector4::DistanceSq(TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation) <= 625.0f))
        Unk7F1347CC(0);
    else if (m_iUnk170 == 1)
        Unk7F1347CC(1);

    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk170 == 1) {
        m_fUnk144 += a_fDeltaTime;
        if (m_fUnk144 < 1.0f) {
        } else {
            for (TINT i = 0; i < 6; i++) {
                if (m_arefUnk110[i + 5])
                    m_arefUnk110[i + 5]->Unk7F05C010(1);
            }
        }
    }
    m_fUnk140 += a_fDeltaTime;

    {
        TFLOAT fAngle = g_fTwoPi * (m_fUnk140 * 0.3f);
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.Unk7F2932B8(-fAngle);
        oMatrix.SetTranslation(m_vTranslation);
        m_oUnk15C.Unk7F1F6ED4(a_fDeltaTime);
        if (m_refUnk13C) {
            m_refUnk13C->Unk7F05BBDC(oMatrix);
            m_refUnk13C->Unk7F05CFAC(m_oUnk15C.m_fUnk0, 0, m_oUnk15C.GetUnk4(), 0);
        }
        m_oUnk148.Unk7F1F6ED4(a_fDeltaTime);
        for (TINT i = 0; i < 11; i++) {
            if (m_arefUnk110[i])
                m_arefUnk110[i]->Unk7F05CFAC(m_oUnk148.m_fUnk0, 0, m_oUnk148.GetUnk4(), 0);
        }
    }
}

void APropPrism::Unk7F083C50()
{
    AWorldPropStatic::Unk7F083C50();
    for (TINT i = 0; i < 11; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->Unk7F05D8B4();
    }
}

void APropPrism::Unk7F134740()
{
    m_iUnk170 = 1;
    for (TINT i = 0; i < 5; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->Unk7F05C010(1);
    }
    if (m_refUnk13C)
        m_refUnk13C->Unk7F05C010(1);
    m_fUnk80 = 54.1061630f;
    m_fUnk144 = 0.0f;
}

TINT APropPrism::Unk7F084614()
{
    return 1;
}

void APropPrism::Unk7F1347CC(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUnk174 == -1)
            m_iUnk174 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x273, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iUnk174 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk174);
        m_iUnk174 = -1;
    }
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropPrism_StrippedMinusOne() { return -1.0f; }
