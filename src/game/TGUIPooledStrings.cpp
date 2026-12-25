// Unit 0x7F2847A4-0x7F284820: registers 23 pooled strings (UI names, sorted)
// with the string pool at startup. Its data is split into the unit too: the
// table (.data 0x800B8584), its strings (.rodata 0x800AD0DC) and the
// initialiser object (.bss 0x8012EA28).

#include "toshi/TPString8.h"
#include "toshi/TGUIStyle.h"

// The pooled strings. Other files use them as TPString8 (extern TPString8 g_str...),
// which has the same layout, one pointer. Here they are plain pointers: this file's
// start-up code sets none of them, as TPString8's constructor would.
TPooledString8 *g_strEast;
TPooledString8 *g_strLabel;
TPooledString8 *g_strMisc;
TPooledString8 *g_strNext;
TPooledString8 *g_strNorth;
TPooledString8 *g_strPrevious;
TPooledString8 *g_strSouth;
TPooledString8 *g_strStyleParams;
TPooledString8 *g_strWest;
TPooledString8 *g_strGUIAlpha;
TPooledString8 *g_strAnimSync;
TPooledString8 *g_strDefault;
TPooledString8 *g_strGUIHeight;
TPooledString8 *g_strLayout;
TPooledString8 *g_strGUIName;
TPooledString8 *g_strPersistent;
TPooledString8 *g_strState;
TPooledString8 *g_strStyle;
TPooledString8 *g_strGUIType;
TPooledString8 *g_strWidget;
TPooledString8 *g_strGUIWidth;
TPooledString8 *g_strXPos;
TPooledString8 *g_strYPos;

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
