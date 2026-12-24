// Unit 0x7F022AB0-0x7F022DFC: AAnimationBreakpoint, the base class of the
// animation breakpoints. Its .rodata starts with the "bad_alloc" at
// 0x800479C8.

#include <new>
#include "game/AAnimationBreakpoint.h"

// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strType __asm__("lbl_80196DD8");
extern TPString8 g_strTime __asm__("lbl_80196DCC");

TDEFINE_CLASS_NORUNTIME(AAnimationBreakpoint, TObject, 0x10000, 1);

AAnimationBreakpoint::AAnimationBreakpoint()
{
    m_fTime = 0.0f;
}

AAnimationBreakpoint *AAnimationBreakpoint::CreateFromProperties(const PProperties *a_pProperties, TBOOL a_bTimed)
{
    TPString8 oType;
    a_pProperties->GetRequiredPropertyValue(oType, g_strType);
    AAnimationBreakpoint *pBreakpoint = CreateBreakpoint(oType, a_bTimed);
    pBreakpoint->Create(a_pProperties);
    return pBreakpoint;
}

AAnimationBreakpoint *AAnimationBreakpoint::CreateBreakpoint(const TPString8 &a_rcType, TBOOL a_bTimed)
{
    TString8 oName;
    oName.Format("AAnimationBreakpoint%s", a_rcType.GetString8().m_pBuffer);
    TString8 *pName = &oName;
    const TClass *pClass = TClass::Find(pName->m_pBuffer, &ms_oClass);
    if (pClass == TNULL)
        return TNULL;
    AAnimationBreakpoint *pBreakpoint = (AAnimationBreakpoint *)pClass->CreateObject();
    if (a_bTimed == TFALSE)
        pBreakpoint->m_fTime = -1.0f;
    return pBreakpoint;
}

TBOOL AAnimationBreakpoint::Create(const PProperties *a_pProperties)
{
    if (m_fTime != -1.0f)
        a_pProperties->GetRequiredPropertyValue(m_fTime, g_strTime);
    return TTRUE;
}

TBOOL AAnimationBreakpoint::SetTime(TFLOAT a_fTime)
{
    if (m_fTime != -1.0f)
        m_fTime = a_fTime;
    return TTRUE;
}
