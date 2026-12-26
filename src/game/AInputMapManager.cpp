// Unit 0x7F0289C8-0x7F02E34C: AInputMapManager (the game's input bindings),
// as in OpenBarnyard's Source/Input/AInputMapManager.cpp. After the class's
// own functions come the out-of-line copies of its container templates, in
// the original's order: each map's tree and map constructor and destructor,
// the input-map vector's members, each map's Begin/End/DeleteNodes/Clear,
// the inserts, the command array and the pushed-map stack.
#include "game/AInputMapManager.h"
#include "toshi/T2Locale.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"
#include "game/ALocaleString.h"

typedef AInputMapManager::DoodadNameMap NameMap;
typedef AInputMapManager::KeyMap KeyMap;
typedef AInputMapManager::CommandMap CommandMap;
typedef NameMap::Tree NameTree;
typedef KeyMap::Tree KeyTree;
typedef CommandMap::Tree CommandTree;
typedef AInputMapManager::InputMapVector InputMapVector;
typedef AInputMapManager::InputMapStack InputMapStack;

// The copies of the template members are defined below, in the game's
// order; declaring them first keeps GCC from writing its own copies.
template <> NameTree::T2RedBlackTree(T2Allocator *);
template <> NameTree::~T2RedBlackTree();
template <> NameMap::T2Map(T2Allocator *);
template <> NameMap::~T2Map();
template <> KeyTree::T2RedBlackTree(T2Allocator *);
template <> KeyTree::~T2RedBlackTree();
template <> KeyMap::T2Map(T2Allocator *);
template <> KeyMap::~T2Map();
template <> CommandTree::T2RedBlackTree(T2Allocator *);
template <> CommandTree::~T2RedBlackTree();
template <> CommandMap::T2Map(T2Allocator *);
template <> CommandMap::~T2Map();
template <> TBOOL InputMapVector::IsEmpty() const;
template <> AInputMap *&InputMapVector::Back();
template <> void InputMapVector::PopBack();
template <> NameMap::Iterator NameMap::Begin();
template <> NameMap::Iterator NameMap::End();
template <> void NameTree::DeleteNodes(NameTree::Iterator *, NameTree::Iterator *);
template <> void NameMap::Clear();
template <> KeyMap::Iterator KeyMap::Begin();
template <> KeyMap::Iterator KeyMap::End();
template <> void KeyTree::DeleteNodes(KeyTree::Iterator *, KeyTree::Iterator *);
template <> void KeyMap::Clear();
template <> CommandMap::Iterator CommandMap::Begin();
template <> CommandMap::Iterator CommandMap::End();
template <> void CommandTree::DeleteNodes(CommandTree::Iterator *, CommandTree::Iterator *);
template <> void CommandMap::Clear();
template <> void InputMapVector::PushBack(AInputMap *const &);
template <> InputMapVector::Iterator InputMapVector::Begin();
template <> InputMapVector::Iterator InputMapVector::End();
template <> CommandTree::Iterator CommandTree::Insert(const CommandMap::Pair &);
template <> CommandMap::Iterator CommandMap::Insert(const TINT &, const AInputMapManager::Command &);
template <> NameTree::Iterator NameTree::Insert(const NameMap::Pair &);
template <> NameMap::Iterator NameMap::Insert(const TINT &, const TPString8 &);
template <> KeyTree::Iterator KeyTree::Insert(const KeyMap::Pair &);
template <> KeyMap::Iterator KeyMap::Insert(const TINT &, const TINT &);
template <> TINT T2DynamicVector<TINT>::Capacity() const;
template <> void T2DynamicVector<TINT>::PushBack(const TINT &);
template <> void InputMapStack::Push(AInputMap *const &);
template <> AInputMap *&InputMapStack::Pop();
template <> TBOOL InputMapStack::IsEmpty() const;
template <> AInputMap *&InputMapStack::Top();

TDEFINE_CLASS(AInputMapManager, TObject, 0x10000, 4);

// The singleton pointer is AInputMapManager::ms_pSingleton, which other units read under that
// name (as AInputMapManager).
template <> AInputMapManager *TSingleton<AInputMapManager>::ms_pSingleton = TNULL;

// The controls file, read by ReadControlsData.
const TCHAR *g_szControlsFile = "Data/Options/Controls_GC.ini";

// "Controls" follows that string in the original's .rodata, and no code
// reads it: a string of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it; what the function was is
// unknown.
static TSTRIPPED const TCHAR *AInputMapManager_StrippedString()
{
    return "Controls";
}

