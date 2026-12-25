#ifndef GAME_ALOADINGSCREENSTATE_H
#define GAME_ALOADINGSCREENSTATE_H

#include "toshi/TDList.h"
#include "toshi/TSingleton.h"
#include "toshi/T2DList.h"
#include "game/ANTGameState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AJoinManager.h"
class ALevelWorld;
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/T2GUITextBox.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "toshi/TFileStream.h"
#include "game/TLevelEntry.h"

// Placeholders for the objects the loading screen uses. They are named
// after their instance pointers or the functions that build them.

// The 0x50 bytes copied from the source state into the loading screen.
struct ALoadingScreenParams {
    TUINT32 m_aWords[0x14];
};

// The 0x568-byte world (ALevelWorld) is in game/ALevelWorld.h.

// The state created from the class at ALoadingScreenState+0xB0: its
// constructor leaves +0x58 clear, and OnUpdate puts the old world there.
class ANextWorldStateView : public TObject {
public:
    TUINT8 m_aUnk04[0x54];
    ALevelWorld *m_pOldWorld; // 0x58
};

// The GUI system is ALetterBoxHudElement.h's AGUISystemView.

// The texture record manager (AApplication.cpp's ATextureLibraryManager, 0x1C bytes).
// TSingleton is its base (the empty base takes the first 4 bytes): the
// constructor stores the singleton before the lists are set up.
class ATextureLibrary;
class AT2TextureNode;
class TTextureLibrary;
class ATextureLibraryManager : public TSingleton<ATextureLibraryManager> {
public:
    ATextureLibraryManager();
    ~ATextureLibraryManager();
    void Init();
    void DeleteFreeRecords();
    TINT LoadLibrary(const TCHAR *a_szName);
    // Unloads a library loaded by LoadLibrary (the handle is its record).
    void UnloadLibrary(TINT a_iLibrary);
    // Looks a name up in its tables (ATextureLibraryManager::FindTexture), used by AGUITextureFactory.
    ATextureLibrary *FindTexture(const TCHAR *a_szName);
    ATextureLibrary *FindTexture(const TString8 &a_rName) { return FindTexture(a_rName.m_pBuffer); }
    void *RegisterLibrary(TTRB *a_pTRB);

    T2DList<AT2TextureNode> m_oActive;  // 0x4: the texture records in use
    T2DList<AT2TextureNode> m_oFree;    // 0xC: unused records (0x400 are made by Init)
    T2DList<TTextureLibrary> m_oLibraries; // 0x14: the loaded texture libraries
};

// The font used for the loading messages.
class ALargeFont {
public:
    TFLOAT GetWidth(const void *a_pString, TFLOAT a_fScale) __asm__("GetTextWidth__9T2GUIFontPCUsf");
    void SetUpText(const void *a_pUnk, TFLOAT a_fUnk) __asm__("SetUpText__14AGUIFadingTextiPCUsf");

    static ALargeFont *ms_pSingleton __asm__("g_pLargeFont");
};

// The text table is T2Locale.h's T2Locale.

class AMainThreadJob;

// The main-thread job queue and its file stream (AApplication.cpp's
// AAssetStreaming). A TSingleton: the constructor stores the pointer
// (lbl_80195F10) first, the destructor clears it after the members.
class AAssetStreaming : public TSingleton<AAssetStreaming> {
public:
    AAssetStreaming();
    ~AAssetStreaming();
    void RunJobs();
    TBOOL HasJobs();
    void AddActiveJob(T2GenericDList::Node *a_pNode);
    void AddPendingJob(T2GenericDList::Node *a_pNode);
    static TBOOL IsListEmpty(T2GenericDList *a_pList);
    static T2GenericDList::Node *PopListFront(T2GenericDList *a_pList);
    static void PushListBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode);
    static void PushPendingBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode);

    // 0x00: the empty TSingleton base still takes 4 bytes
    T2DList<AMainThreadJob> m_ActiveJobs; // 0x04
    T2DList<AMainThreadJob> m_PendingJobs; // 0x0C
    AMainThreadJob *m_pCurrentJob; // 0x14
    TFileStream m_FileStream; // 0x18
    void *m_pUnk410;
    TINT m_iCancelled;
};

