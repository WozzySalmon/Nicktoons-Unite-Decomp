// Unit 0x7F156B48-0x7F157324 (was game/Unk7F156B48.cpp): APropSwitch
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
    m_iUnk170 = 0;
    m_iUnk174 = 0;
    m_fUnk178 = 0.0f;
    m_fUnk17C = 0.0f;
    ANTWorldEntityAnimated::SetVisible(1);
}

APropSwitch::APropSwitch(const TPString8 &a_rName)
    : AWorldPropAnimated(a_rName)
{
    m_iUnk170 = 0;
    m_iUnk174 = 0;
    m_fUnk178 = 0.0f;
    m_fUnk17C = 0.0f;
    m_fUnk180 = 0.0f;
    m_fUnk184 = 0.0f;
    m_iUnk188 = 1;
    m_iUnk18C = 1;
    ANTWorldEntityAnimated::SetVisible(1);
}

APropSwitch::~APropSwitch() {}

void APropSwitch::ProcessParams(AEntityParams *a_pProperties)
{
    a_pProperties->Unk7F069C10(m_fUnk178, "Delay");
    a_pProperties->Unk7F069CC4(m_iUnk174, "TriggerOnce");
    a_pProperties->Unk7F069CC4(m_iUnk18C, "Activated");
    AWorldPropAnimated::ProcessParams(a_pProperties);

    m_pAnimD0->GetModelRef()->Unk7F05CA5C();
}

TBOOL APropSwitch::Unk7F08469C()
{
    TBOOL bResult = TFALSE;
    if ((m_iUnk170 == 0 || m_iUnk174 == 0) && m_fUnk180 <= 0.0f && m_iUnk18C)
        bResult = TTRUE;
    return bResult;
}

void APropSwitch::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnk18C = 1;
}

void APropSwitch::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_fUnk17C > 0.0f) {
        m_fUnk17C -= a_fDeltaTime;
        if (m_fUnk17C <= 0.0f) {
            m_iUnk170 = 1;
            TriggerAllTargets(this);
        }
    }
    if (m_fUnk180 > 0.0f)
        m_fUnk180 -= a_fDeltaTime;
    if (m_ucUnkB8 & 0x10)
        Unk7F156F48(a_fDeltaTime);
}

void APropSwitch::Unk7F156F48(TFLOAT a_fDeltaTime)
{
    if (!Unk7F1572C4())
        return;

    if (m_iUnk170 == 1) {
        m_pAnimD0->GetModelRef()->Unk7F05D9BC(0, 0.0f);
    } else if ((m_fUnk184 += a_fDeltaTime) > 1.2f) {
        if (m_iUnk188)
            m_pAnimD0->GetModelRef()->Unk7F05D9BC(0, 0.7f);
        else
            m_pAnimD0->GetModelRef()->Unk7F05D9BC(1, 0.7f);
        m_iUnk188 ^= 1;
        m_fUnk184 = 0.0f;
    }
}

void APropSwitch::PreRenderUpdate()
{
    AWorldPropAnimated::PreRenderUpdate();
}

void APropSwitch::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x71)
        Unk7F1571D0();
}

void APropSwitch::Unk7F1571D0()
{
    if (m_fUnk178 > 0.0f) {
        m_fUnk17C = m_fUnk178;
        m_fUnk180 = m_fUnk178;
        return;
    }
    m_iUnk170 = 1;
    TriggerAllTargets(this);
}