AInputMapManager::AInputMapManager()
    : m_pActiveInputMap(TNULL), m_oDoodadToNameMap(&g_oGlobalAllocator), m_oKeyMap(&g_oGlobalAllocator),
      m_oCommandMap(&g_oGlobalAllocator)
{
    InitGamepadDoodads();
    InitCommandMap();
}

AInputMapManager::~AInputMapManager()
{
    while (!m_InputMaps.IsEmpty()) {
        AInputMap *pMap = m_InputMaps.Back();
        m_InputMaps.PopBack();
        if (pMap)
            delete pMap;
    }
    m_oDoodadToNameMap.Clear();
    m_oKeyMap.Clear();
    m_oCommandMap.Clear();
}

AInputMap *AInputMapManager::FindMap(const TPString8 &a_rName)
{
    InputMapVector::Iterator it;
    for (it = m_InputMaps.Begin(); it != m_InputMaps.End(); ++it) {
        if (it.Value()->m_Name.GetPtr() == a_rName.GetPtr())
            return it.Value();
    }
    return TNULL;
}

TBOOL AInputMapManager::ReadControlsData()
{
    PPropertyReader oReader;
    PProperties oProperties;

    TBOOL bLoaded = oReader.Load(TString8(g_szControlsFile), oProperties, TFALSE);
    if (!bLoaded)
        return TFALSE;

    while (!m_InputMaps.IsEmpty()) {
        AInputMap *pInputMap = m_InputMaps.Back();
        m_InputMaps.PopBack();
        if (pInputMap)
            delete pInputMap;
    }

    for (TQList<PProperty>::Iterator it = oProperties.GetProperties().Begin();
         it != oProperties.GetProperties().End(); ++it) {
        PProperty &rProperty = *it;
        TPString8 strName = rProperty.GetName().GetName();
        AInputMap *pInputMap = new AInputMap(strName);
        pInputMap->LoadFromProperties(*rProperty.GetValue().GetProperties());
        m_InputMaps.PushBack(pInputMap);
    }

    return TTRUE;
}

void AInputMapManager::InitGamepadDoodads()
{
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    T2Locale *pStrings = T2Locale::ms_pSingleton;
    BindDoodad(0x10001, TPString8::Create(pPool, "DPadUp"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_dpad_up));
    BindDoodad(0x10002, TPString8::Create(pPool, "DPadRight"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_dpad_right));
    BindDoodad(0x10003, TPString8::Create(pPool, "DPadDown"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_dpad_down));
    BindDoodad(0x10004, TPString8::Create(pPool, "DPadLeft"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_dpad_left));
    BindDoodad(0x10005, TPString8::Create(pPool, "Select"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_select));
    BindDoodad(0x10006, TPString8::Create(pPool, "Start"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_start));
    BindDoodad(0x10007, TPString8::Create(pPool, "Left Stick Click"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_stick_left));
    BindDoodad(0x10008, TPString8::Create(pPool, "Right Stick Click"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_stick_right));
    BindDoodad(0x10009, TPString8::Create(pPool, "Context1"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_context_1));
    BindDoodad(0x1000A, TPString8::Create(pPool, "Context2"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_context_2));
    BindDoodad(0x1000B, TPString8::Create(pPool, "Context3"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_context_3));
    BindDoodad(0x1000C, TPString8::Create(pPool, "Context4"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_context_4));
    BindDoodad(0x1000D, TPString8::Create(pPool, "L1"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_shoulder_left_1));
    BindDoodad(0x1000E, TPString8::Create(pPool, "L2"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_shoulder_left_2));
    BindDoodad(0x1000F, TPString8::Create(pPool, "R1"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_shoulder_right_1));
    BindDoodad(0x10010, TPString8::Create(pPool, "R2"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_button_shoulder_right_2));
    BindDoodad(0x10011, TPString8::Create(pPool, "Left Stick Up"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_left_up));
    BindDoodad(0x10012, TPString8::Create(pPool, "Left Stick Right"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_left_right));
    BindDoodad(0x10013, TPString8::Create(pPool, "Left Stick Down"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_left_down));
    BindDoodad(0x10014, TPString8::Create(pPool, "Left Stick Left"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_left_left));
    BindDoodad(0x10015, TPString8::Create(pPool, "Right Stick Up"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_right_up));
    BindDoodad(0x10016, TPString8::Create(pPool, "Right Stick Right"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_right_right));
    BindDoodad(0x10017, TPString8::Create(pPool, "Right Stick Down"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_right_down));
    BindDoodad(0x10018, TPString8::Create(pPool, "Right Stick Left"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtbtn_stick_right_left));
    BindDoodad(0x1001B, TPString8::Create(pPool, "Virtual DPad Stick"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_virtstk_dpad));
    BindDoodad(0x10019, TPString8::Create(pPool, "Left Stick"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_stick_left));
    BindDoodad(0x1001A, TPString8::Create(pPool, "Right Stick"), (TINT)pStrings->GetString(ALocaleString::ControllerInput_stick_right));
}

