// Unit 0x7F0346FC-0x7F034AE8: AGUIEffectManager, a singleton task that keeps
// a list of GUI effects and updates them (include/game/AGUIEffectManager.h).

#include <new>
// Nothing here uses them, but this unit's .rodata has their strings after its
// "bad_alloc" block.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AGUIEffectManager.h"

TDEFINE_CLASS(AGUIEffectManager, TTask, 0x10000, 4);

AGUIEffectManager::AGUIEffectManager()
{
}

AGUIEffectManager::~AGUIEffectManager()
{
}

void AGUIEffectManager::OnActivate()
{
}

void AGUIEffectManager::OnDeactivate()
{
}

void AGUIEffectManager::OnDestroy()
{
}

TBOOL AGUIEffectManager::OnCreate()
{
    return TTRUE;
}

TBOOL AGUIEffectManager::OnUpdate(TFLOAT a_fDeltaTime)
{
    TUnk7F0349AC::Iterator it = m_List.Begin();

    for (;;) {
        TUnk7F0349AC::Iterator end = m_List.End();
        if (!(it != end))
            break;

        TUnk7F034800Effect *pEffect = static_cast<TUnk7F034800Effect *>(it.m_pNode);
        it = TUnk7F0349AC::Iterator(pEffect->m_pNext);
        pEffect->m_fTime -= a_fDeltaTime;
        if (UpdateEffect(pEffect) == TFALSE) {
            pEffect->m_uiMode = 0;
            pEffect->Unk2(0);
            pEffect->Remove();
        }
    }

    return TTRUE;
}

TBOOL AGUIEffectManager::UpdateEffect(TUnk7F034800Effect *a_pEffect)
{
    switch (a_pEffect->m_uiMode) {
    case 1: {
        TFLOAT fTime = a_pEffect->m_fTime;
        if (fTime > 0.0f)
            goto positive1;
        a_pEffect->Unk1(1.0f);
        return TFALSE;
    positive1:
        a_pEffect->Unk1(1.0f - fTime / a_pEffect->m_fDuration);
        return TTRUE;
    }
    case 2: {
        TFLOAT fTime = a_pEffect->m_fTime;
        if (fTime > 0.0f)
            goto positive2;
        a_pEffect->Unk1(0.0f);
        return TFALSE;
    positive2:
        a_pEffect->Unk1(fTime / a_pEffect->m_fDuration);
        return TTRUE;
    }
    default:
        return TTRUE;
    }
}

// After UpdateEffect's constants (0.0f, 1.0f) the original's .rodata has six
// more that no code uses: 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f. They are the
// constants of functions that were emitted, then removed by the linker
// (TSTRIPPED). These stand-ins give them; what the functions were is unknown.
static TSTRIPPED TFLOAT AGUIEffectManager_StrippedConstants1(TFLOAT a_fValue)
{
    return a_fValue <= 0.0f ? 1.0f : a_fValue;
}

static TSTRIPPED TFLOAT AGUIEffectManager_StrippedConstants2(TFLOAT a_fValue)
{
    return a_fValue <= 0.0f ? 1.0f : a_fValue;
}

static TSTRIPPED TFLOAT AGUIEffectManager_StrippedConstants3(TFLOAT a_fValue)
{
    return a_fValue <= 1.0f ? 0.0f : a_fValue;
}

TUnk7F0349AC::Iterator TUnk7F0349AC::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

TUnk7F0349AC::Iterator TUnk7F0349AC::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}


// A stand-in for removed code (TSTRIPPED: the build drops it, as the
// original linker did): a direct, non-virtual call of the effect's
// destructor is what makes the compiler write the effect's vtable and its
// inline destructor in this unit.
static TSTRIPPED void AGUIEffectManager_StrippedEffectDestructor(TUnk7F034800Effect *a_pEffect)
{
    a_pEffect->TUnk7F034800Effect::~TUnk7F034800Effect();
}
