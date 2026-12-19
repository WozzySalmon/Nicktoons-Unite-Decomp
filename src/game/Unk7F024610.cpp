// Unit 0x7F024610-0x7F025A88: the playing animations of an animated object,
// TUnk7F02496C (include/game/TUnk7F02496C.h) and TUnk7F0247A4
// (include/game/TUnk7F0247A4.h), OpenBarnyard's AToshiAnimationRef and
// AToshiAnimationInterface. Then the pool the refs come from and
// T2DList<TUnk7F02496C>'s template copies.
#include <new>
// The original's .rodata has TSkeleton.h's message, TRenderName.h's ""
// and TTextureFactory.h's two HAL names after "bad_alloc".
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"
#include "toshi/TSkeleton.h"
#include "game/TUnk7F0247A4.h"
#include "game/TUnk7F02496C.h"
#include "game/TUnk7F022DFC.h"
#include "game/TUnk7F022F6C.h"
#include "game/ANamedAnimationSet.h"

extern "C" TFLOAT fn_7F3117CC(TFLOAT a_fX, TFLOAT a_fY);

// A shared 0.0f in .sdata2.
extern const TFLOAT lbl_801984F0;

// The free refs: the interface takes its refs from here and puts them back.
T2DList<TUnk7F02496C> lbl_80196B68;

// Nothing in the game sets it: the interface's destructor clears it when it
// is the one it points to.
TUnk7F0247A4 *lbl_80195690 = TNULL;

void Unk7F025878() __asm__("fn_7F025878");

void Unk7F0258CC() __asm__("fn_7F0258CC");

TUnk7F02496C::TUnk7F02496C()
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
TSTRIPPED TFLOAT TUnk7F02496C_UnkStripped()
{
    return -1.0f;
}

void TUnk7F02496C::Unk7F02464C(TUnk7F022F6C *a_pAnimation, TSkeletonInstance *a_pSkeleton, TFLOAT a_fWeight)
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

TFLOAT TUnk7F02496C::Unk7F024674()
{
    return m_pNamedAnimation->m_fUnk28;
}

void TUnk7F02496C::Unk7F024680(TFLOAT a_fTime)
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iUnk8);
    if (pAnimation)
        pAnimation->SetTime(a_fTime);
}

void TUnk7F02496C::Unk7F0246C8(TFLOAT a_fSpeed)
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iUnk8);
    if (pAnimation)
        pAnimation->m_fSpeed = a_fSpeed;
}

TFLOAT TUnk7F02496C::Unk7F02470C()
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iUnk8);
    if (pAnimation)
        return pAnimation->m_fSeqTime;
    return 0.0f;
}

void TUnk7F02496C::Unk7F024750(TFLOAT a_fWeight)
{
    m_fWeight = a_fWeight;
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(m_pNamedAnimation->m_iUnk8);
    if (pAnimation)
        pAnimation->SetDestWeight(a_fWeight, 0.0f);
}

TUnk7F0247A4::TUnk7F0247A4(T2Allocator *a_pAllocator)
{
    m_fTime = 0.0f;
    m_iAllStatic = TTRUE;
    m_pNamedAnimationSet = TNULL;
    m_pSkeletonInstance = TNULL;
    m_iUnk20 = 0;
}

TUnk7F0247A4::~TUnk7F0247A4()
{
    if (this == lbl_80195690)
        lbl_80195690 = TNULL;

    while (!m_llAnimRefs.IsEmpty())
        lbl_80196B68.PushBack(m_llAnimRefs.PopBack());
    while (!m_llOverlayAnimRefs.IsEmpty())
        lbl_80196B68.PushBack(m_llOverlayAnimRefs.PopBack());
    // m_pNamedAnimationSet's own destructor releases the set.
}

void TUnk7F0247A4::Update(TFLOAT a_fDeltaTime, TUnk7F022DFCList &a_rEvents)
{
    TFLOAT fOldTime = m_fTime;
    TBOOL bWasStarting = fOldTime == 0.0f;
    m_fTime = fOldTime + a_fDeltaTime;
    UpdateAnimations(m_llAnimRefs, a_fDeltaTime, a_rEvents);
    UpdateAnimations(m_llOverlayAnimRefs, a_fDeltaTime, a_rEvents);
    if (bWasStarting || m_fTime == 0.0f)
        m_iAllStatic = IsAllStatic();
}

