// Unit 0x7F022F6C-0x7F0238EC: the named animation (include/game/ANamedAnimation.h),
// OpenBarnyard's ANamedAnimation: names, play settings and the breakpoints
// sorted by time.

#include <new>
#include "game/ANamedAnimation.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"

// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strName __asm__("g_strName");
extern TPString8 g_strExportedName __asm__("g_strExportedName");
extern TPString8 g_strLoop __asm__("g_strLoop");
extern TPString8 g_strDefaultBlendInTime __asm__("g_strDefaultBlendInTime");
extern TPString8 g_strDefaultBlendOutTime __asm__("g_strDefaultBlendOutTime");
extern TPString8 g_strDefaultWeight __asm__("g_strDefaultWeight");
extern TPString8 g_strDefaultSpeed __asm__("g_strDefaultSpeed");
extern TPString8 g_strSpeed __asm__("g_strSpeed");
extern TPString8 g_strStatic __asm__("g_strStatic");
extern TPString8 g_strDefaultFinishType __asm__("g_strDefaultFinishType");
extern TPString8 g_strBreakpoint __asm__("g_strBreakpoint");
extern TPString8 g_strNull __asm__("g_strNull");

// The skeleton's number for a sequence name: a short, as the sequence number
// is stored.
static inline TINT16 GetSequenceId(TSkeleton *a_pSkeleton, const TCHAR *a_szName)
{
    return a_pSkeleton->GetSequenceID(a_szName, 0);
}

ANamedAnimation::ANamedAnimation(T2Allocator *a_pAllocator)
    : m_iSequence(-1), m_iOverlay(0), m_iStatic(0), m_iLoop(1), m_fBlendOut(0.3f), m_fBlendIn(0.3f), m_fWeight(1.0f),
      m_fSpeed(1.0f), m_pAllocator(a_pAllocator), m_oBreakpoints(a_pAllocator, 2, 2)
{
    m_iOwnedBySet = 0;
}

ANamedAnimation::~ANamedAnimation()
{
    TINT iCount = m_oBreakpoints.Size();
    for (TINT i = 0; i < iCount; i++)
        delete m_oBreakpoints.At(i);
    m_oBreakpoints.Clear();
}

TBOOL ANamedAnimation::CreateNull()
{
    m_oName = g_strNull;
    m_oExportedName = g_strNull;
    m_iLoop = 0;
    m_iSequence = -1;
    m_fBlendIn = 0.3f;
    m_fBlendOut = 0.3f;
    m_fWeight = 1.0f;
    m_fSpeed = 1.0f;
    return TTRUE;
}

TBOOL ANamedAnimation::Create(TPString8 *a_pString, TSkeletonView *a_pObj, const ANamedAnimationSettings &a_rVec)
{
    TSkeleton *pSkeleton = (TSkeleton *)a_pObj;
    m_oName = *a_pString;
    m_oExportedName = *a_pString;
    m_iLoop = a_rVec.m_iUnk10;
    m_fBlendIn = a_rVec.m_oVec.x;
    m_fBlendOut = a_rVec.m_oVec.y;
    m_fWeight = a_rVec.m_oVec.z;
    m_fSpeed = a_rVec.m_oVec.w;
    m_iSequence = GetSequenceId(pSkeleton, m_oExportedName.GetString());
    if (m_iSequence == -1)
        return TFALSE;
    m_fDuration = pSkeleton->m_ppSequences[m_iSequence]->m_fDuration;
    return TTRUE;
}

TBOOL ANamedAnimation::CreateFromProperties(const PProperties *a_pProperties, TSkeleton *a_pSkeleton)
{
    a_pProperties->GetRequiredPropertyValue(m_oName, g_strName);
    a_pProperties->GetRequiredPropertyValue(m_oExportedName, g_strExportedName);
    m_iLoop = 0;
    a_pProperties->GetOptionalPropertyBool(m_iLoop, g_strLoop);
    m_iSequence = GetSequenceId(a_pSkeleton, m_oExportedName.GetString());
    if (m_iSequence == -1)
        return TFALSE;

    m_iOverlay = a_pSkeleton->m_ppSequences[m_iSequence]->IsOverlay();
    m_fDuration = a_pSkeleton->m_ppSequences[m_iSequence]->m_fDuration;
    m_fBlendIn = 0.3f;
    m_fBlendOut = 0.3f;
    m_fWeight = 1.0f;
    a_pProperties->GetOptionalPropertyValue(m_fBlendIn, g_strDefaultBlendInTime);
    a_pProperties->GetOptionalPropertyValue(m_fBlendOut, g_strDefaultBlendOutTime);
    a_pProperties->GetOptionalPropertyValue(m_fWeight, g_strDefaultWeight);
    a_pProperties->GetOptionalPropertyValue(m_fSpeed, g_strDefaultSpeed);
    a_pProperties->GetOptionalPropertyValue(m_fSpeed, g_strSpeed);
    a_pProperties->GetOptionalPropertyBool(m_iStatic, g_strStatic);

    TPString8 strFinishType;
    a_pProperties->GetOptionalPropertyValue(strFinishType, g_strDefaultFinishType);

    void *pIt = *(void **)((const TUINT8 *)a_pProperties + 0xC);
    TINT iCount = 0;
    while (a_pProperties->GetNextProperties(g_strBreakpoint, &pIt))
        iCount++;
    ReserveBreakpoints(iCount);

    pIt = *(void **)((const TUINT8 *)a_pProperties + 0xC);
    PProperties *pBreakpoint;
    while ((pBreakpoint = a_pProperties->GetNextProperties(g_strBreakpoint, &pIt)) != TNULL)
        AddBreakpoint(AAnimationBreakpoint::CreateFromProperties(pBreakpoint, TTRUE), a_pSkeleton);
    return TTRUE;
}

void ANamedAnimation::ReserveBreakpoints(TINT a_iCount)
{
    m_oBreakpoints.Reserve(a_iCount);
}

void ANamedAnimation::GrowBreakpoints()
{
    m_oBreakpoints.Grow(2);
}

void ANamedAnimation::AddBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnused)
{
    if (m_oBreakpoints.Size() == m_oBreakpoints.Capacity())
        GrowBreakpoints();
    m_oBreakpoints.Push(a_pBreakpoint);
}

ANamedAnimationSettings::ANamedAnimationSettings()
{
    m_oVec.x = 0.3f;
    m_oVec.y = 0.3f;
    m_oVec.z = 1.0f;
    m_oVec.w = 1.0f;
    m_iUnk10 = 0;
}

void ANamedAnimation::ListBreakpoints()
{
    for (TINT i = 0; i < m_oBreakpoints.Size(); i++) {
        // The sound breakpoint's sound number is at 0x8.
        AAnimationBreakpoint *pBreakpoint = m_oBreakpoints.At(i);
        TUtil::Log("\tanim=[%s] snd=[%d] time=[%.2f]\n", m_oExportedName.GetString(),
                   *(TINT *)((TUINT8 *)pBreakpoint + 8), pBreakpoint->m_fTime);
    }
}

ANamedAnimationSettings g_oDefaultAnimationSettings;
