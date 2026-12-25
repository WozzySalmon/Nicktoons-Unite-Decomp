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
    TFLOAT m_fFadeDelay; // 0x0: the icon's fade speeds and the timer's start
    TFLOAT m_fFadeSpeed; // 0x4
    TFLOAT m_fRaisedY; // 0x8: the frame's extra height
};

class AHudData {
public:
    AHudBarData *m_pBars; // 0x0: the walk-bar record block
    AHudBarData *m_pWalker; // 0x4
    AHudBarData *m_pVlad; // 0x8: Vlad's HUD block
    AHudBarData *m_pFleabot; // 0xC
    AHudBarData *m_pPlankton; // 0x10: Plankton's HUD block
    AHudBarData *m_pCrocker; // 0x14: Crocker's HUD block
    AHudBarData *m_pCalamitous; // 0x18: Calamitous's HUD block
    AHudBarData *m_pHarvester; // 0x1C: the JellyFishHarvester walk-bar's block
    TUnk8019565C20 *m_pPlayers; // 0x20: the player colour/position data
    TUnk8019565C24 *m_pCounter; // 0x24: the counter HUD's block
    AHudBarData *m_pMarker; // 0x28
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
    TFLOAT m_fIconScale2;       // 0x8: the icons' scales (players 0, 1, 3, 2)
    TFLOAT m_fIconScale1;       // 0xC
    TFLOAT m_fIconScale0;       // 0x10
    TFLOAT m_fIconScale3;       // 0x14
    TFLOAT m_fArrowScale;  // 0x18
    TFLOAT m_fUnk1C;       // 0x1C
    TFLOAT m_fWidth;       // 0x20: an icon's size
    TFLOAT m_fHeight;      // 0x24
    TFLOAT m_fIconRowY;       // 0x28: the pause menu's icon row height (share of the menu's)
    TFLOAT m_fPauseMenuMargin;       // 0x2C: AInGamePauseScreen's menu layout
    TFLOAT m_fPauseMenuExtraHeight;       // 0x30
    TFLOAT m_fPauseMenuWidth;       // 0x34
    TFLOAT m_fNameR;       // 0x38: the name's colour, 0 to 1
    TFLOAT m_fNameG;       // 0x3C
    TFLOAT m_fNameB;       // 0x40
    TFLOAT m_fPortraitY;       // 0x44: the portrait's position
    TFLOAT m_fPortraitX;       // 0x48
    TFLOAT m_fNameWidth;   // 0x4C
    TFLOAT m_fPortraitShadowX;       // 0x50: the second portrait's offset
    TFLOAT m_fPortraitShadowY;       // 0x54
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
    TFLOAT m_afSelectedColour[3];  // 0xC: the sliders' five colours
    TFLOAT m_afEnabledColour[3];  // 0x18
    TFLOAT m_afDisabledColour[3];  // 0x24
    TFLOAT m_afChosenColour[3];  // 0x30
    TFLOAT m_fPictureWidth;      // 0x3C
    TFLOAT m_fEntryWidth;      // 0x40
    TFLOAT m_fTextScale;      // 0x44
    TFLOAT m_fHeightScale;      // 0x48
    TFLOAT m_fMargin;      // 0x4C
    TFLOAT m_fVibrationEntryWidth;      // 0x50
};