void AInputMapManager::InitCommandMap()
{
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    T2Locale *pStrings = T2Locale::ms_pSingleton;
    m_oCommandMap.Insert(-1, Command(TPString8::Create(pPool, "Unknown"), 0, 0x0));
    m_oCommandMap.Insert(0, Command(TPString8(TNULL), 0, 0x0));
    m_oCommandMap.Insert(1, Command(TPString8::Create(pPool, "OK"), (TINT)pStrings->GetString(ALocaleString::InputCommand_OK), 0x1D));
    m_oCommandMap.Insert(2, Command(TPString8::Create(pPool, "Cancel"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Cancel), 0x1D));
    m_oCommandMap.Insert(3, Command(TPString8::Create(pPool, "Retry"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Retry), 0x1D));
    m_oCommandMap.Insert(4, Command(TPString8::Create(pPool, "Back"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Back), 0x1D));
    m_oCommandMap.Insert(5, Command(TPString8::Create(pPool, "Close"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Close), 0x1D));
    m_oCommandMap.Insert(6, Command(TPString8::Create(pPool, "Quit"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Quit), 0x1D));
    m_oCommandMap.Insert(7, Command(TPString8::Create(pPool, "Start"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Start), 0x1D));
    m_oCommandMap.Insert(8, Command(TPString8::Create(pPool, "Select"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Select), 0x1D));
    m_oCommandMap.Insert(10, Command(TPString8::Create(pPool, "Yes"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Yes), 0x1D));
    m_oCommandMap.Insert(11, Command(TPString8::Create(pPool, "No"), (TINT)pStrings->GetString(ALocaleString::InputCommand_No), 0x1D));
    m_oCommandMap.Insert(12, Command(TPString8::Create(pPool, "Restart"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Restart), 0x1D));
    m_oCommandMap.Insert(13, Command(TPString8::Create(pPool, "Leave"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Leave), 0x1D));
    m_oCommandMap.Insert(14, Command(TPString8::Create(pPool, "Save"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Save), 0x1D));
    m_oCommandMap.Insert(15, Command(TPString8::Create(pPool, "Move"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Move), 0x1D));
    m_oCommandMap.Insert(16, Command(TPString8::Create(pPool, "Up"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Up), 0x1B));
    m_oCommandMap.Insert(17, Command(TPString8::Create(pPool, "Down"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Down), 0x1B));
    m_oCommandMap.Insert(18, Command(TPString8::Create(pPool, "Left"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Left), 0x1B));
    m_oCommandMap.Insert(19, Command(TPString8::Create(pPool, "Right"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Right), 0x1B));
    m_oCommandMap.Insert(20, Command(TPString8::Create(pPool, "Forward"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Forward), 0x1D));
    m_oCommandMap.Insert(21, Command(TPString8::Create(pPool, "SuperSpeed_Forward_Debug"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SuperSpeed_Forward_Debug), 0x1F));
    m_oCommandMap.Insert(22, Command(TPString8::Create(pPool, "Backward"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Backward), 0x1D));
    m_oCommandMap.Insert(23, Command(TPString8::Create(pPool, "ZoomIn"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ZoomIn), 0x1F));
    m_oCommandMap.Insert(24, Command(TPString8::Create(pPool, "ZoomOut"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ZoomOut), 0x1F));
    m_oCommandMap.Insert(25, Command(TPString8::Create(pPool, "Look"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Look), 0x1D));
    m_oCommandMap.Insert(26, Command(TPString8::Create(pPool, "LookUp"), (TINT)pStrings->GetString(ALocaleString::InputCommand_LookUp), 0x1D));
    m_oCommandMap.Insert(27, Command(TPString8::Create(pPool, "LookDown"), (TINT)pStrings->GetString(ALocaleString::InputCommand_LookDown), 0x1D));
    m_oCommandMap.Insert(28, Command(TPString8::Create(pPool, "LookLeft"), (TINT)pStrings->GetString(ALocaleString::InputCommand_LookLeft), 0x1D));
    m_oCommandMap.Insert(29, Command(TPString8::Create(pPool, "LookRight"), (TINT)pStrings->GetString(ALocaleString::InputCommand_LookRight), 0x1D));
    m_oCommandMap.Insert(30, Command(TPString8::Create(pPool, "Context1"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Context1), 0x1D));
    m_oCommandMap.Insert(31, Command(TPString8::Create(pPool, "Context2"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Context2), 0x1D));
    m_oCommandMap.Insert(32, Command(TPString8::Create(pPool, "Context3"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Context3), 0x1D));
    m_oCommandMap.Insert(33, Command(TPString8::Create(pPool, "Context4"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Context4), 0x1D));
    m_oCommandMap.Insert(40, Command(TPString8::Create(pPool, "Menu"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Menu), 0x1D));
    m_oCommandMap.Insert(41, Command(TPString8::Create(pPool, "DebugMenu"), (TINT)pStrings->GetString(ALocaleString::InputCommand_DebugMenu), 0x1D));
    m_oCommandMap.Insert(42, Command(TPString8::Create(pPool, "Console"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Console), 0x1D));
    m_oCommandMap.Insert(43, Command(TPString8::Create(pPool, "PickUpPlayer"), (TINT)pStrings->GetString(ALocaleString::InputCommand_PickUpPlayer), 0x19));
    m_oCommandMap.Insert(44, Command(TPString8::Create(pPool, "GodMode"), (TINT)pStrings->GetString(ALocaleString::InputCommand_GodMode), 0x19));
    m_oCommandMap.Insert(45, Command(TPString8::Create(pPool, "SuperWeapons"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SuperWeapons), 0x19));
    m_oCommandMap.Insert(46, Command(TPString8::Create(pPool, "Interact"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Interact), 0x1B));
    m_oCommandMap.Insert(48, Command(TPString8::Create(pPool, "Jump"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Jump), 0x1F));
    m_oCommandMap.Insert(47, Command(TPString8::Create(pPool, "Shoot"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Shoot), 0x1F));
    m_oCommandMap.Insert(49, Command(TPString8::Create(pPool, "Speed"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Speed), 0x1D));
    m_oCommandMap.Insert(50, Command(TPString8::Create(pPool, "Brake"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Brake), 0x1D));
    m_oCommandMap.Insert(51, Command(TPString8::Create(pPool, "Accelerator"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Accelerator), 0x1D));
    m_oCommandMap.Insert(34, Command(TPString8::Create(pPool, "SelectUp"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectUp), 0x1D));
    m_oCommandMap.Insert(35, Command(TPString8::Create(pPool, "SelectDown"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectDown), 0x1D));
    m_oCommandMap.Insert(36, Command(TPString8::Create(pPool, "SelectLeft"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectLeft), 0x1D));
    m_oCommandMap.Insert(37, Command(TPString8::Create(pPool, "SelectRight"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectRight), 0x1D));
    m_oCommandMap.Insert(38, Command(TPString8::Create(pPool, "SelectPrevious"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectPrevious), 0x1D));
    m_oCommandMap.Insert(39, Command(TPString8::Create(pPool, "SelectNext"), (TINT)pStrings->GetString(ALocaleString::InputCommand_SelectNext), 0x1D));
    m_oCommandMap.Insert(53, Command(TPString8::Create(pPool, "ElevateCameraCW"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ElevateCameraCW), 0x1D));
    m_oCommandMap.Insert(52, Command(TPString8::Create(pPool, "ElevateCameraCCW"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ElevateCameraCCW), 0x1D));
    m_oCommandMap.Insert(54, Command(TPString8::Create(pPool, "RotateCameraCW"), (TINT)pStrings->GetString(ALocaleString::InputCommand_RotateCameraCW), 0x1D));
    m_oCommandMap.Insert(55, Command(TPString8::Create(pPool, "RotateCamera"), (TINT)pStrings->GetString(ALocaleString::InputCommand_RotateCamera), 0x1D));
    m_oCommandMap.Insert(56, Command(TPString8::Create(pPool, "RotateCameraCCW"), (TINT)pStrings->GetString(ALocaleString::InputCommand_RotateCameraCCW), 0x1D));
    m_oCommandMap.Insert(57, Command(TPString8::Create(pPool, "ActivateChar"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ActivateChar), 0x19));
    m_oCommandMap.Insert(58, Command(TPString8::Create(pPool, "ChangeChar"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ChangeChar), 0x1F));
    m_oCommandMap.Insert(59, Command(TPString8::Create(pPool, "Defend"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Defend), 0x1B));
    m_oCommandMap.Insert(60, Command(TPString8::Create(pPool, "WeaponNext"), (TINT)pStrings->GetString(ALocaleString::InputCommand_WeaponNext), 0x1B));
    m_oCommandMap.Insert(61, Command(TPString8::Create(pPool, "WeaponPrevious"), (TINT)pStrings->GetString(ALocaleString::InputCommand_WeaponPrevious), 0x1B));
    m_oCommandMap.Insert(62, Command(TPString8::Create(pPool, "Team"), (TINT)pStrings->GetString(ALocaleString::InputCommand_Team), 0x1B));
    m_oCommandMap.Insert(63, Command(TPString8::Create(pPool, "ExtraInfo"), (TINT)pStrings->GetString(ALocaleString::InputCommand_ExtraInfo), 0x19));
    m_oCommandMap.Insert(64, Command(TPString8::Create(pPool, "CUSTOM COMMAND"), 0, 0x0));
}

