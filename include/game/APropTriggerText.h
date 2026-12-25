#ifndef GAME_APROPTRIGGERTEXT_H
#define GAME_APROPTRIGGERTEXT_H

#include "game/APropTrigger.h"

// APropTrigger with four virtual overrides: the destructor, slots 32 and
// 43, and slot 34 (also the later base's slot 2). The code is in src/game/APropTriggerText.cpp.
class TPString8;
class APropTriggerText : public APropTrigger {
    TDECLARE_CLASS();

public:
    // Inlined into both create functions. GCC also writes a copy of it when
    // it emits the vtable; the original's linker removed that copy, so the
    // declaration is TSTRIPPED (include/toshi/Defines.h) and the definition
    // is after the class.
    APropTriggerText() TSTRIPPED;
    virtual ~APropTriggerText() {}

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TINT m_iText; // 0x100: index into the locale's text table
    TINT m_iTextFound; // 0x104: 1 when the locale name was found
    TINT m_iShowing; // 0x108: 1 while the message is being shown
    TUINT8 m_aUnk10C[4]; // 0x10C

private:
    void ShowText();
};

inline APropTriggerText::APropTriggerText()
{
    m_iTextFound = 0;
    m_iShowing = 0;
}

#endif
