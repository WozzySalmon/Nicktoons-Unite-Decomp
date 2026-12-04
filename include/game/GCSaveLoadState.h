#ifndef GAME_GCSAVELOADSTATE_H
#define GAME_GCSAVELOADSTATE_H

#include "game/ANTGameState.h"

class SaveLoadSKU;
class TUnk7F20EFA4;

// A memory-card job state (game/GCSaveLoadState.cpp, 0x78 bytes): it runs
// one step of a save or load operation; SaveLoadSKU::OnUpdate calls Unk27
// until it returns TNULL. The base class shows a question menu over the
// save message box: Unk7F244548, Unk7F244880 and Unk7F244C64 build one
// with two, three or four answers (each answer's text is a locale text,
// or the name of its command when the text is -1), and choosing answer n
// sets m_iChoice to n. The ten jobs are in the files before it
// (game/Unk7F24187C.cpp to game/Unk7F2441E0.cpp).
class GCSaveLoadState : public ANTGameState {
    TDECLARE_CLASS();

public:
    GCSaveLoadState();
    virtual ~GCSaveLoadState();

    // Passes the command to the menu.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    // Runs a step and returns the state to run next (the base class
    // updates the menu and ends).
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
    // Cancels the operation.
    virtual void Unk28();

    // The question menus. a_iSelected is the command of the answer selected
    // first, a_iTitle a locale text shown above the question (-1: none).
    void Unk7F244548(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iSelected,
                     TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2);
    void Unk7F244814(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iSelected, TINT a_iTitle,
                     TINT a_iLabel1, TINT a_iLabel2);
    // The third command isn't stored: its answer's name reads m_iCommand3
    // as it is.
    void Unk7F244880(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                     TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3);
    void Unk7F244BE8(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3, TINT a_iSelected,
                     TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3);
    void Unk7F244C64(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                     TINT a_iCommand4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2,
                     TINT a_iLabel3, TINT a_iLabel4);
    void Unk7F245078(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3, TINT a_iCommand4,
                     TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3,
                     TINT a_iLabel4);

    // The answers' callbacks (called with &m_pSelf): set m_iChoice to 1 to 4
    // and hide the message box.
    static void Unk7F245104(GCSaveLoadState **a_ppState);
    static void Unk7F24512C(GCSaveLoadState **a_ppState);
    static void Unk7F245154(GCSaveLoadState **a_ppState);
    static void Unk7F24517C(GCSaveLoadState **a_ppState);

    // Whether the console's reset button was pressed.
    TBOOL Unk7F24521C();
    // Deletes the menu.
    void Unk7F245244();
    // Puts the message box at the top of the menu.
    void Unk7F2452BC();

    SaveLoadSKU *m_pSKU;           // 0x58
    TINT m_iChoice;                // 0x5C: the answer chosen (0: none yet)
    TINT m_iCommand1;              // 0x60
    TINT m_iCommand2;              // 0x64
    TINT m_iCommand3;              // 0x68
    TINT m_iCommand4;              // 0x6C
    TUnk7F20EFA4 *m_pMenu;         // 0x70
    GCSaveLoadState *m_pSelf;      // 0x74
};

inline void GCSaveLoadState::Unk28() {}

#endif