// AJoinManager is declared in include/game/AJoinManager.h.

// The state controller is AApplication.h's AGameStateController.

// T2GUITextureSection (the record of the texture table) is in game/T2GUITextureSection.h
// and the picture T2GUIRectangle in game/T2GUIRectangle.h.

// T2GUITextBox is in game/T2GUITextBox.h.

void PrintLoadingTimes(void *a_pWorld) __asm__("PrintLoadingTimes__11ALevelWorld");
void TMath_Clip(TFLOAT &a_rfValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("Clip__5TMathRfff");
void Create(void *a_pElement, TFLOAT a_f0, TFLOAT a_f1) __asm__("Create__14T2GUIRectangleff");
void SetMaterial(void *a_pElement, void *a_pEntry) __asm__("SetMaterial__14T2GUIRectanglePC19T2GUITextureSection");
void SetUV(void *a_pElement, void *a_p0, void *a_p1, void *a_p2, void *a_p3) __asm__("SetUV__14T2GUIRectanglePC8TVector2N31");
void T2GUITextBox_SetFont(void *a_pElement, void *a_pFont, TFLOAT a_fScale) __asm__("SetFont__12T2GUITextBoxPvf");
TFLOAT T2GUIFont_GetTextWidth(void *a_pFont, const void *a_pString, TFLOAT a_fScale) __asm__("GetTextWidth__9T2GUIFontPCUsf");
T2GUITextureSection *T2GUITextureSectionManager_GetTextureSection(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");
void T2GUITextureSectionManager_UpdateMaterials() __asm__("UpdateMaterials__26T2GUITextureSectionManager");
TFLOAT T2GUIFont_GetLineHeight(void *a_pFont) __asm__("GetLineHeight__9T2GUIFont");

// The loading screen (0xE0 bytes). The new functions keep their addresses'
// names except for the overrides, which take their names from AGameState.
// The code is in src/game/ALoadingScreenState.cpp.
class ALoadingScreenState : public ANTGameState {
    TDECLARE_CLASS();

public:
    ALoadingScreenState() TSTRIPPED;
    ALoadingScreenState(void *a_pUnk, TINT a_iUnkAC, TClass *a_pClass);
    virtual ~ALoadingScreenState();

    virtual TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pEvent);
    virtual void OnInsertion();
    virtual void OnRemoval();
    void SetProgress(TFLOAT a_fDeltaTime);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnActivate();
    virtual void OnDeactivate();

    ALevelWorld *m_pLevelWorld;         // 0x58
    ALoadingScreenParams m_oLoadParams;           // 0x5C
    TINT m_iCreatesPlayers;                      // 0xAC
    TClass *m_pNextClass;                 // 0xB0
    AGUIBackdrop *m_pBackdrop;         // 0xB4
    T2GUIRectangle *m_pIcon1;         // 0xB8
    T2GUIRectangle *m_pIconBC;         // 0xBC
    T2GUIRectangle *m_pIcon2;         // 0xC0
    TINT m_iTextureLibrary;                      // 0xC4
    T2GUITextureSection *m_pIconSection;   // 0xC8
    T2GUITextureSection *m_pEntryCC;   // 0xCC: the first icon's texture section
    T2GUITextBox *m_pNameText;         // 0xD0
    T2GUITextBox *m_pHintText;         // 0xD4
    TINT m_iSavedFlag;                      // 0xD8
    TINT m_iSavedJoinMode;                      // 0xDC
};

inline ALoadingScreenState::ALoadingScreenState()
{
    m_pNextClass = TNULL;
}

#endif