class AHudMenuData {
public:
    TFLOAT m_fTrackLength1;     // 0x0: the in-game options screen's sliders
    TFLOAT m_fTrackLength2;     // 0x4
    TFLOAT m_fSliderLabelWidth;     // 0x8
    TFLOAT m_fSliderBarWidth;     // 0xC
    TFLOAT m_fSliderTextWidth;     // 0x10
    TFLOAT m_fHintY;     // 0x14: the concept-art caption's offsets
    TFLOAT m_fUnk18;     // 0x18
    TFLOAT m_fHintScale;     // 0x1C: the concept-art caption's
    TFLOAT m_afSaveTitleColour[3]; // 0x20: the save-slot screens' title
    TFLOAT m_afTitleColour[3]; // 0x2C: the menu's title
    TFLOAT m_afBarColour[3]; // 0x38: the menu's highlight bar
    TFLOAT m_fTitleBarHeight;     // 0x44
    TFLOAT m_afArrowColour[3]; // 0x48: the level picker's arrows
    TFLOAT m_fUnk54;     // 0x54
    TFLOAT m_fUnk58;     // 0x58
    TFLOAT m_fArrowDistance;     // 0x5C: the arrows' distance from the middle
    TFLOAT m_fLevelSelectMargin;     // 0x60: the level picker's menu
    TFLOAT m_fLevelSelectExtraHeight;     // 0x64
    TFLOAT m_fLevelTextScale;     // 0x68: its entries' text scale
    TFLOAT m_fArrowScale;     // 0x6C: the arrows' height scale
    TFLOAT m_fLevelSelectWidth;     // 0x70
    TFLOAT m_fLevelSelectAlpha;     // 0x74
    TFLOAT m_fBackgroundFadeSpeed;     // 0x78: the in-game menu background's fade-in speed
    TFLOAT m_fBackgroundDelay;     // 0x7C: the time before it fades in
    TFLOAT m_fBackgroundAlpha;     // 0x80: its full alpha
    TFLOAT m_afPauseMessageColour[3];  // 0x84: the pause menu's message colour (0 to 1)
    TUINT8 m_aUnk90[0xA0 - 0x90];
    TFLOAT m_fPauseMessageFadeSpeed;      // 0xA0: the pause menu's message's fade speed
    TFLOAT m_fPauseTextRise;      // 0xA4: how far the pause menu's text moves up
    TFLOAT m_fPauseMessageRise;      // 0xA8: how far its message moves up
    TFLOAT m_fPlayerMessageFadeSpeed;      // 0xAC: the message's 0x80 and 0x84
    TFLOAT m_fPlayerMessageFadeDelay;      // 0xB0
    TFLOAT m_fPlayerMenuWidth1;      // 0xB4: the pause menu's layout for each kind (0, 2, other)
    TFLOAT m_fPlayerMenuWidth2;      // 0xB8
    TFLOAT m_fPlayerMenuWidth3;      // 0xBC
    TUINT8 m_aUnkC0[0xC8 - 0xC0];
    TFLOAT m_fPlayerNameScale;      // 0xC8: the player's name's scale
    TFLOAT m_afPauseEntryColour[3];  // 0xCC: the pause menu's entry colour (0 to 1)
    TFLOAT m_fPlayerMenuMargin;      // 0xD8: the pause menu's layout
    TUINT8 m_aUnkDC[0xE0 - 0xDC];
    TFLOAT m_fQuitMenuExtraHeight;      // 0xE0: the in-game quit screen's menu offsets
    TFLOAT m_fQuitMenuWidth;      // 0xE4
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
    TFLOAT m_fQuitHintOffset;    // 0x15C
    TFLOAT m_fSubtitleScale;    // 0x160: the subtitle's scale
    TFLOAT m_fQuitTitleWidth;    // 0x164
    TFLOAT m_fScoreStarGap;    // 0x168: the rows' gap before the star picture
    TFLOAT m_fQuitPictureOffsetY;    // 0x16C: the quit screen's pictures' height offset
    TFLOAT m_fScoreCountGap;    // 0x170: their gap before the counter
    TFLOAT m_fCountRed;    // 0x174
    TFLOAT m_fCountGreen;    // 0x178
    TFLOAT m_fCountBlue;    // 0x17C
    TFLOAT m_fCountTextWidth;    // 0x180
    TFLOAT m_fCountValueWidth;    // 0x184
    TUINT8 m_aUnk188[4]; // 0x188
    TFLOAT m_fCountPictureScale;    // 0x18C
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
    union { void *m_pBarX; TFLOAT m_fJimmyX; }; // 0x0
    union { void *m_pBarY; TFLOAT m_fJimmyY; }; // 0x4
    union { void *m_pTextX; TFLOAT m_fJimmyAngle; }; // 0x8
    union { void *m_pTextY; TFLOAT m_fTimmyX; TINT m_iMarkerBobSpeed; }; // 0xC: an int in m_pUnk28 (the shadow scroll speed)
    union { void *m_pShadowX; TFLOAT m_fTimmyY; }; // 0x10
    union { void *m_pShadowY; TFLOAT m_fTimmyAngle; }; // 0x14
    union { void *m_pBarWidth; TFLOAT m_fDannyX; }; // 0x18
    union { void *m_pUnk1C; TFLOAT m_fDannyY; }; // 0x1C
    union { void *m_pPictureX; TFLOAT m_fDannyAngle; }; // 0x20
    union { void *m_pPictureY; TFLOAT m_fBobX; }; // 0x24
    union { void *m_pWalkerPictureX; TFLOAT m_fBobY; }; // 0x28
    union { void *m_pWalkerPictureY; TFLOAT m_fBobAngle; }; // 0x2C
    TUINT8 m_aUnk30[4];  // 0x30
    TFLOAT m_fHudWidth;     // 0x34
    TFLOAT m_fHudHeight;     // 0x38
    TFLOAT m_fNameScale;     // 0x3C: the character HUD's name scale
    // 0x40, 0x4C and 0x58: three colours, red, green and blue, 0 to 1 (the
    // character HUD's bars).
    TFLOAT m_fHealthRed;     // 0x40
    TFLOAT m_fHealthGreen;     // 0x44
    TFLOAT m_fHealthBlue;     // 0x48
    TFLOAT m_fEnergyRed;     // 0x4C
    TFLOAT m_fEnergyGreen;     // 0x50
    TFLOAT m_fEnergyBlue;     // 0x54
    TFLOAT m_fBarBackRed;     // 0x58
    TFLOAT m_fBarBackGreen;     // 0x5C
    TFLOAT m_fBarBackBlue;     // 0x60
    TFLOAT m_fArrowBarRed;     // 0x64: the HUD arrow's bar colour
    TFLOAT m_fArrowBarGreen;     // 0x68
    TFLOAT m_fArrowBarBlue;     // 0x6C
    TFLOAT m_fCharacterBarWidth;     // 0x70: the character HUD's bar width
    TFLOAT m_fBarHolderWidth;     // 0x74
    TFLOAT m_fPowerWidth;     // 0x78: the character HUD's power width
    TFLOAT m_aafPlayerColours[4][3]; // 0x7C..0xAB: red, green and blue, 0 to 1 (APlayerManager's constructor)
    TFLOAT m_fWeaponShowTime;     // 0xAC
    TFLOAT m_fBarFadeDelay;     // 0xB0
    TFLOAT m_fBarFadeSpeed;     // 0xB4
    TFLOAT m_fBarFrontAlpha;     // 0xB8
    TFLOAT m_fBarBackAlpha;     // 0xBC
    TFLOAT m_fBarFlashRed;     // 0xC0
    TFLOAT m_fBarFlashGreen;     // 0xC4
    TFLOAT m_fBarFlashBlue;     // 0xC8
    TFLOAT m_fBarFlashDelay;     // 0xCC
    TFLOAT m_fBarFlashSpeed;     // 0xD0
    TFLOAT m_fIconFadeDelay;     // 0xD4
    TFLOAT m_fIconFadeSpeed;     // 0xD8
    TFLOAT m_fFadeSpeed;     // 0xDC: a HUD element's fade speed (ANickToonsWorldState passes it)
    TUINT8 m_aUnkE0[4];  // 0xE0..0xE3
    TFLOAT m_fJimmyScale;     // 0xE4: Jimmy's HUD scale
    TFLOAT m_fTimmyScale;     // 0xE8: Timmy's
    TFLOAT m_fBobScale;     // 0xEC: SpongeBob's
    TFLOAT m_fDannyScale;     // 0xF0: Danny's
    TFLOAT m_fWeaponPictureScale;     // 0xF4
    TFLOAT m_fWeaponColourSpeed;     // 0xF8
    TFLOAT m_fWeaponWarningRed;     // 0xFC: the weapon icon's colour, 0 to 1
    TFLOAT m_fWeaponWarningGreen;    // 0x100
    TFLOAT m_fWeaponWarningBlue;    // 0x104
    TFLOAT m_fEmptySlotRed;    // 0x108: the character icon's colour when the slot is empty
    TFLOAT m_fEmptySlotGreen;    // 0x10C
    TFLOAT m_fEmptySlotBlue;    // 0x110
    TFLOAT m_fPortraitStartAlpha;    // 0x114
    TFLOAT m_fFaceAlpha;    // 0x118
    TFLOAT m_fTokenAlpha;    // 0x11C
    TFLOAT m_fCountAlpha;    // 0x120
    TFLOAT m_fIconBackRed;    // 0x124: the HUD arrow's back colour
    TFLOAT m_fIconBackGreen;    // 0x128
    TFLOAT m_fIconBackBlue;    // 0x12C
    TFLOAT m_fIconBackColourSpeed;    // 0x130
    TFLOAT m_fIconBackColourDelay;    // 0x134
    TFLOAT m_fHudScale;    // 0x138: the HUD's scale
    TFLOAT m_fRootWidth;    // 0x13C: the size of the HUD's root
    TFLOAT m_fRootHeight;    // 0x140
    TFLOAT m_fRootX;    // 0x144: the HUD root's position
    TFLOAT m_fRootY;    // 0x148
    TFLOAT m_fCircleScale;    // 0x14C: the HUD arrow's circle size
    TFLOAT m_fArrowWidth;    // 0x150: the HUD arrow's width
    TFLOAT m_fArrowBarWidth;    // 0x154: the HUD arrow's bar width
    TFLOAT m_fCircleRed;    // 0x158: the HUD arrow's circle colour
    TFLOAT m_fCircleGreen;    // 0x15C
    TFLOAT m_fCircleBlue;    // 0x160
    TFLOAT m_fArrowCircleScale;    // 0x164: the HUD arrow's circle scale
    TFLOAT m_fCircleAlpha;    // 0x168
    TFLOAT m_fLivesFadeSpeed;    // 0x16C
    TFLOAT m_fShadowFadeSpeed;    // 0x170: the shadow element's fade speed (ANickToonsWorldState passes it)
    TFLOAT m_fLivesFadeDelay;    // 0x174
    TFLOAT m_fTokenHudWidth;    // 0x178: the shadow element's size (ANickToonsWorldState passes both)
    TFLOAT m_fTokenHudHeight;    // 0x17C
    TFLOAT m_fTokenHudX;    // 0x180: its position
    TFLOAT m_fTokenHudY;    // 0x184
    TFLOAT m_fTokenHudScale;    // 0x188
    TFLOAT m_fLivesScale;    // 0x18C
    TFLOAT m_fLivesFlashTime;    // 0x190: the lives counter's flash time
    TFLOAT m_fLivesHolderWidth;    // 0x194
    TFLOAT m_fTokenTextRed;    // 0x198
    TFLOAT m_fTokenTextGreen;    // 0x19C
    TFLOAT m_fTokenTextBlue;    // 0x1A0
    TFLOAT m_fLivesFlashRed;    // 0x1A4
    TFLOAT m_fLivesFlashGreen;    // 0x1A8
    TFLOAT m_fLivesFlashBlue;    // 0x1AC
    TFLOAT m_fLivesFlashSpeed;    // 0x1B0
    TFLOAT m_fLivesPulseSpeed;    // 0x1B4
    TFLOAT m_fLivesPulseMax;    // 0x1B8
    TFLOAT m_fLivesPulseMin;    // 0x1BC
    TFLOAT m_fLivesPulseStop;    // 0x1C0
    TFLOAT m_fWeaponFlashRed;    // 0x1C4
    TFLOAT m_fWeaponFlashGreen;    // 0x1C8
    TFLOAT m_fWeaponFlashBlue;    // 0x1CC
    TFLOAT m_fWeaponFlashDelay;    // 0x1D0
    TFLOAT m_fScrewAlpha;    // 0x1D4: the counter element's values (ANickToonsWorldState passes all three)
    TFLOAT m_fScrewFadeSpeed;    // 0x1D8
    TFLOAT m_fScrewFadeDelay;    // 0x1DC
    TFLOAT m_fScrew0X;    // 0x1E0
    TFLOAT m_fScrew0Y;
    TFLOAT m_fScrew1X;
    TFLOAT m_fScrew1Y;
    TFLOAT m_fScrew2X;
    TFLOAT m_fScrew2Y;
    TFLOAT m_fScrew3X;
    TFLOAT m_fScrew3Y;
    TFLOAT m_fScrew4X;
    TFLOAT m_fScrew4Y;
    TFLOAT m_fScrew5X;
    TFLOAT m_fScrew5Y;
    TFLOAT m_fScrewElementX;
    TFLOAT m_fScrewElementY;
    TFLOAT m_fLowEnergy;    // 0x218: below this share of the maximum the energy bar flashes
    TFLOAT m_fHudLayerWidth;    // 0x21C: the size of the HUD's second root
    TFLOAT m_fHudLayerHeight;    // 0x220
    TFLOAT m_fEnergyFlashTime;    // 0x224: the energy bars' flash interval
    TFLOAT m_fNameFadeDelay;    // 0x228: the character HUD's name position
    TFLOAT m_fNameFadeSpeed;    // 0x22C
    // 0x230: the players' HUD sizes (Jimmy, Timmy, Danny, SpongeBob).
    TFLOAT m_fJimmyNameX;
    TFLOAT m_fJimmyNameY;
    TFLOAT m_fTimmyNameX;
    TFLOAT m_fTimmyNameY;
    TFLOAT m_fDannyNameX;
    TFLOAT m_fDannyNameY;
    TFLOAT m_fBobNameX;
    TFLOAT m_fBobNameY;
};

