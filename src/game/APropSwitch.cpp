// Unit 0x7F156B48-0x7F157324 (was game/APropSwitch.cpp): APropSwitch
// (include/game/APropSwitch.h).

#include <new>
// The original's .rodata has this header's unused "[ERROR]" message after
// "bad_alloc", before the float constants and the vtables.
#include "toshi/TRenderName.h"
#include "game/AAnimatableObject.h"
#include "game/APropSwitch.h"
#include "game/AEntityParams.h"
#include "toshi/TRef.h"

TDEFINE_CLASS(APropSwitch, AWorldPropAnimated, 0x10000, 16);

APropSwitch::APropSwitch()
{
    m_iSwitched = 0;
    m_iTriggerOnce = 0;
    m_fDelay = 0.0f;
    m_fDelayLeft = 0.0f;
    ANTWorldEntityAnimated::SetVisible(1);
}

APropSwitch::APropSwitch(const TPString8 &a_rName)
    : AWorldPropAnimated(a_rName)
{
    m_iSwitched = 0;
    m_iTriggerOnce = 0;
    m_fDelay = 0.0f;
    m_fDelayLeft = 0.0f;
    m_fUseDelay = 0.0f;
    m_fBlinkTime = 0.0f;
    m_iBlinkOn = 1;
    m_iActivated = 1;
    ANTWorldEntityAnimated::SetVisible(1);
}

APropSwitch::~APropSwitch() {}

void APropSwitch::ProcessParams(AEntityParams *a_pProperties)
{
    a_pProperties->GetFloat(m_fDelay, "Delay");
    a_pProperties->GetIntAsBool(m_iTriggerOnce, "TriggerOnce");
    a_pProperties->GetIntAsBool(m_iActivated, "Activated");
    AWorldPropAnimated::ProcessParams(a_pProperties);

    m_pAnimatable->GetModelRef()->SetUVMode1();
}

TBOOL APropSwitch::CanInteract()
{
    TBOOL bResult = TFALSE;
    if ((m_iSwitched == 0 || m_iTriggerOnce == 0) && m_fUseDelay <= 0.0f && m_iActivated)
        bResult = TTRUE;
    return bResult;
}

void APropSwitch::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    m_iActivated = 1;
}

void APropSwitch::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_fDelayLeft > 0.0f) {
        m_fDelayLeft -= a_fDeltaTime;
        if (m_fDelayLeft <= 0.0f) {
            m_iSwitched = 1;
            TriggerAllTargets(this);
        }
    }
    if (m_fUseDelay > 0.0f)
        m_fUseDelay -= a_fDeltaTime;
    if (m_ucEntityBits & 0x10)
        UpdateGlow(a_fDeltaTime);
}

void APropSwitch::UpdateGlow(TFLOAT a_fDeltaTime)
{
    if (!HasGlow())
        return;

    if (m_iSwitched == 1) {
        m_pAnimatable->GetModelRef()->BlendToState(0, 0.0f);
    } else if ((m_fBlinkTime += a_fDeltaTime) > 1.2f) {
        if (m_iBlinkOn)
            m_pAnimatable->GetModelRef()->BlendToState(0, 0.7f);
        else
            m_pAnimatable->GetModelRef()->BlendToState(1, 0.7f);
        m_iBlinkOn ^= 1;
        m_fBlinkTime = 0.0f;
    }
}

void APropSwitch::PreRenderUpdate()
{
    AWorldPropAnimated::PreRenderUpdate();
}

void APropSwitch::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
{
    if (a_iMessage == 0x71)
        Press();
}

void APropSwitch::Press()
{
    if (m_fDelay > 0.0f) {
        m_fDelayLeft = m_fDelay;
        m_fUseDelay = m_fDelay;
        return;
    }
    m_iSwitched = 1;
    TriggerAllTargets(this);
}
