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

extern T2GlobalAllocator g_oGlobalAllocator;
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
// name (as AInputMapManagerView).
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
    BindDoodad(0x10001, TPString8::Create(pPool, "DPadUp"), (TINT)pStrings->GetString(0x39D));
    BindDoodad(0x10002, TPString8::Create(pPool, "DPadRight"), (TINT)pStrings->GetString(0x39E));
    BindDoodad(0x10003, TPString8::Create(pPool, "DPadDown"), (TINT)pStrings->GetString(0x39F));
    BindDoodad(0x10004, TPString8::Create(pPool, "DPadLeft"), (TINT)pStrings->GetString(0x3A0));
    BindDoodad(0x10005, TPString8::Create(pPool, "Select"), (TINT)pStrings->GetString(0x3A1));
    BindDoodad(0x10006, TPString8::Create(pPool, "Start"), (TINT)pStrings->GetString(0x3A2));
    BindDoodad(0x10007, TPString8::Create(pPool, "Left Stick Click"), (TINT)pStrings->GetString(0x3A3));
    BindDoodad(0x10008, TPString8::Create(pPool, "Right Stick Click"), (TINT)pStrings->GetString(0x3A4));
    BindDoodad(0x10009, TPString8::Create(pPool, "Context1"), (TINT)pStrings->GetString(0x3A5));
    BindDoodad(0x1000A, TPString8::Create(pPool, "Context2"), (TINT)pStrings->GetString(0x3A6));
    BindDoodad(0x1000B, TPString8::Create(pPool, "Context3"), (TINT)pStrings->GetString(0x3A7));
    BindDoodad(0x1000C, TPString8::Create(pPool, "Context4"), (TINT)pStrings->GetString(0x3A8));
    BindDoodad(0x1000D, TPString8::Create(pPool, "L1"), (TINT)pStrings->GetString(0x3A9));
    BindDoodad(0x1000E, TPString8::Create(pPool, "L2"), (TINT)pStrings->GetString(0x3AA));
    BindDoodad(0x1000F, TPString8::Create(pPool, "R1"), (TINT)pStrings->GetString(0x3AB));
    BindDoodad(0x10010, TPString8::Create(pPool, "R2"), (TINT)pStrings->GetString(0x3AC));
    BindDoodad(0x10011, TPString8::Create(pPool, "Left Stick Up"), (TINT)pStrings->GetString(0x3AD));
    BindDoodad(0x10012, TPString8::Create(pPool, "Left Stick Right"), (TINT)pStrings->GetString(0x3AE));
    BindDoodad(0x10013, TPString8::Create(pPool, "Left Stick Down"), (TINT)pStrings->GetString(0x3AF));
    BindDoodad(0x10014, TPString8::Create(pPool, "Left Stick Left"), (TINT)pStrings->GetString(0x3B0));
    BindDoodad(0x10015, TPString8::Create(pPool, "Right Stick Up"), (TINT)pStrings->GetString(0x3B1));
    BindDoodad(0x10016, TPString8::Create(pPool, "Right Stick Right"), (TINT)pStrings->GetString(0x3B2));
    BindDoodad(0x10017, TPString8::Create(pPool, "Right Stick Down"), (TINT)pStrings->GetString(0x3B3));
    BindDoodad(0x10018, TPString8::Create(pPool, "Right Stick Left"), (TINT)pStrings->GetString(0x3B4));
    BindDoodad(0x1001B, TPString8::Create(pPool, "Virtual DPad Stick"), (TINT)pStrings->GetString(0x3B7));
    BindDoodad(0x10019, TPString8::Create(pPool, "Left Stick"), (TINT)pStrings->GetString(0x3B5));
    BindDoodad(0x1001A, TPString8::Create(pPool, "Right Stick"), (TINT)pStrings->GetString(0x3B6));
}

