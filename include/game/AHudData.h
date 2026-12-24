#ifndef GAME_AHUDDATA_H
#define GAME_AHUDDATA_H

#include "toshi/Defines.h"

// The object in lbl_8019565C (the "Main" symbol of huddata.trb, built in
// game/AHudDataFile.cpp). Only the members the decompiled units read.
class AHudBarData;
class TUnk8019565C20;

// The counter HUD's huddata block (AHudData+0x24, read by
// game/AFloatHudElement.cpp's ACounterHudElement).
class TUnk8019565C24 {
public:
    TFLOAT m_fUnk00; // 0x0: the icon's fade speeds and the timer's start
    TFLOAT m_fUnk04; // 0x4
    TFLOAT m_fUnk08; // 0x8: the frame's extra height
};

class AHudData {
public:
    AHudBarData *m_pBars; // 0x0: the walk-bar record block
    AHudBarData *m_pUnk04; // 0x4
    AHudBarData *m_pVlad; // 0x8: Vlad's HUD block
    AHudBarData *m_pUnk0C; // 0xC
    AHudBarData *m_pPlankton; // 0x10: Plankton's HUD block
    AHudBarData *m_pCrocker; // 0x14: Crocker's HUD block
    AHudBarData *m_pCalamitous; // 0x18: Calamitous's HUD block
    AHudBarData *m_pHarvester; // 0x1C: the JellyFishHarvester walk-bar's block
    TUnk8019565C20 *m_pPlayers; // 0x20: the player colour/position data
    TUnk8019565C24 *m_pCounter; // 0x24: the counter HUD's block
    AHudBarData *m_pUnk28; // 0x28
    class AHudMenuData *m_pMenu; // 0x2C: the front-end menu colours
    class TUnk8019565C30 *m_pMessageBox; // 0x30: another block of huddata data
    class AHudMenuColours *m_pColours; // 0x34: the option toggles' look
    class TUnk8019565C38 *m_pPlayerIcons; // 0x38: the player icons' spacing and scales
    class TUnk8019565C3C *m_pSaveSlots; // 0x3C: colour arrays read by the save-slot state
    TUINT8 m_aUnk40[0x9C]; // 0x40..0xDB
    TFLOAT m_fUnkDC;   // 0xDC
    TUINT8 m_aUnkE0[0x90]; // 0xE0..0x16F
    TFLOAT m_fUnk170;  // 0x170
    TUINT8 m_aUnk174[4]; // 0x174

    TFLOAT m_fUnk178;  // 0x178
    TFLOAT m_fUnk17C;  // 0x17C
    TFLOAT m_fUnk180;  // 0x180
    TFLOAT m_fUnk184;  // 0x184
    TUINT8 m_aUnk188[0x4C]; // 0x188..0x1D3
    TFLOAT m_fUnk1D4;  // 0x1D4
    TFLOAT m_fUnk1D8;  // 0x1D8
    TFLOAT m_fUnk1DC;  // 0x1DC


    static AHudData *ms_pSingleton __asm__("lbl_8019565C");
};


// The huddata block at AHudData+0x38: the players' icon row
// (AHudPlayerIconRow) and its icons (AHudPlayerIcon).
class TUnk8019565C38 {
public:
    TFLOAT m_fSpacing;     // 0x0: between the icons
    TFLOAT m_fNameScale;   // 0x4
    TFLOAT m_fUnk08;       // 0x8: the icons' scales (players 0, 1, 3, 2)
    TFLOAT m_fUnk0C;       // 0xC
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fArrowScale;  // 0x18
    TFLOAT m_fUnk1C;       // 0x1C
    TFLOAT m_fWidth;       // 0x20: an icon's size
    TFLOAT m_fHeight;      // 0x24
    TFLOAT m_fUnk28;       // 0x28: the pause menu's icon row height (share of the menu's)
    TFLOAT m_fUnk2C;       // 0x2C: AInGamePauseScreen's menu layout
    TFLOAT m_fUnk30;       // 0x30
    TFLOAT m_fUnk34;       // 0x34
    TFLOAT m_fNameR;       // 0x38: the name's colour, 0 to 1
    TFLOAT m_fNameG;       // 0x3C
    TFLOAT m_fNameB;       // 0x40
    TFLOAT m_fUnk44;       // 0x44: the portrait's position
    TFLOAT m_fUnk48;       // 0x48
    TFLOAT m_fNameWidth;   // 0x4C
    TFLOAT m_fUnk50;       // 0x50: the second portrait's offset
    TFLOAT m_fUnk54;       // 0x54
};

