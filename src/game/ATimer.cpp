// Unit 0x7F13CC30-0x7F13CFA8: ATimer (include/game/ATimer.h).

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ATimer.h"

TDEFINE_CLASS(ATimer, ANTWorldEntity, 0x10000, 16);

ATimer::ATimer()
    : m_fUnkE0(0.0f), m_fUnkE4(0.0f), m_iUnkE8(0)
{
}

ATimer::~ATimer()
{
}

void ATimer::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnkE8 == 1) {
        TFLOAT fRemaining = m_fUnkE4 - a_fDeltaTime;
        m_fUnkE4 = fRemaining;

        if (!(fRemaining > 0.0f)) {
            if (Unk7F13F218()) {
                Unk7F13F218()->Unk7F08467C(this, TNULL);
                m_iUnkE8 = 0;
            }
        }
    }
}

void ATimer::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnkE8 == 0) {
        m_iUnkE8 = 1;
        m_fUnkE4 = m_fUnkE0;
    }
}

void ATimer::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069E78(m_fUnkE0, "Delay");
}
