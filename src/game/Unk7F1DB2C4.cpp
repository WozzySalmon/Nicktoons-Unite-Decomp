// Unit 0x7F1DB2C4-0x7F1DB3D8: TUnk7F1DB2C4, a ATwinEffect particle effect
// whose size wanders around the middle of its limits. Its constructor was
// removed by the linker; its vtable (lbl_8009B060 + 8) is the base's with
// this destructor and Update.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AParticle.h"
#include "game/AWanderingValue.h"
#include "game/AShadowManager.h"

class TUnk7F1DB2C4 : public ATwinEffect {
public:
    TUnk7F1DB2C4() TSTRIPPED;
    virtual ~TUnk7F1DB2C4() {}
    virtual void Update(TFLOAT a_fDeltaTime);

    AWanderingValue m_oWander; // 0x24
};

// Stand-in for the constructor the linker removed: its constants (0.5f,
// 8.0f, 60.0f) come before Update's 0.5f in the .rodata.
TUnk7F1DB2C4::TUnk7F1DB2C4()
    : m_oWander(0.5f, 8.0f, 60.0f, 0.5f)
{
}

void TUnk7F1DB2C4::Update(TFLOAT a_fDeltaTime)
{
    AWanderingValue *pWander = &m_oWander;
    pWander->Update(a_fDeltaTime);
    TFLOAT fValue = pWander->m_fUnk10;
    TFLOAT fSize = (m_fMin + m_fMax) * 0.5f + fValue;
    TMath::Clip(fSize, m_fMin, m_fMax);
    m_pParticle->m_fUnk5C = fSize;
}