// The huddata block at AHudData+0x2C: the front-end menus' colours
// (AMainMenuScreen::Open), red, green and blue from 0 to 1.
// The huddata block at AHudData+0x34 (the main menu's toggle screen
// reads it).
// The in-game options screen (AInGameOptionsScreen::Open) reads all of it: five
// colours (red, green and blue, 0 to 1) and the entries' layout.
class AHudMenuColours {
public:
    TFLOAT m_afColour[3]; // 0x0: the entries'
    TFLOAT m_afUnk0C[3];  // 0xC: the sliders' five colours
    TFLOAT m_afUnk18[3];  // 0x18
    TFLOAT m_afUnk24[3];  // 0x24
    TFLOAT m_afUnk30[3];  // 0x30
    TFLOAT m_fUnk3C;      // 0x3C
    TFLOAT m_fUnk40;      // 0x40
    TFLOAT m_fUnk44;      // 0x44
    TFLOAT m_fUnk48;      // 0x48
    TFLOAT m_fUnk4C;      // 0x4C
    TFLOAT m_fUnk50;      // 0x50
};

class AHudMenuData {
public:
    TFLOAT m_fUnk00;     // 0x0: the in-game options screen's sliders
    TFLOAT m_fUnk04;     // 0x4
    TFLOAT m_fUnk08;     // 0x8
    TFLOAT m_fUnk0C;     // 0xC
    TFLOAT m_fUnk10;     // 0x10
    TFLOAT m_fUnk14;     // 0x14: the concept-art caption's offsets
    TFLOAT m_fUnk18;     // 0x18
    TFLOAT m_fUnk1C;     // 0x1C: the concept-art caption's
    TFLOAT m_afSaveTitleColour[3]; // 0x20: the save-slot screens' title
    TFLOAT m_afTitleColour[3]; // 0x2C: the menu's title
    TFLOAT m_afBarColour[3]; // 0x38: the menu's highlight bar
    TFLOAT m_fUnk44;     // 0x44
    TFLOAT m_afArrowColour[3]; // 0x48: the level picker's arrows
    TFLOAT m_fUnk54;     // 0x54
    TFLOAT m_fUnk58;     // 0x58
    TFLOAT m_fArrowDistance;     // 0x5C: the arrows' distance from the middle
    TFLOAT m_fUnk60;     // 0x60: the level picker's menu
    TFLOAT m_fUnk64;     // 0x64
    TFLOAT m_fLevelTextScale;     // 0x68: its entries' text scale
    TFLOAT m_fArrowScale;     // 0x6C: the arrows' height scale
    TFLOAT m_fUnk70;     // 0x70
    TFLOAT m_fUnk74;     // 0x74
    TFLOAT m_fBackgroundFadeSpeed;     // 0x78: the in-game menu background's fade-in speed
    TFLOAT m_fBackgroundDelay;     // 0x7C: the time before it fades in
    TFLOAT m_fBackgroundAlpha;     // 0x80: its full alpha
    TFLOAT m_afPauseMessageColour[3];  // 0x84: the pause menu's message colour (0 to 1)
    TUINT8 m_aUnk90[0xA0 - 0x90];
    TFLOAT m_fPauseMessageFadeSpeed;      // 0xA0: the pause menu's message's fade speed
    TFLOAT m_fPauseTextRise;      // 0xA4: how far the pause menu's text moves up
    TFLOAT m_fPauseMessageRise;      // 0xA8: how far its message moves up
    TFLOAT m_fUnkAC;      // 0xAC: the message's 0x80 and 0x84
    TFLOAT m_fUnkB0;      // 0xB0
    TFLOAT m_fUnkB4;      // 0xB4: the pause menu's layout for each kind (0, 2, other)
    TFLOAT m_fUnkB8;      // 0xB8
    TFLOAT m_fUnkBC;      // 0xBC
    TUINT8 m_aUnkC0[0xC8 - 0xC0];
    TFLOAT m_fPlayerNameScale;      // 0xC8: the player's name's scale
    TFLOAT m_afPauseEntryColour[3];  // 0xCC: the pause menu's entry colour (0 to 1)
    TFLOAT m_fUnkD8;      // 0xD8: the pause menu's layout
    TUINT8 m_aUnkDC[0xE0 - 0xDC];
    TFLOAT m_fUnkE0;      // 0xE0: the in-game quit screen's menu offsets
    TFLOAT m_fUnkE4;      // 0xE4
    TFLOAT m_afScoreNameColour[3];  // 0xE8: the end-of-level rows' name colour (0 to 1)
    TFLOAT m_afScoreCountColour[3];  // 0xF4: their counter's colour
    TFLOAT m_afScoreColumns[4]; // 0x100: the player column's values for players 0, 1, 3 and 2
    TFLOAT m_fScoreNameScale;    // 0x110: the rows' name scale
    TFLOAT m_fScoreTokenGap;    // 0x114: their gap before the token picture
    TFLOAT m_fScoreTokenScale;    // 0x118: the token picture's scale
    TFLOAT m_fScoreStarScale;    // 0x11C: the star picture's scale
    TFLOAT m_fUnk120;    // 0x120: the quit screen's controller-picture spacing
    TINT m_iCountSpeed;      // 0x124: how fast the front-end counter counts
    // 0x128-0x148 and 0x150-0x164: the in-game quit screen (game/AInGameQuitScreen.cpp).
    TFLOAT m_afCountColour[3]; // 0x128: its entry's colour (0 to 1)
    TFLOAT m_afHighlightColour[4]; // 0x134: its highlight bar's colour
    TFLOAT m_fBarWidthScale;    // 0x144: the bar's width scale
    TFLOAT m_fMenuOffsetY;    // 0x148: the menu's height offset
    TFLOAT m_fSubtitleHeight;    // 0x14C: the menu subtitle's height scale
    TFLOAT m_afQuitSubtitleColour[3]; // 0x150: the quit screen's subtitle colour
    TFLOAT m_fUnk15C;    // 0x15C
    TFLOAT m_fSubtitleScale;    // 0x160: the subtitle's scale
    TFLOAT m_fUnk164;    // 0x164
    TFLOAT m_fScoreStarGap;    // 0x168: the rows' gap before the star picture
    TFLOAT m_fQuitPictureOffsetY;    // 0x16C: the quit screen's pictures' height offset
    TFLOAT m_fScoreCountGap;    // 0x170: their gap before the counter
    TFLOAT m_fUnk174;    // 0x174
    TFLOAT m_fUnk178;    // 0x178
    TFLOAT m_fUnk17C;    // 0x17C
    TFLOAT m_fUnk180;    // 0x180
    TFLOAT m_fUnk184;    // 0x184
    TUINT8 m_aUnk188[4]; // 0x188
    TFLOAT m_fUnk18C;    // 0x18C
    TFLOAT m_fRollUpTime;    // 0x190: the time a HUD counter takes to roll up
    TFLOAT m_fTextFrameScale;    // 0x194: the text box frame's height scale
    TFLOAT m_fScoreRowHeight;    // 0x198: the end-of-level rows' height
};