void AInputMapManager::BindDoodad(Doodad a_iDoodad, TPString8 a_oName, TINT a_iAction)
{
    m_oDoodadToNameMap.Insert(a_iDoodad, a_oName);
    m_oKeyMap.Insert(a_iDoodad, a_iAction);
}

TBOOL AInputMapManager::FindAction(Doodad a_iDoodad, TINT &a_rAction)
{
    KeyMap::Iterator it;
    it = m_oKeyMap.Find(a_iDoodad);

    if (it != m_oKeyMap.End()) {
        a_rAction = it->m_Second;
        return TTRUE;
    }

    a_rAction = 0;
    return TFALSE;
}

TBOOL AInputMapManager::GetCommandLocalisedName(TINT a_iCommand, const TWCHAR *&a_rwszOutName)
{
    CommandMap::Iterator it;
    it = m_oCommandMap.Find(a_iCommand);
    const TWCHAR *pwszName = TNULL;

    if (it != m_oCommandMap.End()) {
        Command oCommand = it->m_Second;
        pwszName = (const TWCHAR *)oCommand.m_iCode;
        a_rwszOutName = pwszName;
        return TTRUE;
    }

    a_rwszOutName = pwszName;
    return TFALSE;
}

TINT AInputMapManager::GetCommandCode(const TPString8 &a_rName)
{
    CommandMap::Iterator it;
    for (it = m_oCommandMap.Begin(); it != m_oCommandMap.End(); ++it) {
        if (it->GetSecond().m_Name == a_rName)
            return it->m_First;
    }
    return -1;
}

