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
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AEntityParams.h"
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
    SetHumSound(0);
    for (TINT i = 0; i < 11; i++) {
        if (m_arefUnk110[i]) {
            AModelInstance *pModel = m_arefUnk110[i];
            m_arefUnk110[i] = TNULL;
            lbl_801958A0->DestroyInstance(pModel);
        }
    }
    if (m_refUnk13C) {
        AModelInstance *pModel = m_refUnk13C;
        m_refUnk13C = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void APropPrism::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    this->ATriggerUtil::ProcessParams(a_pProperties);

    TVector4 oColour(0.1f, 0.1f, 0.1f, 1.0f);
    SetHalfSize(oColour);
    UpdateRadius();
    m_pCollision->m_vHalfSize = oColour;

    TPString8 strType;
    a_pProperties->GetValue(strType, "PrismType");

    TString8 strBase(strType.GetString8().m_pBuffer, 0);
    strBase = strBase.MakeLower() + "prism";
    TString8 strBeamName = "tt_" + strBase + "beam";
    TString8 strOnName = "tt_" + strBase + "on";

    TINT i;
    for (i = 0; i < 11; i++) {
        if (m_arefUnk110[i] == TNULL) {
            m_arefUnk110[i] = lbl_801958A0->CreateInstance(strBeamName);
            m_arefUnk110[i]->SetVisible(0);
            m_arefUnk110[i]->SetBlendModeAlpha();
            m_arefUnk110[i]->SetMatrix(TMatrix44::IDENTITY);
            m_arefUnk110[i]->SetUVWrap(0, 0);
            m_arefUnk110[i]->m_iFlags |= 0x10;
            TVector4 oGlow(1.0f, 0.938719213f, 1.0f, 1.0f);
            m_arefUnk110[i]->SetUnk20(oGlow);
        }
    }
    for (i = 0; i < 5; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->SetBillboardUp(TVector4::VEC_NEGY);
    }
    for (i = 5; i < 11; i++) {
        if (m_arefUnk110[i]) {
            TVector4 oBeam(0.0f, 0.0f, 0.0f, 9.65566635f);
            m_arefUnk110[i]->SetBoundingSphere(oBeam);
            m_arefUnk110[i]->SetBillboardUp(TVector4::VEC_POSZ);
        }
    }
    if (m_refUnk13C == TNULL) {
        m_refUnk13C = lbl_801958A0->CreateInstance(strOnName);
        m_refUnk13C->SetVisible(1);
        m_refUnk13C->SetMatrix(TMatrix44::IDENTITY);
        m_refUnk13C->SetUVWrap(0, 0);
    }
}

void APropPrism::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 != 1) {
        Activate();
        this->ATriggerUtil::TriggerAllTargets(this);
    }
}

void APropPrism::PostCreate()
{
    TINT i;
    {
        TVector4 oPos = m_vTranslation;
        oPos.y -= 1.0f;
        for (i = 0; i < 5; i++) {
            if (m_arefUnk110[i]) {
                m_arefUnk110[i]->SetMatrix(GetTransform());
                m_arefUnk110[i]->SetPosition(oPos);
                oPos.y -= 4.827833176f;
            }
        }
    }
    {
        TVector4 oPos = m_vTranslation;
        TVector4 oDir;
        {
            TMatrix44 oMatrix = GetTransform();
            oMatrix.GetBasisVector4(BASISVECTOR_FORWARD, oDir);
        }
        oDir.w = 1.0f;
        oPos.y -= 0.75f;
        for (i = 0; i < 6; i++) {
            if (m_arefUnk110[i + 5]) {
                m_arefUnk110[i + 5]->SetPosition(oPos);
                m_arefUnk110[i + 5]->SetBillboardUp(oDir);
                TVector4 oScaled = oDir * 4.827833176f;
                oPos.Add(oScaled);
            }
        }
        if (m_refUnk13C)
            m_refUnk13C->SetMatrix(GetTransform());
    }
}

void APropPrism::Tick(TFLOAT a_fDeltaTime)
{
    if (TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation) > 625.0f)
        SetHumSound(0);
    else if (m_iUnk170 == 1)
        SetHumSound(1);

    AWorldPropStatic::Tick(a_fDeltaTime);

    if (m_iUnk170 == 1) {
        m_fUnk144 += a_fDeltaTime;
        if (m_fUnk144 < 1.0f) {
        } else {
            for (TINT i = 0; i < 6; i++) {
                if (m_arefUnk110[i + 5])
                    m_arefUnk110[i + 5]->SetVisible(1);
            }
        }
    }
    m_fUnk140 += a_fDeltaTime;

    {
        TFLOAT fT = m_fUnk140 * 0.3f;
        TFLOAT fAngle = g_fTwoPi * fT;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateY2(-fAngle);
        oMatrix.SetTranslation(m_vTranslation);
        m_oUnk15C.Update(a_fDeltaTime);
        if (m_refUnk13C) {
            m_refUnk13C->SetMatrix(oMatrix);
            m_refUnk13C->SetFXMeshValues(m_oUnk15C.m_fUnk0, 0, m_oUnk15C.GetUnk4(), 0);
        }
        m_oUnk148.Update(a_fDeltaTime);
        for (TINT i = 0; i < 11; i++) {
            if (m_arefUnk110[i])
                m_arefUnk110[i]->SetFXMeshValues(m_oUnk148.m_fUnk0, 0, m_oUnk148.GetUnk4(), 0);
        }
    }
}

void APropPrism::PreRenderUpdate()
{
    AWorldPropStatic::PreRenderUpdate();
    for (TINT i = 0; i < 11; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->UpdateBillboard();
    }
}

void APropPrism::Activate()
{
    m_iUnk170 = 1;
    for (TINT i = 0; i < 5; i++) {
        if (m_arefUnk110[i])
            m_arefUnk110[i]->SetVisible(1);
    }
    if (m_refUnk13C)
        m_refUnk13C->SetVisible(1);
    m_fEntityRadius = 54.1061630f;
    m_fUnk144 = 0.0f;
}

TINT APropPrism::IsVisible()
{
    return 1;
}

void APropPrism::SetHumSound(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUnk174 == -1)
            m_iUnk174 = ASoundManager::ms_pSingleton->PlayCue3D(0x273, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iUnk174 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iUnk174);
        m_iUnk174 = -1;
    }
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropPrism_StrippedMinusOne() { return -1.0f; }
