// Unit 0x7F0204C4-0x7F02132C (was game/AAnimatableObject.cpp): AAnimatableObject
// (include/game/AAnimatableObject.h), as in OpenBarnyard's
// Animation/AAnimatableObject.cpp.
#include <new>
// TRenderName.h's "" and "[ERROR] ..." follow "bad_alloc" in the original.
#include "toshi/TRenderName.h"
#define AANIMATABLEOBJECT_CPP
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpoint.h"
#include "game/AAnimatableObjectType.h"
#include "game/ANamedAnimation.h"
#include "game/AModelManager.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TModel.h"
#include "game/AAnimationEvent.h"

// The model manager (AApplication+0x40).

TDEFINE_CLASS_NORUNTIME(AAnimatableObject, TObject, 0x10000, 1);

AAnimatableObject::AAnimatableObject()
    : m_iUnk10(0), m_pType(TNULL), m_bCreated(TFALSE), m_oEventEmitter(this)
{
}

// Holds the model instance while it is given back to its manager. The class
// and its name are guesses: the destructor matches when the pointer starts out
// empty in an object and is then set; a plain pointer variable gives one
// instruction less.
class AModelInstancePtr {
public:
    // DEADSTORE: nothing reads this TNULL. A guess: only the match shows it.
    AModelInstancePtr() : m_pInstance(TNULL) {}

    void operator=(AModelInstance *a_pInstance) { m_pInstance = a_pInstance; }
    operator AModelInstance *() const { return m_pInstance; }

    AModelInstance *m_pInstance; // 0x0
};

AAnimatableObject::~AAnimatableObject()
{
    if (m_refModelInstance) {
        AModelInstancePtr pInstance;
        pInstance = m_refModelInstance;
        m_refModelInstance = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pInstance);
    }
}

// The event list is a member of something: its destructor gets `this` through
// a register, not as r1 + 8 (docs/prodg/regs_loads_stores.md). What else the
// type is isn't known.
struct TUnk7F0206E8Events {
    AAnimationEventList m_oList;
};

TBOOL AAnimatableObject::Update(TFLOAT a_fDeltaTime)
{
    if (m_bCreated == TTRUE) {
        TUnk7F0206E8Events oEvents;
        m_oAnimations.Update(a_fDeltaTime, oEvents.m_oList);
        UpdateAnimControllers(a_fDeltaTime);
        AAnimationEventList *pEvents = &oEvents.m_oList;
        AAnimationEvent *pEvent = pEvents->m_aEvents;
        TINT iNumEvents = pEvents->Size();
        if (iNumEvents > 0) {
            for (TINT i = 0; i < iNumEvents; i++) {
                if (pEvent[i].m_iKind == AAnimationEvent::BREAKPOINT)
                    pEvent[i].m_pBreakpoint->Execute(this, pEvent[i].m_fTime);
            }
            m_oEventEmitter.Throw(pEvents);
        }
    }
    return TTRUE;
}

void AAnimatableObject::UpdateAnimControllers(TFLOAT a_fDeltaTime)
{
}

TBOOL AAnimatableObject::CreateFromModel(const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk)
{
    m_iUnk10 = a_iUnk10;
    m_pType = TNULL;
    AModelManager *pManager = AModelManager::ms_pSingleton;
    m_refModelInstance = pManager->CreateInstance(TString8(a_szName));
    if (m_refModelInstance) {
        TModelSceneObject *pSceneObject = m_refModelInstance->m_pSceneObject;
        pSceneObject->EnableOpacity();
        pSceneObject->m_fOpacity = 1.0f;
        m_bCreated = TTRUE;
        m_oAnimations.SetSkeletonInstance(m_refModelInstance->m_pSceneObject->m_pModelInstance->m_pSkeletonInstance);
        m_refAnimationSet = new ANamedAnimationSet(&g_oGlobalAllocator);
        ANamedAnimationSet *pSet = m_refAnimationSet;
        pSet->m_strName = TPString8::Create(TStringPools::GetTPString8Pool(), "default", TNULL);
        m_oAnimations.m_pNamedAnimationSet = m_refAnimationSet;
    }
    return m_bCreated;
}

