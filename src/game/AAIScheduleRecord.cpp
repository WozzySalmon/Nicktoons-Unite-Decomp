// Unit 0x7F1C27E4-0x7F1C2810: AAIScheduleRecord.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorldView.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerManager.h"
#include "game/AAINetwork.h"
#include "game/AJoinManager.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/AHudData.h"
#include "game/APlayerInputComponent.h"
#include "game/ALivesManager.h"
#include "game/AGameplayData.h"
#include "toshi/TStringManager.h"
#include "game/ATokenManager.h"
#include "toshi/TUtil.h"
#include "game/AInputDeviceManager.h"
#include "toshi/TMath.h"

void AAIScheduleRecord::SetSchedule(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                                     const void *a_pUnk2, TINT a_iUnk2, const void *a_pName)
{
    m_aiUnk[1] = a_iUnk1;
    m_aiUnk[0] = (TINT)a_pUnk0;
    m_aiUnk[2] = (TINT)a_pName;
    if (a_pUnk2 != TNULL) {
        m_aiUnk[4] = a_iUnk2;
        m_aiUnk[3] = (TINT)a_pUnk2;
    } else {
        m_aiUnk[4] = 0;
        m_aiUnk[3] = 0;
    }
}
