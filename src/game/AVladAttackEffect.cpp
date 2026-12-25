// Unit 0x7F1E3154-0x7F1E34B0: AVladAttackEffect (include/game/AVladAttackEffect.h), the
// Vlad attack effect. Only its destructor was left by the linker.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AVladAttackEffect.h"
#include "game/AModelManager.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TRandom.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

AVladAttackEffect::~AVladAttackEffect()
{
    if (m_oGlowAdd != TNULL) {
        AModelInstance *pModel = m_oGlowAdd;
        m_oGlowAdd = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oGlow != TNULL) {
        AModelInstance *pModel = m_oGlow;
        m_oGlow = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    for (TINT i = 0; i < 2; i++) {
        AModelInstance *pModel = m_aoModels[i];
        if (pModel != TNULL) {
            m_aoModels[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

// The functions below were left out by the linker (the effect's other
// methods): only their strings and float constants remain in .rodata, the
// four model names first, then the floats of four functions.
TSTRIPPED static TFLOAT AVladAttackEffect_StrippedA(TFLOAT a_fValue)
{
    TString8 oName1("fx_vladfattack", 0);
    TString8 oName2("fx_vladfattackadd", 0);
    TString8 oName3("fx_vladfattackglow", 0);
    TString8 oName4("fx_vladfattackglowadd", 0);
    return a_fValue > 0.0f ? 1.0f : a_fValue;
}

TSTRIPPED static TFLOAT AVladAttackEffect_StrippedB(TFLOAT a_fValue)
{
    return a_fValue > 0.0f ? a_fValue : 0.0f;
}

TSTRIPPED static TFLOAT AVladAttackEffect_StrippedC(TFLOAT a_fValue)
{
    return a_fValue <= 0.0f ? a_fValue : a_fValue > 0.5f ? 0.5f : 1.0f;
}

TSTRIPPED static TFLOAT AVladAttackEffect_StrippedD(TRandom *a_pRandom, TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return a_pRandom->GetFloat();
    return a_fValue;
}