TUnk7F02496C *TUnk7F0247A4::PlayAnim(const TPString8 &a_rName, TFLOAT a_fWeight)
{
    Unk7F0257F0();

    TUnk7F02496C *pRef = FindAnimationRef(a_rName);
    if (pRef)
        return pRef;

    TUnk7F022F6C *pAnimation = TRef<ANamedAnimationSet>(m_pNamedAnimationSet)->Unk7F023ECC(a_rName);
    if (pAnimation == TNULL)
        return TNULL;

    if (!(a_fWeight >= 0.0f))
        a_fWeight = pAnimation->m_fUnk20;

    if (pAnimation->m_iUnkC == 0) {
        TBOOL bPlaying = Unk7F024BC8() != TNULL;
        if (bPlaying) {
            for (RefList::Iterator it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End(); it != itEnd; ++it) {
                TUnk7F02496C *pPlaying = it;
                if (pPlaying->m_iEnded == 0) {
                    pPlaying->m_pNextAnimation = pAnimation;
                    pPlaying->m_fWeight = a_fWeight;
                    Unk7F024C40(pPlaying);
                }
            }
            return TNULL;
        }
        return CreateAnimationRef(pAnimation, a_fWeight);
    }

    return CreateOverlayAnimationRef(pAnimation, a_fWeight);
}

// A debug print of the animations: only its texts are left.
TSTRIPPED void TUnk7F0247A4_PrintStripped(TFLOAT a_f)
{
    TUtil::Log("{");
    TUtil::Log("'");
    TUtil::Log("}");
    TUtil::Log(",");
    TUtil::Log("%.2f", a_f);
    TUtil::Log("(");
    TUtil::Log(")");
}

TSTRIPPED TFLOAT TUnk7F0247A4_UnkStripped1(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TUnk7F02496C *TUnk7F0247A4::Unk7F024B3C(RefList &a_rList, const TPString8 &a_rName)
{
    for (RefList::Iterator it = a_rList.Begin(), itEnd = a_rList.End(); it != itEnd; ++it) {
        if (it->m_pNamedAnimation->m_oName == a_rName)
            return it;
    }
    return TNULL;
}

TUnk7F02496C *TUnk7F0247A4::Unk7F024BC8()
{
    return m_llAnimRefs.IsEmpty() ? TNULL : m_llAnimRefs.Front();
}

TFLOAT TUnk7F0247A4::Unk7F024C08(TUnk7F02496C *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation)
        return pAnimation->m_fSeqTime;
    return 0.0f;
}

TSTRIPPED TFLOAT TUnk7F0247A4_UnkStripped2(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TBOOL TUnk7F0247A4::Unk7F024C40(TUnk7F02496C *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation) {
        pAnimation->RemoveAnimation(pAnimation->m_fBlendOutSpeed);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F0247A4::Unk7F024C7C(TUnk7F02496C *a_pRef, TFLOAT a_fSpeed)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation) {
        pAnimation->m_fSpeed = a_fSpeed;
        return TTRUE;
    }
    return TFALSE;
}

void TUnk7F0247A4::UpdateAnimations(RefList &a_rList, TFLOAT a_fDeltaTime, TUnk7F022DFCList &a_rEvents)
{
    RefList::Iterator it = a_rList.Begin();
    while (it != a_rList.End()) {
        TUnk7F02496C *pRef = it;
        TAnimation *pAnimation = GetAnimation(pRef);
        UpdateAnimation(a_fDeltaTime, pRef, pAnimation, a_rEvents);
        if (pAnimation == TNULL || pAnimation->m_eState == TAnimation::STATE_BLENDING_OUT ||
            IsAnimFinishing(pRef, a_fDeltaTime) ||
            (pRef->m_pNamedAnimation->m_fUnk18 == 0.0f &&
             !(pRef->Unk7F02470C() + a_fDeltaTime < pRef->Unk7F024674()))) {
            pRef->m_iEnded = TTRUE;
            Unk7F02504C(a_fDeltaTime, pRef, a_rEvents);
            TUnk7F022F6C *pNext = pRef->m_pNextAnimation;
            if (pNext) {
                TFLOAT fWeight = pRef->m_fWeight;
                TUnk7F02496C *pNew = lbl_80196B68.PopBack();
                PlayAnimImpl(pNext, fWeight, pNew);
                a_rList.PushBack(pNew);
            }
            pRef->m_pSkeleton->UpdateState();
            ++it;
            pRef->Remove();
            lbl_80196B68.PushBack(pRef);
        } else {
            ++it;
        }
    }
}

