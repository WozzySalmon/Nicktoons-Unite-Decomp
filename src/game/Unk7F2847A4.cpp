// Unit 0x7F2847A4-0x7F284820: registers 23 pooled strings (UI names, sorted)
// with the string pool at startup. Its data is split into the unit too: the
// table (.data 0x800B8584), its strings (.rodata 0x800AD0DC) and the
// initialiser object (.bss 0x8012EA28).

#include "toshi/TPString8.h"

// Toshi's TPString8Initialiser (as in OpenBarnyard): a static table of
// (pooled string, text) pairs. Its constructor links it into a list
// (lbl_80196094) that the string pool fills in later.
class TPString8Initialiser {
public:
    struct StringMap {
        TPString8 *m_pString8;
        const TCHAR *m_szCString;
    };

    TPString8Initialiser(StringMap *a_pStrings, TUINT a_uiCount, TBOOL a_bFlag) __asm__("fn_7F29EA04");

    StringMap *m_pStrings;
    TUINT m_uiCount;
    TPString8Initialiser *m_pNext;
    TBOOL m_bFlag;
};

// The pooled strings, in .sbss. Defined somewhere else for now: this unit's
// .sbss isn't split (no .dtors here, so they have no destructor where they are
// defined).
extern TPString8 lbl_8019752C;
extern TPString8 lbl_80197530;
extern TPString8 lbl_80197534;
extern TPString8 lbl_80197538;
extern TPString8 lbl_8019753C;
extern TPString8 lbl_80197540;
extern TPString8 lbl_80197544;
extern TPString8 lbl_80197548;
extern TPString8 lbl_8019754C;
extern TPString8 lbl_80197550;
extern TPString8 lbl_80197554;
extern TPString8 lbl_80197558;
extern TPString8 lbl_8019755C;
extern TPString8 lbl_80197560;
extern TPString8 lbl_80197564;
extern TPString8 lbl_80197568;
extern TPString8 lbl_8019756C;
extern TPString8 lbl_80197570;
extern TPString8 lbl_80197574;
extern TPString8 lbl_80197578;
extern TPString8 lbl_8019757C;
extern TPString8 lbl_80197580;
extern TPString8 lbl_80197584;

static TPString8Initialiser::StringMap s_aStrings[] = {
    { &lbl_8019752C, "East" },
    { &lbl_80197530, "LABEL" },
    { &lbl_80197534, "Misc" },
    { &lbl_80197538, "Next" },
    { &lbl_8019753C, "North" },
    { &lbl_80197540, "Previous" },
    { &lbl_80197544, "South" },
    { &lbl_80197548, "Style Params" },
    { &lbl_8019754C, "West" },
    { &lbl_80197550, "alpha" },
    { &lbl_80197554, "animsync" },
    { &lbl_80197558, "default" },
    { &lbl_8019755C, "height" },
    { &lbl_80197560, "layout" },
    { &lbl_80197564, "name" },
    { &lbl_80197568, "optimise_size" },
    { &lbl_8019756C, "state" },
    { &lbl_80197570, "style" },
    { &lbl_80197574, "type" },
    { &lbl_80197578, "widget" },
    { &lbl_8019757C, "width" },
    { &lbl_80197580, "xpos" },
    { &lbl_80197584, "ypos" },
};

static TPString8Initialiser s_oInitialiser(s_aStrings, sizeof(s_aStrings) / sizeof(*s_aStrings), TTRUE);
