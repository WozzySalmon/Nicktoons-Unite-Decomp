// Unit 0x7F024610-0x7F025A88: the playing animations of an animated object,
// AToshiAnimationRef (include/game/AToshiAnimationRef.h) and AToshiAnimationInterface
// (include/game/AToshiAnimationInterface.h), OpenBarnyard's AToshiAnimationRef and
// AToshiAnimationInterface. Then the pool the refs come from and
// T2DList<AToshiAnimationRef>'s template copies.
#include <new>
// The original's .rodata has TSkeleton.h's message, TRenderName.h's ""
// and TTextureFactory.h's two HAL names after "bad_alloc".
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"
#include "game/AToshiAnimationInterface.h"
#include "game/AToshiAnimationRef.h"
#include "game/AAnimationEvent.h"
#include "game/ANamedAnimation.h"
#include "game/ANamedAnimationSet.h"

extern "C" TFLOAT __ieee754_fmodf(TFLOAT a_fX, TFLOAT a_fY);

// A shared 0.0f in .sdata2.
extern const TFLOAT g_fEpsilon;

// The free refs: the interface takes its refs from here and puts them back.
T2DList<AToshiAnimationRef> g_oFreeAnimationRefs;

// Nothing in the game sets it: the interface's destructor clears it when it
// is the one it points to.
AToshiAnimationInterface *g_pAnimationInterface = TNULL;

void CreateRefPool();

void DestroyRefPool();

AToshiAnimationRef::AToshiAnimationRef()
{
    m_fWeight = -1.0f;
    m_pNamedAnimation = TNULL;
    m_pNextAnimation = TNULL;
    m_iStarted = 0;
    m_iBreakpoint = 0;
    m_iLoopEnding = 0;
    m_iEnded = 0;
    m_pSkeleton = TNULL;
}

// Functions the original linker left out (TSTRIPPED): only their
// constants (and texts) are left, where the original has them.
TSTRIPPED TFLOAT AToshiAnimationRef_UnkStripped()
{
    return -1.0f;
}

void AToshiAnimationRef::Create(ANamedAnimation *a_pAnimation, TSkeletonInstance *a_pSkeleton, TFLOAT a_fWeight)
{
    m_pNamedAnimation = a_pAnimation;
    m_fWeight = a_fWeight;
    m_iStarted = 0;
    m_iBreakpoint = 0;
    m_iLoopEnding = 0;
    m_iEnded = 0;
    m_pNextAnimation = TNULL;
    m_pSkeleton = a_pSkeleton;
}

TFLOAT AToshiAnimationRef::GetDuration()
{
    return m_pNamedAnimation->m_fDuration;
}

void AToshiAnimationRef::SetTime(TFLOAT a_fTime)
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iSequence);
    if (pAnimation)
        pAnimation->SetTime(a_fTime);
}

void AToshiAnimationRef::SetSpeed(TFLOAT a_fSpeed)
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iSequence);
    if (pAnimation)
        pAnimation->m_fSpeed = a_fSpeed;
}

TFLOAT AToshiAnimationRef::GetTime()
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iSequence);
    if (pAnimation)
        return pAnimation->m_fSeqTime;
    return 0.0f;
}

void AToshiAnimationRef::SetWeight(TFLOAT a_fWeight)
{
    m_fWeight = a_fWeight;
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iSequence);
    if (pAnimation)
        pAnimation->SetDestWeight(a_fWeight, 0.0f);
}

AToshiAnimationInterface::AToshiAnimationInterface(T2Allocator *a_pAllocator)
{
    m_fTime = 0.0f;
    m_iAllStatic = TTRUE;
    m_pNamedAnimationSet = TNULL;
    m_pSkeletonInstance = TNULL;
    m_iUnk20 = 0;
}

