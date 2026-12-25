// Unit 0x7F132904-0x7F1339CC: APropPortal (include/game/APropPortal.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..."
// string between "bad_alloc" and the portal's strings.
#include "toshi/TRenderName.h"
#include "game/APropPortal.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "game/ASSeq.h"
#include "game/AAnimatableObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern const TFLOAT g_fTwoPi;

TDEFINE_CLASS(APropPortal, AWorldPropAnimated, 0x10000, 16);

APropPortal::APropPortal()
    : AWorldPropAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "fx_portal")),
      m_fSpinTime(0.0f),
      m_iGhostPortal(0),
      m_oScroll(-0.75f, 0.0f)
{
    m_fPortalStateTime = 0.0f;
    m_iPortalState = 2;

    AModelManager *pManager = g_pModelManager;
    {
        TString8 strModel("fx_portal_02");
        m_pPortalModel = pManager->CreateInstance(strModel);
    }
    m_pPortalModel->SetMatrix(TMatrix44::IDENTITY);
    m_pPortalModel->SetBlendModeAlpha();
    m_pPortalModel->SetVisible(1);
    m_pPortalModel->SetFXMaterialFlag(1);

    m_strActorName = "portal";
}

APropPortal::~APropPortal()
{
    if (m_pPortalModel) {
        AModelInstance *pModel = m_pPortalModel.Get();
        m_pPortalModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void APropPortal::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TVector4 vScale(0.1f, 0.1f, 0.1f, 1.0f);
    SetHalfSize(vScale);
    UpdateRadius();

    TFLOAT fScale = 1.0f;
    a_pProperties->GetFloat(fScale, "Scale");
    if (fScale != 1.0f) {
        {
            TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
            ref->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }
        if (m_pPortalModel.Get())
            m_pPortalModel->m_vScale.Set(fScale, fScale, fScale, 1.0f);
    }

    TPString8 strType;
    if (a_pProperties->GetString(strType, "Type")) {
        if (TStringManager::String8CompareNoCase("ghost", *(const TString8 *)strType) == 0) {
            m_iGhostPortal = 1;
            {
                TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
                ref->BlendToState(1, 0.0f);
            }
            if (m_pPortalModel.Get())
                m_pPortalModel->SetVisible(0);
        } else if (TStringManager::String8CompareNoCase("reality", *(const TString8 *)strType) == 0) {
            m_iGhostPortal = 0;
        }
    }

    m_pCollision->m_vHalfSize = vScale;
}

void APropPortal::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();

    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetMatrix(GetTransform());
    }
    if (m_iGhostPortal == 1) {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetUVWrap(0, 1);
    } else {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetUVWrap(0, 0);
    }
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetBlendModeAlpha();
    }
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        ref->SetFXMaterialFlag(1);
    }
    if (m_pPortalModel.Get())
        m_pPortalModel->SetMatrix(GetTransform());
    SetVisible(1);
}

void APropPortal::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    m_fSpinTime += a_fDeltaTime;
    if (m_ucEntityBits & 0x10) {
        m_oScroll.Update(a_fDeltaTime);
        if (m_iGhostPortal == 1) {
            TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
            ref->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 1);
        } else {
            TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
            ref->SetFXMeshValues(m_oScroll.GetValue1(), 0, m_oScroll.GetValue2(), 0);
        }
        if (m_pPortalModel.Get()) {
            TMatrix44 m = GetTransform();
            m.RotateZ2(-m_fSpinTime * g_fTwoPi * 0.25f);
            m_pPortalModel->SetMatrix(m);
        }
    }

    switch (m_iPortalState) {
    case 0:
        m_fPortalStateTime += a_fDeltaTime;
        if (m_fPortalStateTime >= 0.25f) {
            m_iPortalState = 4;
            m_fPortalStateTime = 0.0f;
            return;
        }
        SetPortalScale(m_fPortalStateTime * 5.2f);
        return;
    case 4:
        m_fPortalStateTime += a_fDeltaTime;
        if (m_fPortalStateTime >= 0.1f)
            m_iPortalState = 2;
        SetPortalScale(1.3f - m_fPortalStateTime * 2.9999995f);
        return;
    case 1:
        m_fPortalStateTime += a_fDeltaTime;
        if (m_fPortalStateTime >= 0.25f) {
            m_iPortalState = 3;
            SetVisible(0);
            return;
        }
        SetPortalScale(1.3f - m_fPortalStateTime * 5.2f);
        return;
    case 5:
        m_fPortalStateTime += a_fDeltaTime;
        if (m_fPortalStateTime >= 0.1f) {
            m_iPortalState = 1;
            m_fPortalStateTime = 0.0f;
            return;
        }
        SetPortalScale(m_fPortalStateTime * 2.9999995f + 1.0f);
        return;
    default:
        SetPortalScale(1.0f);
        return;
    }
}

void APropPortal::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    if (m_iGhostPortal != 1 && m_pPortalModel.Get())
        m_pPortalModel->SetVisible(a_iUnk);
}

void APropPortal::SetPortalScale(TFLOAT a_fScale)
{
    {
        TRef<AModelInstance> ref(m_pAnimatable->GetModelRef());
        SetModelUnk20(ref.Get(), a_fScale);
    }
    if (m_pPortalModel.Get())
        SetModelUnk20(m_pPortalModel.Get(), a_fScale);
}

TBOOL APropPortal::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    ASSeq::CustomCommand *pCommand = (ASSeq::CustomCommand *)a_pCommand;
    if (a_iType == ASSeq::COMMAND_CUSTOM) {
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "open") == 0) {
            Open();
            return TTRUE;
        }
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "close") == 0) {
            Close();
            return TTRUE;
        }
    }
    return ANTWorldEntityAnimated::StartSeqCommand(a_iType, a_pCommand);
}

void APropPortal::Open()
{
    m_iPortalState = 0;
    m_fPortalStateTime = 0.0f;
    SetVisible(1);
}

void APropPortal::Close()
{
    m_iPortalState = 5;
    m_fPortalStateTime = 0.0f;
}

TFLOAT APropPortal::UnkStripped()
{
    return -1.0f;
}