// The huddata block at AHudData+0, read by the boss HUD elements. Only
// the members this unit reads are declared.
class AHudBarData {
public:
    // Each word is a float in the block at AHudData+0x0 (the players'
    // HUD positions: x, y and a third value for Jimmy, Timmy, Danny and
    // SpongeBob, read by the level loading world's CreatePlayers) and a
    // pointer in the other blocks.
    union { void *m_pUnk00; TFLOAT m_fUnk00; }; // 0x0
    union { void *m_pUnk04; TFLOAT m_fUnk04; }; // 0x4
    union { void *m_pUnk08; TFLOAT m_fUnk08; }; // 0x8
    union { void *m_pUnk0C; TFLOAT m_fUnk0C; TINT m_iUnk0C; }; // 0xC: an int in m_pUnk28 (the shadow scroll speed)
    union { void *m_pUnk10; TFLOAT m_fUnk10; }; // 0x10
    union { void *m_pUnk14; TFLOAT m_fUnk14; }; // 0x14
    union { void *m_pUnk18; TFLOAT m_fUnk18; }; // 0x18
    union { void *m_pUnk1C; TFLOAT m_fUnk1C; }; // 0x1C
    union { void *m_pUnk20; TFLOAT m_fUnk20; }; // 0x20
    union { void *m_pUnk24; TFLOAT m_fUnk24; }; // 0x24
    union { void *m_pUnk28; TFLOAT m_fUnk28; }; // 0x28
    union { void *m_pUnk2C; TFLOAT m_fUnk2C; }; // 0x2C
    TUINT8 m_aUnk30[4];  // 0x30
    TFLOAT m_fUnk34;     // 0x34
    TFLOAT m_fUnk38;     // 0x38
    TFLOAT m_fNameScale;     // 0x3C: the character HUD's name scale
    // 0x40, 0x4C and 0x58: three colours, red, green and blue, 0 to 1 (the
    // character HUD's bars).
    TFLOAT m_fUnk40;     // 0x40
    TFLOAT m_fUnk44;     // 0x44
    TFLOAT m_fUnk48;     // 0x48
    TFLOAT m_fUnk4C;     // 0x4C
    TFLOAT m_fUnk50;     // 0x50
    TFLOAT m_fUnk54;     // 0x54
    TFLOAT m_fUnk58;     // 0x58
    TFLOAT m_fUnk5C;     // 0x5C
    TFLOAT m_fUnk60;     // 0x60
    TFLOAT m_fUnk64;     // 0x64: the HUD arrow's bar colour
    TFLOAT m_fUnk68;     // 0x68
    TFLOAT m_fUnk6C;     // 0x6C
    TFLOAT m_fCharacterBarWidth;     // 0x70: the character HUD's bar width
    TFLOAT m_fUnk74;     // 0x74
    TFLOAT m_fPowerWidth;     // 0x78: the character HUD's power width
    TFLOAT m_aafPlayerColours[4][3]; // 0x7C..0xAB: red, green and blue, 0 to 1 (APlayerManager's constructor)
    TFLOAT m_fUnkAC;     // 0xAC
    TFLOAT m_fUnkB0;     // 0xB0
    TFLOAT m_fUnkB4;     // 0xB4
    TFLOAT m_fUnkB8;     // 0xB8
    TFLOAT m_fUnkBC;     // 0xBC
    TFLOAT m_fUnkC0;     // 0xC0
    TFLOAT m_fUnkC4;     // 0xC4
    TFLOAT m_fUnkC8;     // 0xC8
    TFLOAT m_fUnkCC;     // 0xCC
    TFLOAT m_fUnkD0;     // 0xD0
    TFLOAT m_fUnkD4;     // 0xD4
    TFLOAT m_fUnkD8;     // 0xD8
    TFLOAT m_fFadeSpeed;     // 0xDC: a HUD element's fade speed (ANickToonsWorldState passes it)
    TUINT8 m_aUnkE0[4];  // 0xE0..0xE3
    TFLOAT m_fJimmyScale;     // 0xE4: Jimmy's HUD scale
    TFLOAT m_fTimmyScale;     // 0xE8: Timmy's
    TFLOAT m_fBobScale;     // 0xEC: SpongeBob's
    TFLOAT m_fDannyScale;     // 0xF0: Danny's
    TFLOAT m_fUnkF4;     // 0xF4
    TFLOAT m_fUnkF8;     // 0xF8
    TFLOAT m_fUnkFC;     // 0xFC: the weapon icon's colour, 0 to 1
    TFLOAT m_fUnk100;    // 0x100
    TFLOAT m_fUnk104;    // 0x104
    TFLOAT m_fUnk108;    // 0x108: the character icon's colour when the slot is empty
    TFLOAT m_fUnk10C;    // 0x10C
    TFLOAT m_fUnk110;    // 0x110
    TFLOAT m_fUnk114;    // 0x114
    TFLOAT m_fUnk118;    // 0x118
    TFLOAT m_fUnk11C;    // 0x11C
    TFLOAT m_fUnk120;    // 0x120
    TFLOAT m_fUnk124;    // 0x124: the HUD arrow's back colour
    TFLOAT m_fUnk128;    // 0x128
    TFLOAT m_fUnk12C;    // 0x12C
    TFLOAT m_fUnk130;    // 0x130
    TFLOAT m_fUnk134;    // 0x134
    TFLOAT m_fHudScale;    // 0x138: the HUD's scale
    TFLOAT m_fUnk13C;    // 0x13C: the size of the HUD's root
    TFLOAT m_fUnk140;    // 0x140
    TFLOAT m_fUnk144;    // 0x144: the HUD root's position
    TFLOAT m_fUnk148;    // 0x148
    TFLOAT m_fUnk14C;    // 0x14C: the HUD arrow's circle size
    TFLOAT m_fArrowWidth;    // 0x150: the HUD arrow's width
    TFLOAT m_fArrowBarWidth;    // 0x154: the HUD arrow's bar width
    TFLOAT m_fUnk158;    // 0x158: the HUD arrow's circle colour
    TFLOAT m_fUnk15C;    // 0x15C
    TFLOAT m_fUnk160;    // 0x160
    TFLOAT m_fArrowCircleScale;    // 0x164: the HUD arrow's circle scale
    TFLOAT m_fUnk168;    // 0x168
    TFLOAT m_fUnk16C;    // 0x16C
    TFLOAT m_fShadowFadeSpeed;    // 0x170: the shadow element's fade speed (ANickToonsWorldState passes it)
    TFLOAT m_fUnk174;    // 0x174
    TFLOAT m_fUnk178;    // 0x178: the shadow element's size (ANickToonsWorldState passes both)
    TFLOAT m_fUnk17C;    // 0x17C
    TFLOAT m_fUnk180;    // 0x180: its position
    TFLOAT m_fUnk184;    // 0x184
    TFLOAT m_fUnk188;    // 0x188
    TFLOAT m_fUnk18C;    // 0x18C
    TFLOAT m_fLivesFlashTime;    // 0x190: the lives counter's flash time
    TFLOAT m_fUnk194;    // 0x194
    TFLOAT m_fUnk198;    // 0x198
    TFLOAT m_fUnk19C;    // 0x19C
    TFLOAT m_fUnk1A0;    // 0x1A0
    TFLOAT m_fUnk1A4;    // 0x1A4
    TFLOAT m_fUnk1A8;    // 0x1A8
    TFLOAT m_fUnk1AC;    // 0x1AC
    TFLOAT m_fUnk1B0;    // 0x1B0
    TFLOAT m_fUnk1B4;    // 0x1B4
    TFLOAT m_fUnk1B8;    // 0x1B8
    TFLOAT m_fUnk1BC;    // 0x1BC
    TFLOAT m_fUnk1C0;    // 0x1C0
    TFLOAT m_fUnk1C4;    // 0x1C4
    TFLOAT m_fUnk1C8;    // 0x1C8
    TFLOAT m_fUnk1CC;    // 0x1CC
    TFLOAT m_fUnk1D0;    // 0x1D0
    TFLOAT m_fUnk1D4;    // 0x1D4: the counter element's values (ANickToonsWorldState passes all three)
    TFLOAT m_fUnk1D8;    // 0x1D8
    TFLOAT m_fUnk1DC;    // 0x1DC
    TFLOAT m_fUnk1E0;    // 0x1E0
    TFLOAT m_fUnk1E4;
    TFLOAT m_fUnk1E8;
    TFLOAT m_fUnk1EC;
    TFLOAT m_fUnk1F0;
    TFLOAT m_fUnk1F4;
    TFLOAT m_fUnk1F8;
    TFLOAT m_fUnk1FC;
    TFLOAT m_fUnk200;
    TFLOAT m_fUnk204;
    TFLOAT m_fUnk208;
    TFLOAT m_fUnk20C;
    TFLOAT m_fUnk210;
    TFLOAT m_fUnk214;
    TFLOAT m_fLowEnergy;    // 0x218: below this share of the maximum the energy bar flashes
    TFLOAT m_fUnk21C;    // 0x21C: the size of the HUD's second root
    TFLOAT m_fUnk220;    // 0x220
    TFLOAT m_fEnergyFlashTime;    // 0x224: the energy bars' flash interval
    TFLOAT m_fUnk228;    // 0x228: the character HUD's name position
    TFLOAT m_fUnk22C;    // 0x22C
    // 0x230: the players' HUD sizes (Jimmy, Timmy, Danny, SpongeBob).
    TFLOAT m_fUnk230;
    TFLOAT m_fUnk234;
    TFLOAT m_fUnk238;
    TFLOAT m_fUnk23C;
    TFLOAT m_fUnk240;
    TFLOAT m_fUnk244;
    TFLOAT m_fUnk248;
    TFLOAT m_fUnk24C;
};