AToshiAnimationInterface::~AToshiAnimationInterface()
{
    if (this == g_pAnimationInterface)
        g_pAnimationInterface = TNULL;

    while (!m_llAnimRefs.IsEmpty())
        g_oFreeAnimationRefs.PushBack(m_llAnimRefs.PopBack());
    while (!m_llOverlayAnimRefs.IsEmpty())
        g_oFreeAnimationRefs.PushBack(m_llOverlayAnimRefs.PopBack());
    // m_pNamedAnimationSet's own destructor releases the set.
}

void AToshiAnimationInterface::Update(TFLOAT a_fDeltaTime, AAnimationEventList &a_rEvents)
{
    TFLOAT fOldTime = m_fTime;
    TBOOL bWasStarting = fOldTime == 0.0f;
    m_fTime = fOldTime + a_fDeltaTime;
    UpdateAnimations(m_llAnimRefs, a_fDeltaTime, a_rEvents);
    UpdateAnimations(m_llOverlayAnimRefs, a_fDeltaTime, a_rEvents);
    if (bWasStarting || m_fTime == 0.0f)
        m_iAllStatic = IsAllStatic();
}

AToshiAnimationRef *AToshiAnimationInterface::PlayAnim(const TPString8 &a_rName, TFLOAT a_fWeight)
{
    Unk7F0257F0();

    AToshiAnimationRef *pRef = FindAnimationRef(a_rName);
    if (pRef)
        return pRef;

    ANamedAnimation *pAnimation = TRef<ANamedAnimationSet>(m_pNamedAnimationSet)->GetAnimation(a_rName);
    if (pAnimation == TNULL)
        return TNULL;

    if (a_fWeight < 0.0f)
        a_fWeight = pAnimation->m_fWeight;

    if (pAnimation->m_iOverlay == 0) {
        TBOOL bPlaying = GetMainAnimation() != TNULL;
        if (bPlaying) {
            for (RefList::Iterator it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End(); it != itEnd; ++it) {
                AToshiAnimationRef *pPlaying = it;
                if (pPlaying->m_iEnded == 0) {
                    pPlaying->m_pNextAnimation = pAnimation;
                    pPlaying->m_fWeight = a_fWeight;
                    StopRef(pPlaying);
                }
            }
            return TNULL;
        }
        return CreateAnimationRef(pAnimation, a_fWeight);
    }

    return CreateOverlayAnimationRef(pAnimation, a_fWeight);
}

// A debug print of the animations: only its texts are left.
TSTRIPPED void AToshiAnimationInterface_PrintStripped(TFLOAT a_f)
{
    TUtil::Log("{");
    TUtil::Log("'");
    TUtil::Log("}");
    TUtil::Log(",");
    TUtil::Log("%.2f", a_f);
    TUtil::Log("(");
    TUtil::Log(")");
}

TSTRIPPED TFLOAT AToshiAnimationInterface_UnkStripped1(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

AToshiAnimationRef *AToshiAnimationInterface::FindRef(RefList &a_rList, const TPString8 &a_rName)
{
    for (RefList::Iterator it = a_rList.Begin(), itEnd = a_rList.End(); it != itEnd; ++it) {
        if (it->m_pNamedAnimation->m_oName == a_rName)
            return it;
    }
    return TNULL;
}

AToshiAnimationRef *AToshiAnimationInterface::GetMainAnimation()
{
    return m_llAnimRefs.IsEmpty() ? TNULL : m_llAnimRefs.Front();
}

TFLOAT AToshiAnimationInterface::GetRefTime(AToshiAnimationRef *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation)
        return pAnimation->m_fSeqTime;
    return 0.0f;
}

TSTRIPPED TFLOAT AToshiAnimationInterface_UnkStripped2(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TBOOL AToshiAnimationInterface::StopRef(AToshiAnimationRef *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation) {
        pAnimation->RemoveAnimation(pAnimation->m_fBlendOutSpeed);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AToshiAnimationInterface::SetRefSpeed(AToshiAnimationRef *a_pRef, TFLOAT a_fSpeed)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation) {
        pAnimation->m_fSpeed = a_fSpeed;
        return TTRUE;
    }
    return TFALSE;
}