AInputMapManager::Doodad AInputMapManager::GetDoodadFromKey(const TPString8 &a_rName)
{
    DoodadNameMap::Iterator it;
    for (it = m_oDoodadToNameMap.Begin(); it != m_oDoodadToNameMap.End(); ++it) {
        if (it->GetSecond() == a_rName)
            return it->m_First;
    }
    return -1;
}

TINT AInputMapManager::GetCommandDoodad(TINT a_iCommand) const
{
    return m_pActiveInputMap->GetCommandDoodad(a_iCommand);
}

void AInputMapManager::SetActiveInputMap(AInputMap *a_pInputMap)
{
    m_pActiveInputMap = a_pInputMap;
}

void AInputMapManager::GetEventCommands(const TInputInterface::InputEvent *a_pEvent, AInputCommandArray &a_rCommands)
{
    a_rCommands.Clear();
    TUINT32 uiEventFlag = 1 << a_pEvent->m_eEventType;

    if (m_pActiveInputMap) {
        AInputMap::CommandMap::Iterator it = m_pActiveInputMap->m_DoodadToCommandMap.FindLast(a_pEvent->m_iDoodad);
        AInputMap::CommandMap::Iterator end = m_pActiveInputMap->m_DoodadToCommandMap.End();

        while (it != end) {
            TINT iCommand = it->m_iCommand;
            CommandMap::Iterator itCommand = m_oCommandMap.Find(iCommand);

            TBOOL bAllowed = itCommand != m_oCommandMap.End() && (itCommand->GetSecond().m_iEventType & uiEventFlag);
            if (bAllowed) {
                if (a_rCommands.Size() < a_rCommands.Capacity()) {
                    TINT iNewCommand = it->m_iCommand;
                    a_rCommands.PushBack(iNewCommand);
                }
            }

            it = m_pActiveInputMap->m_DoodadToCommandMap.FindNext(it.GetNode(), a_pEvent->m_iDoodad);
        }
    }
}

