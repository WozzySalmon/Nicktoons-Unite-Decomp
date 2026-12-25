// Unit 0x7F2847A4-0x7F284820: registers 23 pooled strings (UI names, sorted)
// with the string pool at startup. Its data is split into the unit too: the
// table (.data 0x800B8584), its strings (.rodata 0x800AD0DC) and the
// initialiser object (.bss 0x8012EA28).

#include "toshi/TPString8.h"

// The pooled strings, in .sbss. Defined somewhere else for now: this unit's
// .sbss isn't split (no .dtors here, so they have no destructor where they are
// defined).
extern TPString8 g_strEast;
extern TPString8 g_strLabel;
extern TPString8 g_strMisc;
extern TPString8 g_strNext;
extern TPString8 g_strNorth;
extern TPString8 g_strPrevious;
extern TPString8 g_strSouth;
extern TPString8 g_strStyleParams __asm__("_22TGUIStyleParameterInfo.ms_oStyleParams");
extern TPString8 g_strWest;
extern TPString8 g_strGUIAlpha;
extern TPString8 g_strAnimSync;
extern TPString8 g_strDefault;
extern TPString8 g_strGUIHeight;
extern TPString8 g_strLayout;
extern TPString8 g_strGUIName;
extern TPString8 g_strPersistent;
extern TPString8 g_strState;
extern TPString8 g_strStyle;
extern TPString8 g_strGUIType;
extern TPString8 g_strWidget;
extern TPString8 g_strGUIWidth;
extern TPString8 g_strXPos;
extern TPString8 g_strYPos;

static TPString8Initialiser::StringMap s_aStrings[] = {
    { &g_strEast, "East" },
    { &g_strLabel, "LABEL" },
    { &g_strMisc, "Misc" },
    { &g_strNext, "Next" },
    { &g_strNorth, "North" },
    { &g_strPrevious, "Previous" },
    { &g_strSouth, "South" },
    { &g_strStyleParams, "Style Params" },
    { &g_strWest, "West" },
    { &g_strGUIAlpha, "alpha" },
    { &g_strAnimSync, "animsync" },
    { &g_strDefault, "default" },
    { &g_strGUIHeight, "height" },
    { &g_strLayout, "layout" },
    { &g_strGUIName, "name" },
    { &g_strPersistent, "optimise_size" },
    { &g_strState, "state" },
    { &g_strStyle, "style" },
    { &g_strGUIType, "type" },
    { &g_strWidget, "widget" },
    { &g_strGUIWidth, "width" },
    { &g_strXPos, "xpos" },
    { &g_strYPos, "ypos" },
};

static TPString8Initialiser s_oInitialiser(s_aStrings, sizeof(s_aStrings) / sizeof(*s_aStrings), TTRUE);