void AToshiAnimationInterface::UpdateAnimations(RefList &a_rList, TFLOAT a_fDeltaTime, AAnimationEventList &a_rEvents)
{
    RefList::Iterator it = a_rList.Begin();
    while (it != a_rList.End()) {
        AToshiAnimationRef *pRef = it;
        TAnimation *pAnimation = GetAnimation(pRef);
        UpdateAnimation(a_fDeltaTime, pRef, pAnimation, a_rEvents);
        if (pAnimation == TNULL || pAnimation->m_eState == TAnimation::STATE_BLENDING_OUT ||
            IsAnimFinishing(pRef, a_fDeltaTime) ||
            (pRef->m_pNamedAnimation->m_fBlendOut == 0.0f &&
             pRef->GetTime() + a_fDeltaTime >= pRef->GetDuration())) {
            pRef->m_iEnded = TTRUE;
            SendEndEvent(a_fDeltaTime, pRef, a_rEvents);
            ANamedAnimation *pNext = pRef->m_pNextAnimation;
            if (pNext) {
                TFLOAT fWeight = pRef->m_fWeight;
                AToshiAnimationRef *pNew = g_oFreeAnimationRefs.PopBack();
                PlayAnimImpl(pNext, fWeight, pNew);
                a_rList.PushBack(pNew);
            }
            pRef->m_pSkeleton->UpdateState();
            ++it;
            pRef->Remove();
            g_oFreeAnimationRefs.PushBack(pRef);
        } else {
            ++it;
        }
    }
}

void AToshiAnimationInterface::UpdateAnimation(TFLOAT a_fDeltaTime, AToshiAnimationRef *a_pRef, TAnimation *a_pAnimation,
                                   AAnimationEventList &a_rEvents)
{
    ANamedAnimation *pNamed = a_pRef->m_pNamedAnimation;

    if (a_pRef->m_iStarted == 0) {
        a_rEvents.Push().Set(AAnimationEvent::STARTED, pNamed->m_iOverlay, pNamed->m_oName, 0.0f);
        a_pRef->m_iStarted = TTRUE;
    }

    if (a_pAnimation == TNULL)
        return;

    TINT iCurrent = a_pRef->m_iBreakpoint;
    TINT iNumBreakpoints = pNamed->m_oBreakpoints.Size();

    if (a_pRef->m_iLoopEnding == TTRUE) {
        // The animation wrapped around: the breakpoints after the old time.
        TFLOAT fTime = a_pAnimation->m_fSeqTime;
        for (; iCurrent < iNumBreakpoints; iCurrent++) {
            AAnimationBreakpoint *pBreakpoint = pNamed->m_oBreakpoints.At(iCurrent);
            TFLOAT fFromBreakpoint = pNamed->m_fDuration - pBreakpoint->m_fTime + fTime;
            a_rEvents.Push().SetBreakpoint(pBreakpoint, pNamed->m_iOverlay, pNamed->m_oName,
                                         TMath::Max(0.0f, fFromBreakpoint));
        }
        iCurrent = 0;
        a_pRef->m_iLoopEnding = TFALSE;
    }

    if (iCurrent < iNumBreakpoints) {
        TFLOAT fTime = a_pAnimation->m_fSeqTime;
        AAnimationBreakpoint *pBreakpoint = pNamed->m_oBreakpoints.At(iCurrent);
        TFLOAT fFromBreakpoint = fTime - pBreakpoint->m_fTime;
        if (fFromBreakpoint >= 0.0f) {
            do {
                iCurrent++;
                a_rEvents.Push().SetBreakpoint(pBreakpoint, pNamed->m_iOverlay, pNamed->m_oName, fFromBreakpoint);
                if (iCurrent >= iNumBreakpoints)
                    break;
                pBreakpoint = pNamed->m_oBreakpoints.At(iCurrent);
                fFromBreakpoint = fTime - pBreakpoint->m_fTime;
            } while (fFromBreakpoint >= 0.0f);
        }
        a_pRef->m_iBreakpoint = iCurrent;
    }

    if (pNamed->m_iLoop == TTRUE) {
        if (IsAnimLoopEnding(a_pRef, a_fDeltaTime) == TTRUE)
            a_pRef->m_iLoopEnding = TTRUE;
    }
}

