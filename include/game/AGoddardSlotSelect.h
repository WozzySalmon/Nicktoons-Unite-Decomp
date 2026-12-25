#ifndef GAME_AGODDARDSLOTSELECT_H
#define GAME_AGODDARDSLOTSELECT_H

#include "game/ANTGameState.h"
#include "game/AGoddardSaveState.h"
#include "game/T2GUIElement.h"
#include "game/AMenuFont.h"
#include "game/ALetterBoxHudElement.h"
#include "toshi/T2Locale.h"
#include "game/ALoadingScreenState.h"
#include "game/ATaggedText.h"
#include "game/AHudData.h"
#include "game/AGUIMenu.h"
#include "game/AApplication.h"

class PPropertyValue;
class T2GUITextureSection;
class ASavePrompt;

class AQuestionDialogState;
class ASaveFile;

// The callback record written by fn_7F1D8838 and passed to fn_7F20F8C4.
class AGoddardSlotCallback {
public:
    class AGoddardSlotSelect *m_pOwner; // 0x0
    TINT m_iIndex;                      // 0x4
};

typedef void (*TUnk7F1D8838CallbackFn)(AGoddardSlotCallback *);
void AddSaveSlotEntry(AGUIMenu *a_pMenu, void *a_p0, TUnk7F1D8838CallbackFn a_pCallback, AGoddardSlotCallback *a_pData) __asm__("AddSaveSlotEntry__8AGUIMenuPC18AGUISaveSlotRecordPFPv_vPv");

// The save-slot selection state of a Goddard game (0x354 bytes). Its code is
// in src/game/AGoddardSlotSelect.cpp. The overrides take their names from
// AGameState; the others are named after their addresses.
class AGoddardSlotSelect : public ANTGameState {
    TDECLARE_CLASS();

public:
    AGoddardSlotSelect();
    virtual ~AGoddardSlotSelect();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnActivate();
    virtual void OnDeactivate();


    void Init(AGoddardSaveState *a_pState, ASaveFile *a_pMemory);
    void ChooseSlot();
    void UpdateEmptySlots();

    TINT m_iAnswer;                    // 0x58
    TINT m_iQuestionAnswer;                 // 0x5C
    ASaveFile *m_pSaveFile;           // 0x60
    TINT m_iSlot;                   // 0x64
    TUINT8 m_aUnk68[0xC0];            // 0x68
    AGoddardSlotCallback m_aCallback[3];      // 0x128
    AGoddardSaveState *m_pState140;   // 0x140
    TINT m_iStep144;                  // 0x144
    AGUIMenu *m_pMenu148;         // 0x148
    T2GUIElement *m_pElement14C;    // 0x14C
    ATaggedText m_oProp150;          // 0x150
    ATaggedText m_oProp1D0;          // 0x1D0
    ATaggedText m_oProp250;          // 0x250
    ATaggedText m_oProp2D0;          // 0x2D0
    TINT m_iSavedSlotState;                   // 0x350
};


#endif
