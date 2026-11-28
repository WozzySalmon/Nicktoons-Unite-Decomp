#ifndef GAME_AGUIINPUTCONTEXT_H
#define GAME_AGUIINPUTCONTEXT_H

#include "toshi/TGUIInputContext.h"

// The game's GUI input context: both its functions do nothing (as
// Barnyard's SetContextCommand in OpenBarnyard's GUI/AGUIInputContext.h;
// there JPOG's is said to show the commands in its HUD). The
// overrides keep their addresses' names. The code is in
// src/game/AGUIInputContext.cpp.
class AGUIInputContext : public TGUIInputContext {
    TDECLARE_CLASS();

public:
    AGUIInputContext();
    virtual ~AGUIInputContext();

    virtual void Unknown_0x1C() __asm__("fn_7F034F70");
    virtual void SetContextCommand(ContextCommandInfo &a_rCommand, TINT a_iCommandID, const TWCHAR *a_wszLabel)
        __asm__("fn_7F03500C");
};

// Inline, emitted after AGUIInputContext.cpp's static initialiser.
inline void AGUIInputContext::SetContextCommand(ContextCommandInfo &a_rCommand, TINT a_iCommandID,
                                                const TWCHAR *a_wszLabel)
{
}

#endif
