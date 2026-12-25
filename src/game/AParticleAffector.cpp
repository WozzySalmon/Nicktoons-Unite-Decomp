// Unit 0x7F22D138-0x7F22D41C (was game/AParticleAffector.cpp): AParticleAffector
// (include/game/AParticleAffector.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleAffector.h"
#include "game/AParticleTest.h"
#include "toshi/PPropertyReader.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strAffectsPrimary __asm__("g_strAffectsPrimary");
extern TPString8 g_strAffectsSecondary __asm__("g_strAffectsSecondary");
extern TPString8 g_strClassName __asm__("g_strClassName");
extern TPString8 g_strTest __asm__("g_strTest");

TDEFINE_CLASS_NORUNTIME(AParticleAffector, TObject, 0x10000, 1);

AParticleAffector::AParticleAffector()
    : m_pTest(TNULL), m_bAffectsPrimary(TTRUE), m_bAffectsSecondary(TFALSE)
{
}

AParticleAffector::~AParticleAffector()
{
    if (m_pTest)
        delete m_pTest;
}

void AParticleAffector::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    m_pEmitterType = a_pEmitterType;
    a_pProperties->GetOptionalPropertyBool(m_bAffectsPrimary, g_strAffectsPrimary);
    a_pProperties->GetOptionalPropertyBool(m_bAffectsSecondary, g_strAffectsSecondary);

    const PPropertyValue *pTestValue = a_pProperties->GetRequiredProperty(g_strTest, PPropertyValue::TYPE_PROPS);

    if (pTestValue) {
        const PProperties *pTestProperties = pTestValue->GetProperties();
        TPString8 strClassName;
        pTestProperties->GetRequiredPropertyValue(strClassName, g_strClassName);
        m_pTest = (AParticleTest *)TClass::Find(strClassName.GetString8().m_pBuffer, &AParticleTest::ms_oClass)->CreateObject();
        m_pTest->Create(this, pTestProperties, a_pEmitterType);
    }
}