// The huddata block at AHudData's 0x20: the walk-bar record pointers
// ACamera's HUD elements copy, then the player colour and offset ASandy's
// constructor reads.
class TUnk8019565C20 {
public:
    void *m_pBarX;        // 0x00
    void *m_pBarY;        // 0x04
    void *m_pTextX;        // 0x08
    void *m_pTextY;        // 0x0C
    void *m_pShadowX;        // 0x10
    void *m_pShadowY;        // 0x14
    void *m_pBarWidth;        // 0x18
    void *m_pUnk1C;        // 0x1C
    void *m_pPictureX;        // 0x20
    void *m_pPictureY;        // 0x24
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
    TFLOAT m_fSideOverhangX, m_fSideOverhangY;
    TFLOAT m_fTopOverhangX, m_fTopOverhangY;
    TFLOAT m_fBottomOverhangX, m_fBottomOverhangY;
    TFLOAT m_fUnk18;
    TFLOAT m_fTop; // 0x1C: the message box's distance from the top
    // 0x20..0x28: the save-slot title colour; 0x28 is also the message
    // box's width as a share of the screen's.
    TFLOAT m_fPaddingLeft, m_fPaddingRight, m_fWidthScale;
    TFLOAT m_fUnk2C; // 0x2C: the message box's bottom corners' width scale
    // The message box's background colours (red, green, blue), picked by
    // the message's priority: 0x30 for 0, 0x48 for 1, 0x3C for the others.
    TFLOAT m_fBackRed1, m_fBackGreen1, m_fBackBlue1;
    TFLOAT m_fBackRed2, m_fBackGreen2, m_fBackBlue2;
    TFLOAT m_fBackRed3, m_fBackGreen3, m_fBackBlue3;
    TUINT8 m_aUnk54[4];
    TFLOAT m_fBoxGhostTime; // 0x58: the message time AActorBoxGhost uses
    TFLOAT m_fTriggerTextTime; // 0x5C: how long APropTriggerText shows its message
    TUINT8 m_aUnk60[4]; // 0x60
    TFLOAT m_fTutorialTime;    // 0x64: the question-mark message's time
};

#endif
