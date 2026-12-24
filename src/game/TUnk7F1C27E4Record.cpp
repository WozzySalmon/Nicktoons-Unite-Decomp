// Unit 0x7F1C27E4-0x7F1C2810: TUnk7F1C27E4Record.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"
#include "game/TUnk7F1C27E4.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195D08.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"
#include "game/TUnk801956A0.h"
#include "toshi/TMath.h"

void TUnk7F1C27E4Record::SetSchedule(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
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