// The huddata block at AHudData's 0x20: the walk-bar record pointers
// ACamera's HUD elements copy, then the player colour and offset ASandy's
// constructor reads.
class TUnk8019565C20 {
public:
    void *m_pUnk00;        // 0x00
    void *m_pUnk04;        // 0x04
    void *m_pUnk08;        // 0x08
    void *m_pUnk0C;        // 0x0C
    void *m_pUnk10;        // 0x10
    void *m_pUnk14;        // 0x14
    void *m_pUnk18;        // 0x18
    void *m_pUnk1C;        // 0x1C
    void *m_pUnk20;        // 0x20
    void *m_pUnk24;        // 0x24
    TFLOAT m_fIconOffsetY;       // 0x28: the icon's y offset
    TFLOAT m_fIconRed;       // 0x2C: the icon's red component
    TFLOAT m_fIconGreen;       // 0x30: green
    TFLOAT m_fIconBlue;       // 0x34: blue
};

// The huddata block at AHudData's 0x30. Only the members the decompiled
// units read.
class TUnk8019565C30 {
public:
    // The message box's frame: how far the bars (0x00) and the top (0x08)
    // and bottom (0x10) corners of the background sit from the frame's
    // corners, and the frame's top corners' height above the title (0x18).
    TFLOAT m_fUnk00, m_fUnk04;
    TFLOAT m_fUnk08, m_fUnk0C;
    TFLOAT m_fUnk10, m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fTop; // 0x1C: the message box's distance from the top
    // 0x20..0x28: the save-slot title colour; 0x28 is also the message
    // box's width as a share of the screen's.
    TFLOAT m_fUnk20, m_fUnk24, m_fUnk28;
    TFLOAT m_fUnk2C; // 0x2C: the message box's bottom corners' width scale
    // The message box's background colours (red, green, blue), picked by
    // the message's priority: 0x30 for 0, 0x48 for 1, 0x3C for the others.
    TFLOAT m_fUnk30, m_fUnk34, m_fUnk38;
    TFLOAT m_fUnk3C, m_fUnk40, m_fUnk44;
    TFLOAT m_fUnk48, m_fUnk4C, m_fUnk50;
    TUINT8 m_aUnk54[4];
    TFLOAT m_fBoxGhostTime; // 0x58: the message time AActorBoxGhost uses
    TFLOAT m_fTriggerTextTime; // 0x5C: how long APropTriggerText shows its message
    TUINT8 m_aUnk60[4]; // 0x60
    TFLOAT m_fTutorialTime;    // 0x64: the question-mark message's time
};

#endif