void AToshiAnimationInterface::SendEndEvent(TFLOAT a_fDeltaTime, AToshiAnimationRef *a_pRef, AAnimationEventList &a_rEvents)
{
    m_fTime = 0.0f;
    ANamedAnimation *pNamed = a_pRef->m_pNamedAnimation;
    a_rEvents.Push().Set(AAnimationEvent::ENDED, pNamed->m_iOverlay, pNamed->m_oName, 0.0f);
}

void AToshiAnimationInterface::SetSkeletonInstance(TSkeletonInstance *a_pInstance)
{
    m_pSkeletonInstance = a_pInstance;
}

TAnimation *AToshiAnimationInterface::GetAnimation(AToshiAnimationRef *a_pRef)
{
    ANamedAnimation *pNamed = a_pRef->m_pNamedAnimation;
    if (pNamed)
        return m_pSkeletonInstance->GetAnimation(pNamed->m_iSequence);
    return TNULL;
}

TBOOL AToshiAnimationInterface::IsAnimFinishing(AToshiAnimationRef *a_pRef, TFLOAT a_fDeltaTime)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation == TNULL)
        return TTRUE;
    return pAnimation->IsFinishing(a_fDeltaTime);
}

TBOOL AToshiAnimationInterface::IsAnimLoopEnding(AToshiAnimationRef *a_pRef, TFLOAT a_fDeltaTime)
{
    TFLOAT fDuration = GetAnimDuration(a_pRef);
    TFLOAT fTime = GetRefTime(a_pRef);
    return __ieee754_fmodf(fTime / fDuration, 1.0f) * fDuration + a_fDeltaTime >= fDuration;
}

TAnimation *AToshiAnimationInterface::PlayAnimImpl(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight, AToshiAnimationRef *a_pRef)
{
    m_fTime = 0.0f;
    TFLOAT fBlendIn = a_pAnimation->m_fBlendIn;
    TFLOAT fBlendOut = a_pAnimation->m_fBlendOut;
    TAnimation *pAnimation;
    if (a_pAnimation->m_iLoop == 0)
        pAnimation = m_pSkeletonInstance->AddManagedAnimation(a_pAnimation->m_iSequence, a_fWeight, fBlendIn, fBlendOut);
    else
        pAnimation = m_pSkeletonInstance->AddAnimation(a_pAnimation->m_iSequence, a_fWeight, fBlendIn);
    pAnimation->m_fBlendOutSpeed = fBlendOut;
    pAnimation->m_fSpeed = a_pAnimation->m_fSpeed;
    if (a_pAnimation->m_fBlendIn < g_fEpsilon)
        pAnimation->SetWeight(1.0f);
    a_pRef->Create(a_pAnimation, m_pSkeletonInstance, a_fWeight);
    return pAnimation;
}

AToshiAnimationRef *AToshiAnimationInterface::CreateAnimationRef(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight)
{
    return CreateRef(m_llAnimRefs, a_pAnimation, a_fWeight);
}

AToshiAnimationRef *AToshiAnimationInterface::CreateOverlayAnimationRef(ANamedAnimation *a_pAnimation, TFLOAT a_fWeight)
{
    return CreateRef(m_llOverlayAnimRefs, a_pAnimation, a_fWeight);
}

