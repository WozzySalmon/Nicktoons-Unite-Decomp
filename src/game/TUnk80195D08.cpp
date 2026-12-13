// Unit 0x7F1C2F6C-0x7F1C5420: TUnk80195D08.
#include <new>
#include "toshi/TRenderName.h"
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

TUnk80195D08::TUnk80195D08() : m_oUnk4(10, 0), m_iUnk14(11)
{
    Unk7F1C305C();
}

TUnk80195D08::~TUnk80195D08()
{
}

void TUnk80195D08::Unk7F1C305C()
{
    TUnk80195D08Info oInfo;

    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0x28E500FF;
    m_oUnk4.Push(TUnk80195D08Entry(0, oInfo));
    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(1, oInfo));
    oInfo.m_pUnk0 = "zombie";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(2, oInfo));
    oInfo.m_pUnk0 = "fairy";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(3, oInfo));
    oInfo.m_pUnk0 = "resistance_fighter";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(4, oInfo));
    oInfo.m_pUnk0 = "prism";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(5, oInfo));
    oInfo.m_pUnk0 = "generator";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(6, oInfo));
    oInfo.m_pUnk0 = "ghost_pirate";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(7, oInfo));
    oInfo.m_pUnk0 = "goddard";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(8, oInfo));
    oInfo.m_pUnk0 = "lever";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(9, oInfo));
}

TINT TUnk80195D08::Unk7F1C5084()
{
    TINT iTotal = 0;
    for (TINT i = 0; i < 4; i++)
        iTotal += TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC;
    return iTotal;
}

void TUnk80195D08::Unk7F1C50C4()
{
    for (TINT i = 0; i < 4; i++)
        TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC = 0;
}

TUnk7F2AECAC *TUnk80195D08::Unk7F1C5104()
{
    if (m_iUnk14 != 11) {
        Iterator it = m_oUnk4.Find(TUnk80195D08Entry(m_iUnk14));
        return Unk7F2AECAC(Get(it)->m_oUnk4.m_pUnk0);
    }
    return TNULL;
}

TINT TUnk80195D08::Unk7F1C5268()
{
    if (m_iUnk14 != 11) {
        Iterator it = m_oUnk4.Find(TUnk80195D08Entry(m_iUnk14));
        return Get(it)->m_oUnk4.m_uiUnk4;
    }
    return 0;
}

// The ten names of the sub-quest tokens.
const TCHAR *s_apszSubQuestTokenNames[10] = {
    "SUBQUESTTOKEN", "GHOSTRAT", "ZOMBIE", "FAIRY", "RESISTANCE_FIGHTER",
    "PRISM", "GENERATOR", "GHOST_PIRATE", "GODDARD", "LEVER",
};

TINT Unk7F1C53B8(const TCHAR *a_szName) __asm__("fn_7F1C53B8");

// The number of the item named a_szName, or 11 for none.
TINT Unk7F1C53B8(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 10; i++) {
        if (TStringManager::String8CompareNoCase(s_apszSubQuestTokenNames[i], a_szName, -1) == 0)
            return i;
    }
    return 11;
}
