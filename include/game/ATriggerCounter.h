#ifndef GAME_ATRIGGERCOUNTER_H
#define GAME_ATRIGGERCOUNTER_H

#include "toshi/T2Array.h"
#include "game/ANTWorldEntity.h"
#include "game/ATriggerUtil.h"
#include "game/AEntityParams.h"

// A world entity (0x3D0 bytes, alignment 16) with the shared ATriggerUtil
// base at 0xD0, like ATimer. The string in its TClass is its only name.
// vtdiff.py _vt.15ATriggerCounter _vt.14ANTWorldEntity gives four overrides (slots 1, 34,
// 35 and 43); the later base's vtable (_vt.15ATriggerCounter.12ATriggerUtil) uses the same two
// functions as slots 1 and 2. Slot 34 reads "Activator", "Counter",
// "ShowCounterHud", "StartTargets" and "CounterType"; slot 35 resolves
// those strings to the entities themselves.
class ATriggerCounter : public ANTWorldEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    ATriggerCounter();
    virtual ~ATriggerCounter();

    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 / ATriggerUtil slot 2
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TBOOL HasHud();
    void ShowCounterHud(TBOOL a_bShow);

    TUINT8 m_aUnkD8[8]; // 0xD8..0xDF
    TINT m_iCounter; // 0xE0, "Counter"
    TINT m_iStartCounter;   // 0xE4: a copy of m_iCounter made by slot 34
    T2Array<TString8, 16> m_astrTriggerNames; // 0xE8..0x1A7: names slot 43 compares with the triggering entity's name and writes back
    TPString8 m_strActivator; // 0x1A8, "Activator"
    ANTWorldEntity *m_pActivator; // 0x1AC: the entity named by m_strActivator
    TINT m_iCounting; // 0x1B0: 1 while counting
    TBOOL m_bShowCounterHud; // 0x1B4, "ShowCounterHud"
    T2Array<TString8, 33> m_aStartTargets; // 0x1B8..0x343, "StartTargets"
    ANTWorldEntity *m_apTargets[33]; // 0x344..0x3C7
    TINT m_iCounterType; // 0x3C8, "CounterType"
    TUINT8 m_aUnk3CC[4]; // 0x3CC..0x3CF
};

#endif
