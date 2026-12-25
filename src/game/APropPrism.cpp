// Unit 0x7F1339CC-0x7F134934 (was game/APropPrism.cpp): APropPrism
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

extern const TFLOAT g_fTwoPi;

TDEFINE_CLASS(APropPrism, AWorldPropStatic, 0x10000, 16);

APropPrism::APropPrism()
    : m_fSpinTime(0.0f), m_fActivateTime(0.0f), m_oBeamScroll(0.0f, -1.5f),
      m_oGlowScroll(0.6f, 0.6f), m_iActive(0), m_iSound(-1)
{
    // The original clears the eleven model references once more after the
    // two controllers have been constructed.
    for (TINT i = 0; i < 11; i++)
        m_apBeams[i] = TNULL;
}

APropPrism::~APropPrism()
{
    SetHumSound(0);
    for (TINT i = 0; i < 11; i++) {
        if (m_apBeams[i]) {
            AModelInstance *pModel = m_apBeams[i];
            m_apBeams[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
    if (m_pOnModel) {
        AModelInstance *pModel = m_pOnModel;
        m_pOnModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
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
        if (m_apBeams[i] == TNULL) {
            m_apBeams[i] = AModelManager::ms_pSingleton->CreateInstance(strBeamName);
            m_apBeams[i]->SetVisible(0);
            m_apBeams[i]->SetBlendModeAlpha();
            m_apBeams[i]->SetMatrix(TMatrix44::IDENTITY);
            m_apBeams[i]->SetUVWrap(0, 0);
            m_apBeams[i]->m_iFlags |= 0x10;
            TVector4 oGlow(1.0f, 0.938719213f, 1.0f, 1.0f);
            m_apBeams[i]->SetScale(oGlow);
        }
    }
    for (i = 0; i < 5; i++) {
        if (m_apBeams[i])
            m_apBeams[i]->SetBillboardUp(TVector4::VEC_NEGY);
    }
    for (i = 5; i < 11; i++) {
        if (m_apBeams[i]) {
            TVector4 oBeam(0.0f, 0.0f, 0.0f, 9.65566635f);
            m_apBeams[i]->SetBoundingSphere(oBeam);
            m_apBeams[i]->SetBillboardUp(TVector4::VEC_POSZ);
        }
    }
    if (m_pOnModel == TNULL) {
        m_pOnModel = AModelManager::ms_pSingleton->CreateInstance(strOnName);
        m_pOnModel->SetVisible(1);
        m_pOnModel->SetMatrix(TMatrix44::IDENTITY);
        m_pOnModel->SetUVWrap(0, 0);
    }
}

void APropPrism::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iActive != 1) {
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
            if (m_apBeams[i]) {
                m_apBeams[i]->SetMatrix(GetTransform());
                m_apBeams[i]->SetPosition(oPos);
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
            if (m_apBeams[i + 5]) {
                m_apBeams[i + 5]->SetPosition(oPos);
                m_apBeams[i + 5]->SetBillboardUp(oDir);
                TVector4 oScaled = oDir * 4.827833176f;
                oPos.Add(oScaled);
            }
        }
        if (m_pOnModel)
            m_pOnModel->SetMatrix(GetTransform());
    }
}

void APropPrism::Tick(TFLOAT a_fDeltaTime)
{
    if (TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation) > 625.0f)
        SetHumSound(0);
    else if (m_iActive == 1)
        SetHumSound(1);

    AWorldPropStatic::Tick(a_fDeltaTime);

    if (m_iActive == 1) {
        m_fActivateTime += a_fDeltaTime;
        if (m_fActivateTime < 1.0f) {
        } else {
            for (TINT i = 0; i < 6; i++) {
                if (m_apBeams[i + 5])
                    m_apBeams[i + 5]->SetVisible(1);
            }
        }
    }
    m_fSpinTime += a_fDeltaTime;

    {
        TFLOAT fT = m_fSpinTime * 0.3f;
        TFLOAT fAngle = g_fTwoPi * fT;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateY2(-fAngle);
        oMatrix.SetTranslation(m_vTranslation);
        m_oGlowScroll.Update(a_fDeltaTime);
        if (m_pOnModel) {
            m_pOnModel->SetMatrix(oMatrix);
            m_pOnModel->SetFXMeshValues(m_oGlowScroll.m_fValue1, 0, m_oGlowScroll.GetValue2(), 0);
        }
        m_oBeamScroll.Update(a_fDeltaTime);
        for (TINT i = 0; i < 11; i++) {
            if (m_apBeams[i])
                m_apBeams[i]->SetFXMeshValues(m_oBeamScroll.m_fValue1, 0, m_oBeamScroll.GetValue2(), 0);
        }
    }
}

void APropPrism::PreRenderUpdate()
{
    AWorldPropStatic::PreRenderUpdate();
    for (TINT i = 0; i < 11; i++) {
        if (m_apBeams[i])
            m_apBeams[i]->UpdateBillboard();
    }
}

void APropPrism::Activate()
{
    m_iActive = 1;
    for (TINT i = 0; i < 5; i++) {
        if (m_apBeams[i])
            m_apBeams[i]->SetVisible(1);
    }
    if (m_pOnModel)
        m_pOnModel->SetVisible(1);
    m_fEntityRadius = 54.1061630f;
    m_fActivateTime = 0.0f;
}

TINT APropPrism::IsVisible()
{
    return 1;
}

void APropPrism::SetHumSound(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iSound == -1)
            m_iSound = ASoundManager::ms_pSingleton->PlayCue3D(0x273, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound);
        m_iSound = -1;
    }
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropPrism_StrippedMinusOne() { return -1.0f; }