void AInputMapManager::InitCommandMap()
{
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    T2Locale *pStrings = T2Locale::ms_pSingleton;
    m_oCommandMap.Insert(-1, Command(TPString8::Create(pPool, "Unknown"), 0, 0x0));
    m_oCommandMap.Insert(0, Command(TPString8(TNULL), 0, 0x0));
    m_oCommandMap.Insert(1, Command(TPString8::Create(pPool, "OK"), (TINT)pStrings->GetString(0x0), 0x1D));
    m_oCommandMap.Insert(2, Command(TPString8::Create(pPool, "Cancel"), (TINT)pStrings->GetString(0x1), 0x1D));
    m_oCommandMap.Insert(3, Command(TPString8::Create(pPool, "Retry"), (TINT)pStrings->GetString(0x2), 0x1D));
    m_oCommandMap.Insert(4, Command(TPString8::Create(pPool, "Back"), (TINT)pStrings->GetString(0x3), 0x1D));
    m_oCommandMap.Insert(5, Command(TPString8::Create(pPool, "Close"), (TINT)pStrings->GetString(0x4), 0x1D));
    m_oCommandMap.Insert(6, Command(TPString8::Create(pPool, "Quit"), (TINT)pStrings->GetString(0x5), 0x1D));
    m_oCommandMap.Insert(7, Command(TPString8::Create(pPool, "Start"), (TINT)pStrings->GetString(0x6), 0x1D));
    m_oCommandMap.Insert(8, Command(TPString8::Create(pPool, "Select"), (TINT)pStrings->GetString(0x7), 0x1D));
    m_oCommandMap.Insert(10, Command(TPString8::Create(pPool, "Yes"), (TINT)pStrings->GetString(0x8), 0x1D));
    m_oCommandMap.Insert(11, Command(TPString8::Create(pPool, "No"), (TINT)pStrings->GetString(0x9), 0x1D));
    m_oCommandMap.Insert(12, Command(TPString8::Create(pPool, "Restart"), (TINT)pStrings->GetString(0xA), 0x1D));
    m_oCommandMap.Insert(13, Command(TPString8::Create(pPool, "Leave"), (TINT)pStrings->GetString(0xB), 0x1D));
    m_oCommandMap.Insert(14, Command(TPString8::Create(pPool, "Save"), (TINT)pStrings->GetString(0xC), 0x1D));
    m_oCommandMap.Insert(15, Command(TPString8::Create(pPool, "Move"), (TINT)pStrings->GetString(0xF), 0x1D));
    m_oCommandMap.Insert(16, Command(TPString8::Create(pPool, "Up"), (TINT)pStrings->GetString(0xD), 0x1B));
    m_oCommandMap.Insert(17, Command(TPString8::Create(pPool, "Down"), (TINT)pStrings->GetString(0xE), 0x1B));
    m_oCommandMap.Insert(18, Command(TPString8::Create(pPool, "Left"), (TINT)pStrings->GetString(0x10), 0x1B));
    m_oCommandMap.Insert(19, Command(TPString8::Create(pPool, "Right"), (TINT)pStrings->GetString(0x11), 0x1B));
    m_oCommandMap.Insert(20, Command(TPString8::Create(pPool, "Forward"), (TINT)pStrings->GetString(0x12), 0x1D));
    m_oCommandMap.Insert(21, Command(TPString8::Create(pPool, "SuperSpeed_Forward_Debug"), (TINT)pStrings->GetString(0x36), 0x1F));
    m_oCommandMap.Insert(22, Command(TPString8::Create(pPool, "Backward"), (TINT)pStrings->GetString(0x13), 0x1D));
    m_oCommandMap.Insert(23, Command(TPString8::Create(pPool, "ZoomIn"), (TINT)pStrings->GetString(0x19), 0x1F));
    m_oCommandMap.Insert(24, Command(TPString8::Create(pPool, "ZoomOut"), (TINT)pStrings->GetString(0x1A), 0x1F));
    m_oCommandMap.Insert(25, Command(TPString8::Create(pPool, "Look"), (TINT)pStrings->GetString(0x1B), 0x1D));
    m_oCommandMap.Insert(26, Command(TPString8::Create(pPool, "LookUp"), (TINT)pStrings->GetString(0x1C), 0x1D));
    m_oCommandMap.Insert(27, Command(TPString8::Create(pPool, "LookDown"), (TINT)pStrings->GetString(0x1D), 0x1D));
    m_oCommandMap.Insert(28, Command(TPString8::Create(pPool, "LookLeft"), (TINT)pStrings->GetString(0x1E), 0x1D));
    m_oCommandMap.Insert(29, Command(TPString8::Create(pPool, "LookRight"), (TINT)pStrings->GetString(0x1F), 0x1D));
    m_oCommandMap.Insert(30, Command(TPString8::Create(pPool, "Context1"), (TINT)pStrings->GetString(0x20), 0x1D));
    m_oCommandMap.Insert(31, Command(TPString8::Create(pPool, "Context2"), (TINT)pStrings->GetString(0x21), 0x1D));
    m_oCommandMap.Insert(32, Command(TPString8::Create(pPool, "Context3"), (TINT)pStrings->GetString(0x22), 0x1D));
    m_oCommandMap.Insert(33, Command(TPString8::Create(pPool, "Context4"), (TINT)pStrings->GetString(0x23), 0x1D));
    m_oCommandMap.Insert(40, Command(TPString8::Create(pPool, "Menu"), (TINT)pStrings->GetString(0x2A), 0x1D));
    m_oCommandMap.Insert(41, Command(TPString8::Create(pPool, "DebugMenu"), (TINT)pStrings->GetString(0x2C), 0x1D));
    m_oCommandMap.Insert(42, Command(TPString8::Create(pPool, "Console"), (TINT)pStrings->GetString(0x2B), 0x1D));
    m_oCommandMap.Insert(43, Command(TPString8::Create(pPool, "PickUpPlayer"), (TINT)pStrings->GetString(0x2D), 0x19));
    m_oCommandMap.Insert(44, Command(TPString8::Create(pPool, "GodMode"), (TINT)pStrings->GetString(0x2E), 0x19));
    m_oCommandMap.Insert(45, Command(TPString8::Create(pPool, "SuperWeapons"), (TINT)pStrings->GetString(0x2F), 0x19));
    m_oCommandMap.Insert(46, Command(TPString8::Create(pPool, "Interact"), (TINT)pStrings->GetString(0x30), 0x1B));
    m_oCommandMap.Insert(48, Command(TPString8::Create(pPool, "Jump"), (TINT)pStrings->GetString(0x35), 0x1F));
    m_oCommandMap.Insert(47, Command(TPString8::Create(pPool, "Shoot"), (TINT)pStrings->GetString(0x31), 0x1F));
    m_oCommandMap.Insert(49, Command(TPString8::Create(pPool, "Speed"), (TINT)pStrings->GetString(0x34), 0x1D));
    m_oCommandMap.Insert(50, Command(TPString8::Create(pPool, "Brake"), (TINT)pStrings->GetString(0x33), 0x1D));
    m_oCommandMap.Insert(51, Command(TPString8::Create(pPool, "Accelerator"), (TINT)pStrings->GetString(0x32), 0x1D));
    m_oCommandMap.Insert(34, Command(TPString8::Create(pPool, "SelectUp"), (TINT)pStrings->GetString(0x24), 0x1D));
    m_oCommandMap.Insert(35, Command(TPString8::Create(pPool, "SelectDown"), (TINT)pStrings->GetString(0x25), 0x1D));
    m_oCommandMap.Insert(36, Command(TPString8::Create(pPool, "SelectLeft"), (TINT)pStrings->GetString(0x26), 0x1D));
    m_oCommandMap.Insert(37, Command(TPString8::Create(pPool, "SelectRight"), (TINT)pStrings->GetString(0x27), 0x1D));
    m_oCommandMap.Insert(38, Command(TPString8::Create(pPool, "SelectPrevious"), (TINT)pStrings->GetString(0x28), 0x1D));
    m_oCommandMap.Insert(39, Command(TPString8::Create(pPool, "SelectNext"), (TINT)pStrings->GetString(0x29), 0x1D));
    m_oCommandMap.Insert(53, Command(TPString8::Create(pPool, "ElevateCameraCW"), (TINT)pStrings->GetString(0x14), 0x1D));
    m_oCommandMap.Insert(52, Command(TPString8::Create(pPool, "ElevateCameraCCW"), (TINT)pStrings->GetString(0x15), 0x1D));
    m_oCommandMap.Insert(54, Command(TPString8::Create(pPool, "RotateCameraCW"), (TINT)pStrings->GetString(0x16), 0x1D));
    m_oCommandMap.Insert(55, Command(TPString8::Create(pPool, "RotateCamera"), (TINT)pStrings->GetString(0x17), 0x1D));
    m_oCommandMap.Insert(56, Command(TPString8::Create(pPool, "RotateCameraCCW"), (TINT)pStrings->GetString(0x18), 0x1D));
    m_oCommandMap.Insert(57, Command(TPString8::Create(pPool, "ActivateChar"), (TINT)pStrings->GetString(0x37), 0x19));
    m_oCommandMap.Insert(58, Command(TPString8::Create(pPool, "ChangeChar"), (TINT)pStrings->GetString(0x38), 0x1F));
    m_oCommandMap.Insert(59, Command(TPString8::Create(pPool, "Defend"), (TINT)pStrings->GetString(0x39), 0x1B));
    m_oCommandMap.Insert(60, Command(TPString8::Create(pPool, "WeaponNext"), (TINT)pStrings->GetString(0x3B), 0x1B));
    m_oCommandMap.Insert(61, Command(TPString8::Create(pPool, "WeaponPrevious"), (TINT)pStrings->GetString(0x3C), 0x1B));
    m_oCommandMap.Insert(62, Command(TPString8::Create(pPool, "Team"), (TINT)pStrings->GetString(0x3D), 0x1B));
    m_oCommandMap.Insert(63, Command(TPString8::Create(pPool, "ExtraInfo"), (TINT)pStrings->GetString(0x3E), 0x19));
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
                if (a_rCommands.Size() < a_rCommands.m_oCommands.Capacity()) {
                    TINT iNewCommand = it->m_iCommand;
                    a_rCommands.m_oCommands.PushBack(iNewCommand);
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