void TUnk7F0247A4::UpdateAnimation(TFLOAT a_fDeltaTime, TUnk7F02496C *a_pRef, TAnimation *a_pAnimation,
                                   TUnk7F022DFCList &a_rEvents)
{
    TUnk7F022F6C *pNamed = a_pRef->m_pNamedAnimation;

    if (a_pRef->m_iStarted == 0) {
        a_rEvents.Push().Unk7F022E28(0, pNamed->m_iUnkC, pNamed->m_oName, 0.0f);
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
            TFLOAT fFromBreakpoint = pNamed->m_fUnk28 - pBreakpoint->m_fTime + fTime;
            a_rEvents.Push().Unk7F022EC8((TINT)pBreakpoint, pNamed->m_iUnkC, pNamed->m_oName,
                                         TMath::Max(0.0f, fFromBreakpoint));
        }
        iCurrent = 0;
        a_pRef->m_iLoopEnding = TFALSE;
    }

    if (iCurrent < iNumBreakpoints) {
        TFLOAT fTime = a_pAnimation->m_fSeqTime;
        AAnimationBreakpoint *pBreakpoint = pNamed->m_oBreakpoints.At(iCurrent);
        TFLOAT fFromBreakpoint = fTime - pBreakpoint->m_fTime;
        if (!(fFromBreakpoint < 0.0f)) {
            do {
                iCurrent++;
                a_rEvents.Push().Unk7F022EC8((TINT)pBreakpoint, pNamed->m_iUnkC, pNamed->m_oName, fFromBreakpoint);
                if (iCurrent >= iNumBreakpoints)
                    break;
                pBreakpoint = pNamed->m_oBreakpoints.At(iCurrent);
                fFromBreakpoint = fTime - pBreakpoint->m_fTime;
            } while (fFromBreakpoint >= 0.0f);
        }
        a_pRef->m_iBreakpoint = iCurrent;
    }

    if (pNamed->m_iUnk14 == TTRUE) {
        if (IsAnimLoopEnding(a_pRef, a_fDeltaTime) == TTRUE)
            a_pRef->m_iLoopEnding = TTRUE;
    }
}

void TUnk7F0247A4::Unk7F02504C(TFLOAT a_fDeltaTime, TUnk7F02496C *a_pRef, TUnk7F022DFCList &a_rEvents)
{
    m_fTime = 0.0f;
    TUnk7F022F6C *pNamed = a_pRef->m_pNamedAnimation;
    a_rEvents.Push().Unk7F022E28(1, pNamed->m_iUnkC, pNamed->m_oName, 0.0f);
}

void TUnk7F0247A4::SetSkeletonInstance(TSkeletonInstance *a_pInstance)
{
    m_pSkeletonInstance = a_pInstance;
}

TAnimation *TUnk7F0247A4::GetAnimation(TUnk7F02496C *a_pRef)
{
    TUnk7F022F6C *pNamed = a_pRef->m_pNamedAnimation;
    if (pNamed)
        return m_pSkeletonInstance->GetAnimation(pNamed->m_iUnk8);
    return TNULL;
}

TBOOL TUnk7F0247A4::IsAnimFinishing(TUnk7F02496C *a_pRef, TFLOAT a_fDeltaTime)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation == TNULL)
        return TTRUE;
    return pAnimation->IsFinishing(a_fDeltaTime);
}

TBOOL TUnk7F0247A4::IsAnimLoopEnding(TUnk7F02496C *a_pRef, TFLOAT a_fDeltaTime)
{
    TFLOAT fDuration = GetAnimDuration(a_pRef);
    TFLOAT fTime = Unk7F024C08(a_pRef);
    return fn_7F3117CC(fTime / fDuration, 1.0f) * fDuration + a_fDeltaTime >= fDuration;
}

TAnimation *TUnk7F0247A4::PlayAnimImpl(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight, TUnk7F02496C *a_pRef)
{
    m_fTime = 0.0f;
    TFLOAT fBlendIn = a_pAnimation->m_fUnk1C;
    TFLOAT fBlendOut = a_pAnimation->m_fUnk18;
    TAnimation *pAnimation;
    if (a_pAnimation->m_iUnk14 == 0)
        pAnimation = m_pSkeletonInstance->AddManagedAnimation(a_pAnimation->m_iUnk8, a_fWeight, fBlendIn, fBlendOut);
    else
        pAnimation = m_pSkeletonInstance->AddAnimation(a_pAnimation->m_iUnk8, a_fWeight, fBlendIn);
    pAnimation->m_fBlendOutSpeed = fBlendOut;
    pAnimation->m_fSpeed = a_pAnimation->m_fUnk24;
    if (!(a_pAnimation->m_fUnk1C >= lbl_801984F0))
        pAnimation->SetWeight(1.0f);
    a_pRef->Unk7F02464C(a_pAnimation, m_pSkeletonInstance, a_fWeight);
    return pAnimation;
}