TBOOL AAnimatableObject::CreateFromType(AAnimatableObjectType *a_pType, TINT a_iUnk10, TINT a_iUnk)
{
    m_iUnk10 = a_iUnk10;
    m_pType = a_pType;
    m_refModelInstance = AModelManager::ms_pSingleton->CreateInstanceOf((AModel *)a_pType->m_pModel);
    if (m_refModelInstance) {
        TModelSceneObject *pSceneObject = m_refModelInstance->m_pSceneObject;
        pSceneObject->EnableOpacity();
        pSceneObject->m_fOpacity = 1.0f;
        m_bCreated = TTRUE;
        m_oAnimations.SetSkeletonInstance(m_refModelInstance->m_pSceneObject->m_pModelInstance->m_pSkeletonInstance);
        m_oAnimations.m_pNamedAnimationSet = a_pType->GetFirstSet();
    }
    return m_bCreated;
}

TBOOL AAnimatableObject::HasAnimation(const TPString8 &a_rcName) const
{
    ANamedAnimation *pAnimation = m_oAnimations.GetNamedAnimationSet()->GetAnimation(a_rcName);
    return pAnimation != TNULL;
}

AToshiAnimationRef *AAnimatableObject::PlayAnimation(const TPString8 &a_rcName)
{
    return TryPlayAnimation(a_rcName);
}

AToshiAnimationRef *AAnimatableObject::TryPlayAnimation(const TPString8 &a_rcName)
{
    ANamedAnimation *pAnimation = m_oAnimations.GetNamedAnimationSet()->GetAnimation(a_rcName);
    if (pAnimation == TNULL)
        return TNULL;
    return m_oAnimations.PlayAnim(a_rcName, -1.0f);
}

TBOOL AAnimatableObject::StopAnimation(const TPString8 &a_rcName)
{
    AToshiAnimationRef *pRef = m_oAnimations.FindAnimationRef(a_rcName);
    if (pRef)
        return m_oAnimations.StopRef(pRef);
    return TFALSE;
}

TBOOL AAnimatableObject::IsPlayingAnimation(const TPString8 &a_rcName)
{
    return m_oAnimations.FindAnimationRef(a_rcName) != TNULL;
}

TBOOL AAnimatableObject::IsAnimationDone(const TPString8 &a_rcName)
{
    return !IsPlayingAnimation(a_rcName) && m_oAnimations.FindQueued(a_rcName) == TNULL;
}

TFLOAT AAnimatableObject::GetAnimationTime(const TPString8 &a_rcName)
{
    AToshiAnimationRef *pRef = m_oAnimations.FindAnimationRef(a_rcName);
    if (pRef)
        return m_oAnimations.GetRefTime(pRef);
    return 0.0f;
}

// The original's .rodata has a 0.0f here that no function left in the file
// reads (a stripped one).
static TSTRIPPED TFLOAT AAnimatableObject_StrippedZero() { return 0.0f; }

TFLOAT AAnimatableObject::GetAnimationDuration(const TPString8 &a_rcName)
{
    ANamedAnimation *pAnimation = m_oAnimations.GetNamedAnimationSet()->GetAnimation(a_rcName);
    if (pAnimation)
        return pAnimation->m_fDuration;
    return -1.0f;
}

TBOOL AAnimatableObject::SetAnimationSpeed(const TPString8 &a_rcName, TFLOAT a_fSpeed)
{
    AToshiAnimationRef *pRef = m_oAnimations.FindRef(m_oAnimations.m_llAnimRefs, a_rcName);
    if (pRef)
        return m_oAnimations.SetRefSpeed(pRef, a_fSpeed);
    return TFALSE;
}

void AAnimatableObject::KillAllAnimations()
{
    TUnk7F0206E8Events oEvents;
    m_oAnimations.KillAllAnimations(oEvents.m_oList);
    AAnimationEventList *pEvents = &oEvents.m_oList;
    AAnimationEvent *pEvent = pEvents->m_aEvents;
    TINT iNumEvents = pEvents->Size();
    if (iNumEvents > 0) {
        for (TINT i = 0; i < iNumEvents; i++) {
            if (pEvent[i].m_iKind == AAnimationEvent::BREAKPOINT)
                pEvent[i].m_pBreakpoint->Execute(this, pEvent[i].m_fTime);
        }
        m_oEventEmitter.Throw(pEvents);
    }
}

void AAnimatableObject::SetVisible(TINT a_iVisible)
{
    m_refModelInstance->SetVisible(a_iVisible);
}

inline AAnimationEventList::~AAnimationEventList()
{
}
