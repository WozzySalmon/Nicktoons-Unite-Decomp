// Unit 0x7F1A9D0C-0x7F1AA064 (was game/Unk7F1A9D0C.cpp): AAlarmLight
// (include/game/AAlarmLight.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AAlarmLight.h"
#include "game/AApplication.h"
#include "game/AGameState.h"

TDEFINE_CLASS(AAlarmLight, ANTWorldEntity, 0x10000, 16);

AAlarmLight::AAlarmLight()
{
    m_iUnkD0 = 0;
    m_fUnkD4 = 0.0f;
    m_iUnkD8 = 1;
}

AAlarmLight::~AAlarmLight()
{
}

void AAlarmLight::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnkD0 == 0) {
        m_iUnkD0 = 1;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    } else {
        m_iUnkD0 = 0;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
    }
}

void AAlarmLight::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnkD0 != 0) {
        if (m_iUnkD8 != 0) {
            if (m_fUnkD4 <= 0.2f) {
                m_fUnkD4 += a_fDeltaTime;
                if (m_fUnkD4 >= 0.2f) {
                    m_fUnkD4 = 0.2f;
                    m_iUnkD8 = 0;
                }
            }
        } else {
            if (m_fUnkD4 >= 0.0f) {
                m_fUnkD4 -= a_fDeltaTime;
                if (m_fUnkD4 <= 0.0f) {
                    m_fUnkD4 = 0.0f;
                    m_iUnkD8 = 1;
                }
            }
        }
        AGameState::SetColour(1, (TUINT32)(TINT)(m_fUnkD4 * 255.0f) | 0xFF000000);
    }
}