TUnk7F02496C *TUnk7F0247A4::CreateAnimationRef(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight)
{
    return CreateRef(m_llAnimRefs, a_pAnimation, a_fWeight);
}

TUnk7F02496C *TUnk7F0247A4::CreateOverlayAnimationRef(TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight)
{
    return CreateRef(m_llOverlayAnimRefs, a_pAnimation, a_fWeight);
}

TUnk7F02496C *TUnk7F0247A4::CreateRef(RefList &a_rList, TUnk7F022F6C *a_pAnimation, TFLOAT a_fWeight)
{
    if (FindAnimationRef(a_pAnimation->m_oName) == TNULL) {
        TUnk7F02496C *pRef = lbl_80196B68.PopBack();
        PlayAnimImpl(a_pAnimation, a_fWeight, pRef);
        a_rList.PushBack(pRef);
        return pRef;
    }
    return TNULL;
}

void TUnk7F0247A4::KillAllAnimations(TUnk7F022DFCList &a_rEvents)
{
    RefList::Iterator it, itEnd;

    for (it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End(); it != itEnd; ++it) {
        it->m_pSkeleton->UpdateState();
        it->Unk7F02470C();
        it->Unk7F024674();
        a_rEvents.Push().Unk7F022E28(1, 0, it->m_pNamedAnimation->m_oName, 0.0f);
    }
    for (it = m_llOverlayAnimRefs.Begin(), itEnd = m_llOverlayAnimRefs.End(); it != itEnd; ++it) {
        it->m_pSkeleton->UpdateState();
        it->Unk7F02470C();
        it->Unk7F024674();
        a_rEvents.Push().Unk7F022E28(1, 1, it->m_pNamedAnimation->m_oName, 0.0f);
    }

    while (!m_llAnimRefs.IsEmpty())
        lbl_80196B68.PushBack(m_llAnimRefs.PopBack());
    while (!m_llOverlayAnimRefs.IsEmpty())
        lbl_80196B68.PushBack(m_llOverlayAnimRefs.PopBack());

    m_pSkeletonInstance->RemoveAllAnimations(0.0f);
}

TBOOL TUnk7F0247A4::IsAllStatic()
{
    RefList::Iterator it = m_llAnimRefs.Begin(), itEnd = m_llAnimRefs.End();
    for (; it != itEnd; ++it) {
        if (it->HasNamedAnimation() && it->m_pNamedAnimation->m_iUnk10 == 0)
            return TFALSE;
    }
    for (it = m_llOverlayAnimRefs.Begin(), itEnd = m_llOverlayAnimRefs.End(); it != itEnd; ++it) {
        if (it->HasNamedAnimation() && it->m_pNamedAnimation->m_iUnk10 == 0)
            return TFALSE;
    }
    return TTRUE;
}

TFLOAT TUnk7F0247A4::GetAnimDuration(TUnk7F02496C *a_pRef)
{
    TAnimation *pAnimation = GetAnimation(a_pRef);
    if (pAnimation)
        return pAnimation->GetSequencePtr()->m_fDuration;
    return -1.0f;
}

TSTRIPPED TFLOAT TUnk7F0247A4_UnkStripped3(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TSTRIPPED TFLOAT TUnk7F0247A4_UnkStripped6()
{
    return 0.0f;
}

TSTRIPPED TFLOAT TUnk7F0247A4_UnkStripped5(TINT a_i)
{
    return a_i ? 1.0f : 0.0f;
}

TUnk7F02496C *TUnk7F0247A4::Unk7F0256D4(const TPString8 &a_rName)
{
    RefList *apLists[2] = { &m_llAnimRefs, &m_llOverlayAnimRefs };
    for (TINT i = 0; i <= 1; i++) {
        for (RefList::Iterator it = apLists[i]->Begin(), itEnd = apLists[i]->End(); it != itEnd; ++it) {
            TUnk7F02496C *pRef = it;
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

void TUnk7F0247A4::Unk7F0257F0()
{
    RefList::Iterator it;
    for (it = m_llAnimRefs.Begin(); it != m_llAnimRefs.End(); ++it) {
    }
}

// Fills the pool with 0x200 refs.
void Unk7F025878()
{
    for (TINT i = 0; i < 0x200; i++)
        lbl_80196B68.PushBack(new TUnk7F02496C);
}

void Unk7F0258CC()
{
    lbl_80196B68.DeleteAll();
}
