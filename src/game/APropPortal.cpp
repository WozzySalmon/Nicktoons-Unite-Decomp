// Unit 0x7F132904-0x7F1339CC: APropPortal (include/game/APropPortal.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..."
// string between "bad_alloc" and the portal's strings.
#include "toshi/TRenderName.h"
#include "game/APropPortal.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F1337D8.h"
#include "game/AAnimatableObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
extern const TFLOAT lbl_801984D0;

TDEFINE_CLASS(APropPortal, AWorldPropAnimated, 0x10000, 16);

APropPortal::APropPortal()
    : AWorldPropAnimated(TPString8::Create(TStringPools::GetTPString8Pool(), "fx_portal")),
      m_fUnk170(0.0f),
      m_iUnk174(0),
      m_oUnk178(-0.75f, 0.0f)
{
    m_fUnk190 = 0.0f;
    m_iUnk194 = 2;

    AModelManager *pManager = lbl_801958A0;
    {
        TString8 strModel("fx_portal_02");
        m_refUnk18C = pManager->CreateInstance(strModel);
    }
    m_refUnk18C->SetMatrix(TMatrix44::IDENTITY);
    m_refUnk18C->SetBlendModeAlpha();
    m_refUnk18C->SetVisible(1);
    m_refUnk18C->SetFXMaterialFlag(1);

    m_strActorName = "portal";
}

APropPortal::~APropPortal()
{
    if (m_refUnk18C) {
        AModelInstance *pModel = m_refUnk18C.Get();
        m_refUnk18C = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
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
            TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
            ref->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }
        if (m_refUnk18C.Get())
            m_refUnk18C->m_vScale.Set(fScale, fScale, fScale, 1.0f);
    }

    TPString8 strType;
    if (a_pProperties->GetString(strType, "Type")) {
        if (TStringManager::String8CompareNoCase("ghost", *(const TString8 *)strType) == 0) {
            m_iUnk174 = 1;
            {
                TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
                ref->BlendToState(1, 0.0f);
            }
            if (m_refUnk18C.Get())
                m_refUnk18C->SetVisible(0);
        } else if (TStringManager::String8CompareNoCase("reality", *(const TString8 *)strType) == 0) {
            m_iUnk174 = 0;
        }
    }

    m_pCollision->m_vHalfSize = vScale;
}

void APropPortal::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();

    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref->SetMatrix(GetTransform());
    }
    if (m_iUnk174 == 1) {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref->SetUVWrap(0, 1);
    } else {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref->SetUVWrap(0, 0);
    }
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref->SetBlendModeAlpha();
    }
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        ref->SetFXMaterialFlag(1);
    }
    if (m_refUnk18C.Get())
        m_refUnk18C->SetMatrix(GetTransform());
    SetVisible(1);
}

void APropPortal::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    m_fUnk170 += a_fDeltaTime;
    if (m_ucEntityBits & 0x10) {
        m_oUnk178.Update(a_fDeltaTime);
        if (m_iUnk174 == 1) {
            TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
            ref->SetFXMeshValues(m_oUnk178.GetUnk0(), 0, m_oUnk178.GetUnk4(), 1);
        } else {
            TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
            ref->SetFXMeshValues(m_oUnk178.GetUnk0(), 0, m_oUnk178.GetUnk4(), 0);
        }
        if (m_refUnk18C.Get()) {
            TMatrix44 m = GetTransform();
            m.RotateZ2(-m_fUnk170 * lbl_801984D0 * 0.25f);
            m_refUnk18C->SetMatrix(m);
        }
    }

    switch (m_iUnk194) {
    case 0:
        m_fUnk190 += a_fDeltaTime;
        if (m_fUnk190 >= 0.25f) {
            m_iUnk194 = 4;
            m_fUnk190 = 0.0f;
            return;
        }
        SetPortalScale(m_fUnk190 * 5.2f);
        return;
    case 4:
        m_fUnk190 += a_fDeltaTime;
        if (m_fUnk190 >= 0.1f)
            m_iUnk194 = 2;
        SetPortalScale(1.3f - m_fUnk190 * 2.9999995f);
        return;
    case 1:
        m_fUnk190 += a_fDeltaTime;
        if (m_fUnk190 >= 0.25f) {
            m_iUnk194 = 3;
            SetVisible(0);
            return;
        }
        SetPortalScale(1.3f - m_fUnk190 * 5.2f);
        return;
    case 5:
        m_fUnk190 += a_fDeltaTime;
        if (m_fUnk190 >= 0.1f) {
            m_iUnk194 = 1;
            m_fUnk190 = 0.0f;
            return;
        }
        SetPortalScale(m_fUnk190 * 2.9999995f + 1.0f);
        return;
    default:
        SetPortalScale(1.0f);
        return;
    }
}

void APropPortal::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    if (m_iUnk174 != 1 && m_refUnk18C.Get())
        m_refUnk18C->SetVisible(a_iUnk);
}

void APropPortal::SetPortalScale(TFLOAT a_fScale)
{
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelRef());
        SetModelUnk20(ref.Get(), a_fScale);
    }
    if (m_refUnk18C.Get())
        SetModelUnk20(m_refUnk18C.Get(), a_fScale);
}

TBOOL APropPortal::StartInstruction(TINT a_iUnk, void *a_pUnk)
{
    TUnk7F1337D8 *pMessage = (TUnk7F1337D8 *)a_pUnk;
    if (a_iUnk == 10) {
        if (TStringManager::String8CompareNoCase(pMessage->m_pUnk0C, "open") == 0) {
            Open();
            return TTRUE;
        }
        if (TStringManager::String8CompareNoCase(pMessage->m_pUnk0C, "close") == 0) {
            Close();
            return TTRUE;
        }
    }
    return ANTWorldEntityAnimated::StartInstruction(a_iUnk, a_pUnk);
}

void APropPortal::Open()
{
    m_iUnk194 = 0;
    m_fUnk190 = 0.0f;
    SetVisible(1);
}

void APropPortal::Close()
{
    m_iUnk194 = 5;
    m_fUnk190 = 0.0f;
}

TFLOAT APropPortal::UnkStripped()
{
    return -1.0f;
}
