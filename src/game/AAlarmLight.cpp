// Unit 0x7F1A9D0C-0x7F1AA064 (was game/AAlarmLight.cpp): AAlarmLight
// (include/game/AAlarmLight.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "game/AAlarmLight.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(AAlarmLight, ANTWorldEntity, 0x10000, 16);

AAlarmLight::AAlarmLight()
{
    m_iPulsing = 0;
    m_fOverlay = 0.0f;
    m_iRising = 1;
}

AAlarmLight::~AAlarmLight()
{
}

void AAlarmLight::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iPulsing == 0) {
        m_iPulsing = 1;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    } else {
        m_iPulsing = 0;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
    }
}

void AAlarmLight::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);

    if (m_iPulsing != 0) {
        if (m_iRising != 0) {
            if (m_fOverlay <= 0.2f) {
                m_fOverlay += a_fDeltaTime;
                if (m_fOverlay >= 0.2f) {
                    m_fOverlay = 0.2f;
                    m_iRising = 0;
                }
            }
        } else {
            if (m_fOverlay >= 0.0f) {
                m_fOverlay -= a_fDeltaTime;
                if (m_fOverlay <= 0.0f) {
                    m_fOverlay = 0.0f;
                    m_iRising = 1;
                }
            }
        }
        AGameState::SetColour(1, (TUINT32)(TINT)(m_fOverlay * 255.0f) | 0xFF000000);
    }
}