void AInputMapManager::PushInputMap(AInputMap *a_pInputMap)
{
    m_oPushedInputMaps.Push(a_pInputMap);
    SetActiveInputMap(a_pInputMap);
}

AInputMap *AInputMapManager::PopInputMap()
{
    AInputMap *pMap = m_oPushedInputMaps.Pop();
    if (m_oPushedInputMaps.IsEmpty() == TTRUE)
        SetActiveInputMap(TNULL);
    else
        SetActiveInputMap(m_oPushedInputMaps.Top());
    return pMap;
}

// ---------------------------------------------------------------------------
// The container templates' copies
// ---------------------------------------------------------------------------

template <> NameTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> NameTree::~T2RedBlackTree()
{
}

template <> NameMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> NameMap::~T2Map()
{
}

template <> KeyTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> KeyTree::~T2RedBlackTree()
{
}

template <> KeyMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> KeyMap::~T2Map()
{
}

template <> CommandTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> CommandTree::~T2RedBlackTree()
{
}

template <> CommandMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> CommandMap::~T2Map()
{
}

template <> TBOOL InputMapVector::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <> AInputMap *&InputMapVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <> void InputMapVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <> NameMap::Iterator NameMap::Begin()
{
    return Tree::Begin();
}

template <> NameMap::Iterator NameMap::End()
{
    return Tree::End();
}

template <> void NameTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.m_pNode;
        ++it;
        Delete(pNode);
    }
}

template <> void NameMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <> KeyMap::Iterator KeyMap::Begin()
{
    return Tree::Begin();
}

template <> KeyMap::Iterator KeyMap::End()
{
    return Tree::End();
}

template <> void KeyTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.m_pNode;
        ++it;
        Delete(pNode);
    }
}

template <> void KeyMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <> CommandMap::Iterator CommandMap::Begin()
{
    return Tree::Begin();
}

template <> CommandMap::Iterator CommandMap::End()
{
    return Tree::End();
}

template <> void CommandTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.m_pNode;
        ++it;
        Delete(pNode);
    }
}

template <> void CommandMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <> void InputMapVector::PushBack(AInputMap *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> InputMapVector::Iterator InputMapVector::Begin()
{
    return Iterator(0, this);
}

template <> InputMapVector::Iterator InputMapVector::End()
{
    return Iterator(m_iNumElements, this);
}

template <> CommandTree::Iterator CommandTree::Insert(const CommandMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(CommandMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || CommandMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> CommandMap::Iterator CommandMap::Insert(const TINT &a_rKey, const AInputMapManager::Command &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}

template <> NameTree::Iterator NameTree::Insert(const NameMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(NameMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || NameMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> NameMap::Iterator NameMap::Insert(const TINT &a_rKey, const TPString8 &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}

template <> KeyTree::Iterator KeyTree::Insert(const KeyMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(KeyMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || KeyMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> KeyMap::Iterator KeyMap::Insert(const TINT &a_rKey, const TINT &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}

template <> TINT T2DynamicVector<TINT>::Capacity() const
{
    return m_iAllocSize;
}

template <> void T2DynamicVector<TINT>::PushBack(const TINT &a_rItem)
{
    Grow(1, sizeof(TINT));
    TINT *pElement = (TINT *)(m_iNumElements * sizeof(TINT) + (TUINT)m_poElements);
    if (pElement != TNULL)
        *pElement = a_rItem;
    m_iNumElements++;
}

template <> void InputMapStack::Push(AInputMap *const &a_rItem)
{
    m_iTop++;
    if (m_iTop < 20)
        m_aItems[m_iTop] = a_rItem;
}

template <> AInputMap *&InputMapStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return m_aItems[m_iTop];
}

template <> TBOOL InputMapStack::IsEmpty() const
{
    return m_iTop == 0;
}

template <> AInputMap *&InputMapStack::Top()
{
    return m_aItems[m_iTop];
}
