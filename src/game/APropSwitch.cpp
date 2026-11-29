// Unit 0x7F156B48-0x7F157324 (was game/Unk7F156B48.cpp): APropSwitch
// (include/game/APropSwitch.h).

#include <new>
// The original's .rodata has this header's unused "[ERROR]" message after
// "bad_alloc", before the float constants and the vtables.
#include "toshi/TRenderName.h"
#include "game/AAnimatableObject.h"
#include "game/APropSwitch.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TRef.h"

TDEFINE_CLASS(APropSwitch, AWorldPropAnimated, 0x10000, 16);

APropSwitch::APropSwitch()
{
    m_iUnk170 = 0;
    m_iUnk174 = 0;
    m_fUnk178 = 0.0f;
    m_fUnk17C = 0.0f;
    ANTWorldEntityAnimated::Unk7F08461C(1);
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
    ANTWorldEntityAnimated::Unk7F08461C(1);
}

APropSwitch::~APropSwitch() {}

void APropSwitch::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    a_pProperties->Unk7F069C10(m_fUnk178, "Delay");
    a_pProperties->Unk7F069CC4(m_iUnk174, "TriggerOnce");
    a_pProperties->Unk7F069CC4(m_iUnk18C, "Activated");
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
    oModel->Unk7F05CA5C();
}

TBOOL APropSwitch::Unk7F08469C()
{
    TBOOL bResult = TFALSE;
    if ((m_iUnk170 == 0 || m_iUnk174 == 0) && !(m_fUnk180 > 0.0f) && m_iUnk18C)
        bResult = TTRUE;
    return bResult;
}

void APropSwitch::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnk18C = 1;
}

void APropSwitch::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (!(m_fUnk17C <= 0.0f)) {
        m_fUnk17C -= a_fDeltaTime;
        if (!(m_fUnk17C > 0.0f)) {
            m_iUnk170 = 1;
            Unk7F13F230(this);
        }
    }
    if (!(m_fUnk180 <= 0.0f))
        m_fUnk180 -= a_fDeltaTime;
    if (m_ucUnkB8 & 0x10)
        Unk7F156F48(a_fDeltaTime);
}

void APropSwitch::Unk7F156F48(TFLOAT a_fDeltaTime)
{
    if (!Unk7F1572C4())
        return;

    if (m_iUnk170 == 1) {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        oModel->Unk7F05D9BC(0, 0.0f);
    } else {
        if (!((m_fUnk184 += a_fDeltaTime) <= 1.2f)) {
            TRef<AModelInstance> oModel;
            TINT iState;
            if (m_iUnk188) {
                oModel = m_pAnimD0->GetModelInstance();
                iState = 0;
            } else {
                oModel = m_pAnimD0->GetModelInstance();
                iState = 1;
            }
            oModel->Unk7F05D9BC(iState, 0.7f);
            m_fUnk184 = 0.0f;
            m_iUnk188 ^= 1;
        }
    }
}

void APropSwitch::Unk7F083C50()
{
    AWorldPropAnimated::Unk7F083C50();
}

void APropSwitch::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x71)
        Unk7F1571D0();
}

void APropSwitch::Unk7F1571D0()
{
    if (!(m_fUnk178 <= 0.0f)) {
        m_fUnk17C = m_fUnk178;
        m_fUnk180 = m_fUnk178;
        return;
    }
    m_iUnk170 = 1;
    Unk7F13F230(this);
}