AToshiAnimationRef *AToshiAnimationInterface::CreateRef(RefList &a_rList, ANamedAnimation *a_pAnimation, TFLOAT a_fWeight)
{
    if (FindAnimationRef(a_pAnimation->m_oName) == TNULL) {
        AToshiAnimationRef *pRef = g_oFreeAnimationRefs.PopBack();
        PlayAnimImpl(a_pAnimation, a_fWeight, pRef);
        a_rList.PushBack(pRef);
        return pRef;
    }
    return TNULL;
}

void AToshiAnimationInterface::KillAllAnimations(AAnimationEventList &a_rEvents)
{
    RefList::Iterator it, itEnd;

    for (it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End(); it != itEnd; ++it) {
        it->m_pSkeleton->UpdateState();
        it->GetTime();
        it->GetDuration();
        a_rEvents.Push().Set(AAnimationEvent::ENDED, 0, it->m_pNamedAnimation->m_oName, 0.0f);
    }
    for (it = m_llOverlayAnimRefs.Begin(), itEnd = m_llOverlayAnimRefs.End(); it != itEnd; ++it) {
        it->m_pSkeleton->UpdateState();
        it->GetTime();
        it->GetDuration();
        a_rEvents.Push().Set(AAnimationEvent::ENDED, 1, it->m_pNamedAnimation->m_oName, 0.0f);
    }

    while (!m_llAnimRefs.IsEmpty())
        g_oFreeAnimationRefs.PushBack(m_llAnimRefs.PopBack());
    while (!m_llOverlayAnimRefs.IsEmpty())
        g_oFreeAnimationRefs.PushBack(m_llOverlayAnimRefs.PopBack());

    m_pSkeletonInstance->RemoveAllAnimations(0.0f);
}

TBOOL AToshiAnimationInterface::IsAllStatic()
{
    RefList::Iterator it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End();
    for (; it != itEnd; ++it) {
        if (it->HasNamedAnimation() && it->m_pNamedAnimation->m_iStatic == 0)
            return TFALSE;
    }
    for (it = m_llOverlayAnimRefs.Begin(), itEnd = m_llOverlayAnimRefs.End(); it != itEnd; ++it) {
        if (it->HasNamedAnimation() && it->m_pNamedAnimation->m_iStatic == 0)
            return TFALSE;
    }
    return TTRUE;
}

TFLOAT AToshiAnimationInterface::GetAnimDuration(AToshiAnimationRef *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation)
        return pAnimation->GetSequencePtr()->m_fDuration;
    return -1.0f;
}

TSTRIPPED TFLOAT AToshiAnimationInterface_UnkStripped3(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TSTRIPPED TFLOAT AToshiAnimationInterface_UnkStripped6()
{
    return 0.0f;
}

TSTRIPPED TFLOAT AToshiAnimationInterface_UnkStripped5(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

AToshiAnimationRef *AToshiAnimationInterface::FindQueued(const TPString8 &a_rName)
{
    RefList *apLists[2] = { &m_llAnimRefs, &m_llOverlayAnimRefs };
    for (TINT i = 0; i <= 1; i++) {
        for (RefList::Iterator it = apLists[i]->Begin(), itEnd = apLists[i]->End(); it != itEnd; ++it) {
            AToshiAnimationRef *pRef = it;
            if (pRef->HasNamedAnimation()) {
                // The original compares a pooled string built from a null
                // pointer (its release is still there, not folded): the
                // animation's name accessor returns nothing in this build.
                if (TPString8(TNULL) == a_rName)
                    return pRef;
            }
        }
    }
    return TNULL;
}

void AToshiAnimationInterface::Unk7F0257F0()
{
    RefList::Iterator it;
    for (it = m_llAnimRefs.Begin(); it != m_llAnimRefs.End(); ++it) {
    }
}

// Fills the pool with 0x200 refs.
void CreateRefPool()
{
    for (TINT i = 0; i < 0x200; i++)
        g_oFreeAnimationRefs.PushBack(new AToshiAnimationRef);
}

void DestroyRefPool()
{
    g_oFreeAnimationRefs.DeleteAll();
}
