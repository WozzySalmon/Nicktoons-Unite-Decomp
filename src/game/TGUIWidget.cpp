// Unit 0x7F26D928-0x7F276650 (was game/Unk7F26D928.cpp): TGUIWidget and its widget description
// (TGUIWidgetInfo), as in OpenBarnyard (Toshi/Source/TGUI/TGUIWidget.cpp and
// TGUIWidgetInfo.cpp). The class is abstract in this game (its create
// functions return TNULL).
#include <new>
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TGUIManager.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString16.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TGUIWindow.h"
#include "toshi/TGUILayoutManager.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TGUIStyle.h"
#include "toshi/PPropertyReader.h"

// The pooled strings of the property names, in .sbss. They are registered in
// the unit at 0x7F2847A4 (game/Unk7F2847A4.cpp) and have no names yet.
extern TPString8 s_strEast __asm__("lbl_8019752C");
extern TPString8 s_strNext __asm__("lbl_80197538");
extern TPString8 s_strNorth __asm__("lbl_8019753C");
extern TPString8 s_strPrevious __asm__("lbl_80197540");
extern TPString8 s_strSouth __asm__("lbl_80197544");
extern TPString8 s_strWest __asm__("lbl_8019754C");
extern TPString8 s_strAlpha __asm__("lbl_80197550");
extern TPString8 s_strAnimSync __asm__("lbl_80197554");
extern TPString8 s_strHeight __asm__("lbl_8019755C");
extern TPString8 s_strLayout __asm__("lbl_80197560");
extern TPString8 s_strName __asm__("lbl_80197564");
extern TPString8 s_strStyle __asm__("lbl_80197570");
extern TPString8 s_strType __asm__("lbl_80197574");
extern TPString8 s_strWidget __asm__("lbl_80197578");
extern TPString8 s_strWidth __asm__("lbl_8019757C");
extern TPString8 s_strXPos __asm__("lbl_80197580");
extern TPString8 s_strYPos __asm__("lbl_80197584");

TClass *TGUIWidget::GetClass() const { return &ms_oClass; }
TObject *TGUIWidget::CreateTObject() { return TNULL; }
TObject *TGUIWidget::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
TClass TGUIWidget::ms_oClass("TGUIWidget", &TGUIDeserialisable::ms_oClass, TGUIWidget::CreateTObject, TGUIWidget::CreateTObjectInPlace,
                       TGUIWidget::InitialiseClass, TGUIWidget::DeinitialiseClass, 0x10000,
                       sizeof(TGUIWidget), 1);

TFreeList TGUIWidgetAction::ms_oFreeList(0x24, 0, 8, "TGUIWidgetAction");

// Defined before the code: their strings open the unit's .rodata.
TGUIDeserialisable::PropertySet *TGUIWidget::ms_oPropertySet = TNULL;
TGUIDeserialisable::PropertySet *TGUIWidget::ms_oPropertySetOrdered = TNULL;
const TCHAR *TGUIWidget::ms_csaSizeModeNameStr[3] = {"fixed", "preferred", "free"};
const TCHAR *TGUIWidget::ms_csaPlaceModeNameStr[2] = {"fixed", "managed"};
const TCHAR *TGUIWidget::ms_csaOrientationNameStr[2] = {"horizontal", "vertical"};
const TCHAR *TGUIWidget::ms_csaPlacementNameStr[2] = {"before", "after"};
TINT TGUIWidget::ms_iNumInstances = 0;

//-----------------------------------------------------------------------------
// TGUIWidgetInfo
//-----------------------------------------------------------------------------

TGUIWidgetInfo::TGUIWidgetInfo()
    : m_pClass(TNULL), m_aComponentNames(4, 0), m_aStateVars(10, 0), m_pProperties(TNULL), m_pOrderedProperties(TNULL),
      m_uiActions(0), m_bConcrete(TFALSE)
{
}

TGUIWidgetInfo::~TGUIWidgetInfo() {}

void TGUIWidgetInfo::SetWidgetName(const TPString8 &a_rName)
{
    m_strWidgetName = a_rName;
    m_pClass = TClass::Find(m_strWidgetName.GetString(), TNULL);
}

void TGUIWidgetInfo::SetWidgetLabel(const TPString8 &a_rLabel) { m_strWidgetLabel = a_rLabel; }

void TGUIWidgetInfo::SetProperties(PropertySet *a_pSet, PropertySet *a_pOrderedSet)
{
    m_pProperties = a_pSet;
    m_pOrderedProperties = a_pOrderedSet;
}

void TGUIWidgetInfo::SetConcrete(TBOOL a_bConcrete) { m_bConcrete = a_bConcrete; }

inline void TGUIWidgetInfo::AddStateVar(const TGUIStateVarInfo &a_rVar) { m_aStateVars.Push(a_rVar); }

void TGUIWidgetInfo::AddStateVars(const TArray<TGUIStateVarInfo> &a_rStateVars)
{
    typedef TArray<TGUIStateVarInfo>::Iterator Iterator;
    // Index() rather than operator!=: the TBOOL operator keeps its 0/1
    // value, and the bigger loop test isn't copied above the loop.
    Iterator it = a_rStateVars.Begin();
    Iterator itEnd = a_rStateVars.End();
    for (; it.Index() != itEnd.Index(); ++it)
        AddStateVar(*it);
}

const TGUIPropertySpec *TGUIWidgetInfo::GetPropertyInfo(const TPString8 &a_rName) const
{
    TGUIPropertySpecSimple oKey(a_rName);
    PropertySet *pOrderedSet = m_pOrderedProperties;

    PropertySet::Iterator it = ((TGUIDeserialisable::OrderedPropertySet *)pOrderedSet)->Find(&oKey);
    PropertySet::Iterator end = m_pOrderedProperties->End();
    if (!(it == end))
        return *it;

    return TNULL;
}

void TGUIWidgetInfo::Clear()
{
    if (IsLinked() == TTRUE)
        GetList()->Remove(this);

    m_strWidgetName = TPString8(TNULL);
    m_strWidgetLabel = TPString8(TNULL);
    m_pClass = TNULL;

    m_aComponentNames.FreeData();
    m_aStateVars.FreeData();

    m_pProperties = TNULL;
    m_pOrderedProperties = TNULL;
}

const TGUIStateVarInfo *TGUIWidgetInfo::GetStateVarInfo(const TPString8 &a_rName) const
{
    for (TINT i = 0; i < m_aStateVars.Size(); i++) {
        if (a_rName == m_aStateVars[i].m_strName)
            return &m_aStateVars[i];
    }
    return TNULL;
}

// The state rule as text ("default", or the state variables joined with
// " and ", each with "not " when it must be clear).
TPString8 TGUIWidgetInfo::GetStateExpression(TUINT a_uiMask, TUINT a_uiValue) const
{
    if (a_uiMask == 0)
        return TPString8::Create(TUnk80196050::GetTPString8Pool(), "default");

    TString8 strExpression;
    TBOOL bFirst = TTRUE;
    for (TINT i = 0; i < m_aStateVars.Size(); i++) {
        TUINT uiMask = m_aStateVars[i].m_uiMask;
        if (uiMask & a_uiMask) {
            if (!bFirst)
                strExpression += " and ";
            if (!(uiMask & a_uiValue))
                strExpression += "not ";
            strExpression += m_aStateVars[i].m_strName.GetString();
            bFirst = TFALSE;
        }
    }
    return TPString8::Create(TUnk80196050::GetTPString8Pool(), strExpression);
}

//-----------------------------------------------------------------------------
// TGUIWidget
//-----------------------------------------------------------------------------

TGUIWidgetInfo TGUIWidget::ms_oWidgetInfo;

// The two stacks of ancestors (lbl_8012E2D8 and lbl_8012E35C): the same
// stack as the screen's focus path, with the three accessors this unit
// emitted.
extern void Unk7F268580(TUnk8012DFF4 *a_pStack, TGUIWidget **a_ppWidget);
extern TBOOL Unk7F2685A4(TUnk8012DFF4 *a_pStack);
extern TGUIWidget **Unk7F2685B4(TUnk8012DFF4 *a_pStack);

struct TAncestorStack : public TUnk8012DFF4 {
    TAncestorStack() { m_iSize = 0; }

    TINT GetSize() const __asm__("fn_7F276134");
    TGUIWidget **At(TINT a_iIndex) __asm__("fn_7F27613C");
    TGUIWidget **Top() __asm__("fn_7F276164");
};

static TAncestorStack s_oAncestors1 __asm__("lbl_8012E2D8");
static TAncestorStack s_oAncestors2 __asm__("lbl_8012E35C");

TPString8 *TGUIWidget::ms_apDirectionNames[NeighbourDirection_NUMOF];

// The direction names are set when the program starts.
struct TDirectionNamesInit {
    TDirectionNamesInit()
    {
        TPString8 **ppName = TGUIWidget::ms_apDirectionNames;
        *ppName++ = &s_strNorth;
        *ppName++ = &s_strEast;
        *ppName++ = &s_strSouth;
        *ppName++ = &s_strWest;
        *ppName++ = &s_strPrevious;
        *ppName++ = &s_strNext;
    }
};
static TDirectionNamesInit s_oDirectionNamesInit;

void *TGUIWidget::GetWidgetInfo() { return &ms_oWidgetInfo; }

TGUIDeserialisable::PropertySet *TGUIWidget::GetPropertyInfoSet() const { return ms_oPropertySet; }
TGUIDeserialisable::PropertySet *TGUIWidget::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }

//-----------------------------------------------------------------------------
// Arrays of parameters and component caches: from the GUI's pile while it is
// in use, else the heap.
//-----------------------------------------------------------------------------

template <class T>
static T *NewGUIArray(TUINT a_uiCount)
{
    if (TGUIMemory::ms_bAllocUsePile) {
        T *pArray = (T *)((TINT *)TGUINew(sizeof(T) * a_uiCount + 4) + 1);
        ((TINT *)pArray)[-1] = a_uiCount;
        for (TUINT i = 0; i < a_uiCount; i++)
            new (&pArray[i]) T();
        return pArray;
    }
    return new T[a_uiCount];
}

template <class T>
static void DeleteGUIArray(T *a_pArray)
{
    if (TGUIMemory::ms_oMemoryPile.RawIsInside(a_pArray)) {
        TINT iCount = ((TINT *)a_pArray)[-1];
        for (TINT i = 0; i < iCount; i++)
            a_pArray[i].~T();
    } else {
        delete[] a_pArray;
    }
}

TGUIWidget::TGUIWidget()
    : m_oInputEmitter(this), m_oPaintEmitter(this), m_pStyle(TNULL), m_uiNumParameters(0), m_pParameters(TNULL),
      m_pComponentCaches(TNULL), m_pLayoutManager(TNULL), m_pParent(TNULL), m_iXPos(0), m_iYPos(0), m_fUnk68(0.0f),
      m_iWidth(0), m_iHeight(0), m_eSizeModeHoriz(SizeMode_Free), m_eSizeModeVert(SizeMode_Free),
      m_ePlaceMode(PlaceMode_Managed), m_fAnimSync(0.0f), m_fAlpha(1.0f), m_bValidated(TFALSE),
      m_bLayoutValid(TFALSE), m_bUnk90(TFALSE), m_uiState(State_Enabled | State_Visible)
{
    ms_iNumInstances++;
}

TGUIWidget::TGUIWidget(const TGUIWidget &a_rOther)
    : TGUIDeserialisable(a_rOther), m_oInputEmitter(this), m_oPaintEmitter(this), m_pStyle(TNULL), m_uiNumParameters(a_rOther.m_uiNumParameters),
      m_pParameters(TNULL), m_pComponentCaches(TNULL), m_pLayoutManager(TNULL), m_pParent(TNULL),
      m_strName(a_rOther.m_strName), m_iXPos(a_rOther.m_iXPos), m_fUnk68(0.0f), m_iYPos(a_rOther.m_iYPos),
      m_iWidth(a_rOther.m_iWidth), m_iHeight(a_rOther.m_iHeight), m_eSizeModeHoriz(a_rOther.m_eSizeModeHoriz),
      m_eSizeModeVert(a_rOther.m_eSizeModeVert), m_ePlaceMode(a_rOther.m_ePlaceMode),
      m_fAnimSync(a_rOther.m_fAnimSync), m_fAlpha(a_rOther.m_fAlpha), m_bValidated(TFALSE), m_bLayoutValid(TFALSE),
      m_bUnk90(TFALSE), m_uiState(a_rOther.m_uiState)
{
    ms_iNumInstances++;

    if (a_rOther.m_pStyle)
        SetStyle(a_rOther.m_pStyle);

    if (a_rOther.m_pLayoutManager)
        SetLayoutManager(a_rOther.m_pLayoutManager->Clone());

    if (a_rOther.m_pParameters) {
        for (TINT i = 0; i < m_uiNumParameters; i++)
            m_pParameters[i] = a_rOther.m_pParameters[i];
    }

    if (a_rOther.m_pComponentCaches) {
        for (TINT i = 0; i < ((TGUIWidgetInfo *)const_cast<TGUIWidget &>(a_rOther).GetWidgetInfo())->GetComponentCount(); i++)
            m_pComponentCaches[i] = a_rOther.m_pComponentCaches[i];
    }

    for (TGenericDList::TNode *pNode = a_rOther.m_oStateSlaves.Begin(); pNode != a_rOther.m_oStateSlaves.End(); pNode = pNode->Next()) {
        StateSlaveInfo *pInfo = static_cast<StateSlaveInfo *>(pNode);
        AddStateSlave(pInfo->m_pSlave, pInfo->m_uiMask);
    }

    for (TGenericDList::TNode *pNode = a_rOther.m_oActions.Begin(); pNode != a_rOther.m_oActions.End(); pNode = pNode->Next()) {
        TGUIWidgetAction *pAction = static_cast<TGUIWidgetAction *>(pNode);
        AddAction(pAction->GetDoodadID(), pAction->GetLabel(), 0);
    }

    TNodeList<TGUIWidget>::Iterator it = a_rOther.m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = a_rOther.m_oChildren.End();
    for (; it != itEnd; it++)
        AddWidgetPrivate(it->Clone());
}

TGUIWidget::~TGUIWidget()
{
    ms_iNumInstances--;

    if (m_pParent)
        m_pParent->RemoveWidget(this);

    TGenericDList::TNode *pNode = m_oStateSlaves.Begin();
    while (pNode != m_oStateSlaves.End()) {
        StateSlaveInfo *pSlave = static_cast<StateSlaveInfo *>(pNode);
        pSlave->Remove();
        delete pSlave;
        pNode = m_oStateSlaves.Begin();
    }

    TGenericDList::TNode *pActionNode = m_oActions.Begin();
    while (pActionNode != m_oActions.End()) {
        TGUIWidgetAction *pAction = static_cast<TGUIWidgetAction *>(pActionNode);
        pAction->Remove();
        delete pAction;
        pActionNode = m_oActions.Begin();
    }

    DeleteAllWidgets();

    if (m_pParameters) {
        if (m_pStyle) {
            TINT iCount = m_pStyle->GetParameterCount();
            for (TINT i = 0; i < iCount; i++)
                m_pParameters[i].SetUndef();
        }
        DeleteGUIArray(m_pParameters);
    }

    InvalidateComponentCache(TFALSE);

    if (m_pComponentCaches)
        DeleteGUIArray(m_pComponentCaches);

    if (m_pLayoutManager)
        delete m_pLayoutManager;
}

void TGUIWidget::ResetParameters()
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++) {
        TGUIWidget *pChild = it;
        if (pChild->m_pStyle) {
            TINT iCount = pChild->m_pStyle->GetParameterCount();
            for (TINT i = 0; i < iCount; i++)
                pChild->m_pParameters[i].SetUndef();
        }
    }

    if (m_pStyle) {
        TINT iCount = m_pStyle->GetParameterCount();
        for (TINT i = 0; i < iCount; i++)
            m_pParameters[i].SetUndef();
    }

    InvalidateComponentCache(TTRUE);
}

void TGUIWidget::InitialiseClass()
{
    typedef TGUIPropertySpecSimple::t_Setter t_Setter;
    typedef TGUIPropertySpecSimple::t_Getter t_Getter;

    TINT iSortHint = 0;
    TPString8 strCategory;

    ms_oPropertySet = new PropertySet(4, 0);
    ms_oPropertySetOrdered = new PropertySet(4, 0);

    strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Design");

    TGUIPropertySpec *pSpec0 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "name"),
                                               (t_Setter)&TGUIWidget::Set_name_property,
                                               (t_Getter)&TGUIWidget::Get_name_property, PPropertyValue::TYPE_TPSTRING8,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec0);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec0);

    strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Layout");

    TGUIPropertySpec *pSpec1 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "sizemode_horiz"),
                                               (t_Setter)&TGUIWidget::Set_sizemode_horiz_property,
                                               (t_Getter)&TGUIWidget::Get_sizemode_horiz_property,
                                               PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++,
                                               3, ms_csaSizeModeNameStr);
    ms_oPropertySet->Push(pSpec1);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec1);
    TGUIPropertySpec *pSpec2 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "sizemode_vert"),
                                               (t_Setter)&TGUIWidget::Set_sizemode_vert_property,
                                               (t_Getter)&TGUIWidget::Get_sizemode_vert_property,
                                               PPropertyValue::TYPE_INT, strCategory, TTRUE, &ms_oClass, iSortHint++,
                                               3, ms_csaSizeModeNameStr);
    ms_oPropertySet->Push(pSpec2);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec2);
    TGUIPropertySpec *pSpec3 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "placemode"),
                                               (t_Setter)&TGUIWidget::Set_placemode_property,
                                               (t_Getter)&TGUIWidget::Get_placemode_property, PPropertyValue::TYPE_INT,
                                               strCategory, TTRUE, &ms_oClass, iSortHint++, 2, ms_csaPlaceModeNameStr);
    ms_oPropertySet->Push(pSpec3);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec3);
    TGUIPropertySpec *pSpec4 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "xpos"),
                                               (t_Setter)&TGUIWidget::Set_xpos_property,
                                               (t_Getter)&TGUIWidget::Get_xpos_property, PPropertyValue::TYPE_INT,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec4);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec4);
    TGUIPropertySpec *pSpec5 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "ypos"),
                                               (t_Setter)&TGUIWidget::Set_ypos_property,
                                               (t_Getter)&TGUIWidget::Get_ypos_property, PPropertyValue::TYPE_INT,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec5);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec5);
    TGUIPropertySpec *pSpec6 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "width"),
                                               (t_Setter)&TGUIWidget::Set_width_property,
                                               (t_Getter)&TGUIWidget::Get_width_property, PPropertyValue::TYPE_INT,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec6);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec6);
    TGUIPropertySpec *pSpec7 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "height"),
                                               (t_Setter)&TGUIWidget::Set_height_property,
                                               (t_Getter)&TGUIWidget::Get_height_property, PPropertyValue::TYPE_INT,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec7);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec7);

    strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Appearance");

    TGUIPropertySpec *pSpec8 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "animsync"),
                                               (t_Setter)&TGUIWidget::Set_animsync_property,
                                               (t_Getter)&TGUIWidget::Get_animsync_property,
                                               PPropertyValue::TYPE_FLOAT, strCategory, TFALSE, &ms_oClass,
                                               iSortHint++);
    ms_oPropertySet->Push(pSpec8);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec8);
    TGUIPropertySpec *pSpec9 = new TGUIPropertySpecSimple(TPString8::Create(TUnk80196050::GetTPString8Pool(), "alpha"),
                                               (t_Setter)&TGUIWidget::Set_alpha_property,
                                               (t_Getter)&TGUIWidget::Get_alpha_property, PPropertyValue::TYPE_FLOAT,
                                               strCategory, TFALSE, &ms_oClass, iSortHint++);
    ms_oPropertySet->Push(pSpec9);
    static_cast<OrderedPropertySet *>(ms_oPropertySetOrdered)->Push(pSpec9);

    strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "State");

    DeclareStateVar(&ms_oClass, "Enabled", State_Enabled, strCategory, iSortHint, &ms_oWidgetInfo, ms_oPropertySet,
                    ms_oPropertySetOrdered);
    DeclareStateVar(&ms_oClass, "Visible", State_Visible, strCategory, iSortHint, &ms_oWidgetInfo, ms_oPropertySet,
                    ms_oPropertySetOrdered);
    DeclareStateVar(&ms_oClass, "Focused", State_Focused, strCategory, iSortHint, &ms_oWidgetInfo, ms_oPropertySet,
                    ms_oPropertySetOrdered);
    DeclareStateVar(&ms_oClass, "Rollover", State_Rollover, strCategory, iSortHint, &ms_oWidgetInfo, ms_oPropertySet,
                    ms_oPropertySetOrdered);
    DeclareStateVar(&ms_oClass, "Selected", State_Selected, strCategory, iSortHint, &ms_oWidgetInfo, ms_oPropertySet,
                    ms_oPropertySetOrdered);

    ms_oWidgetInfo.SetWidgetName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIWidget"));
    ms_oWidgetInfo.SetWidgetLabel(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Widget"));
    ms_oWidgetInfo.SetProperties(ms_oPropertySet, ms_oPropertySetOrdered);
    ms_oWidgetInfo.SetConcrete(TFALSE);

    // The component names array gives back its unused capacity.
    ms_oWidgetInfo.ShrinkComponentNames();

    TGUIManager::AddWidgetClass(&ms_oWidgetInfo);
}

void TGUIWidget::DeinitialiseClass()
{
    ms_oWidgetInfo.Clear();
    TGUIDeserialisable::PropertySet::Iterator it = ms_oPropertySet->Begin();
    TGUIDeserialisable::PropertySet::Iterator itEnd = ms_oPropertySet->End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if (*it)
            delete *it;
    }
    if (ms_oPropertySet)
        delete ms_oPropertySet;
    if (ms_oPropertySetOrdered)
        delete ms_oPropertySetOrdered;
    ms_oPropertySet = TNULL;
    ms_oPropertySetOrdered = TNULL;
    TGUIMemory::ms_oMemoryPile.Free();
}

void TGUIWidget::Unknown_0x40()
{
    m_bUnk90 = TTRUE;
    Unknown_0x40Children();
}

TBOOL TGUIWidget::ManagesChildren() const { return TFALSE; }
TBOOL TGUIWidget::AllowsChildren() const { return TFALSE; }
TBOOL TGUIWidget::AcceptsFocus() const { return TFALSE; }
void TGUIWidget::Pack() {}

void TGUIWidget::NotifyDescendantAddition(TGUIWidget *a_pWidget)
{
    if (m_pParent)
        m_pParent->NotifyDescendantAddition(a_pWidget);
}

void TGUIWidget::NotifyDescendantRemoval(TGUIWidget *a_pWidget)
{
    if (m_pParent)
        m_pParent->NotifyDescendantRemoval(a_pWidget);
}

void TGUIWidget::NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent)
{
    if (m_pParent)
        m_pParent->NotifyDescendantRemoved(a_pWidget, a_pOldParent);
}

void TGUIWidget::NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) { GetScreen()->Unk7F26734C(this); }
void TGUIWidget::NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) {}
void TGUIWidget::NotifySlaveStateChanged(TGUIWidget *a_pMaster, TUINT a_uiChangedMask) {}
TBOOL TGUIWidget::OnPointerMove(TINT a_iX, TINT a_iY) { return TFALSE; }

TBOOL TGUIWidget::OnPointerEnter()
{
    SetState(State_Rollover, State_Rollover);
    return TFALSE;
}

TBOOL TGUIWidget::OnPointerExit()
{
    SetState(State_Rollover, 0);
    return TFALSE;
}

//-----------------------------------------------------------------------------
// Children
//-----------------------------------------------------------------------------

void TGUIWidget::AddWidget(TGUIWidget *a_pWidget, TBOOL a_bAtHead)
{
    if (a_bAtHead == TTRUE)
        m_oChildren.InsertHead(a_pWidget);
    else
        m_oChildren.InsertTail(a_pWidget);

    a_pWidget->m_pParent = this;
    a_pWidget->NotifyParentChange(this);
    a_pWidget->RemoveFocus();
}

void TGUIWidget::AddWidgetPrivate(TGUIWidget *a_pWidget)
{
    m_oChildren.InsertTail(a_pWidget);

    a_pWidget->m_pParent = this;
    a_pWidget->NotifyParentChange(this);
}

void TGUIWidget::NotifyParentChange(TGUIWidget *a_pParent)
{
    TGenericDList::TNode *pNode = m_oStateSlaves.Begin();
    while (pNode != m_oStateSlaves.End()) {
        StateSlaveInfo *pSlave = static_cast<StateSlaveInfo *>(pNode);
        pSlave->Remove();
        delete pSlave;
        pNode = m_oStateSlaves.Begin();
    }

    if (a_pParent)
        a_pParent->NotifyDescendantAddition(this);
}

void TGUIWidget::RemoveWidget(TGUIWidget *a_pWidget)
{
    NotifyDescendantRemoval(a_pWidget);

    TGUIWidget *pOldParent = a_pWidget->m_pParent;
    m_oChildren.Remove(a_pWidget);

    a_pWidget->m_pParent = TNULL;
    a_pWidget->NotifyParentChange(TNULL);

    NotifyDescendantRemoved(a_pWidget, pOldParent);
}

void TGUIWidget::RemoveAllWidgets()
{
    while (!m_oChildren.IsEmpty())
        RemoveWidget(m_oChildren.Head());
}

void TGUIWidget::DeleteAllWidgets()
{
    while (!m_oChildren.IsEmpty()) {
        TGUIWidget *pChild = m_oChildren.Head();
        RemoveWidget(pChild);

        if (pChild)
            delete pChild;
    }
}

TGUIWidget *TGUIWidget::FindNamedChild(const TPString8 &a_rName) const
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++) {
        if (it->m_strName == a_rName)
            return it;

        TGUIWidget *pChild = it->FindNamedChild(a_rName);
        if (pChild)
            return pChild;
    }
    return TNULL;
}

TBOOL TGUIWidget::IsDescendantOf(const TGUIWidget *a_pWidget) const
{
    for (TGUIWidget *pParent = m_pParent; pParent; pParent = pParent->m_pParent) {
        if (pParent == a_pWidget)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIWidget::IsAncestorOf(const TGUIWidget *a_pWidget) const
{
    TBOOL bResult = TFALSE;
    if (a_pWidget && a_pWidget->IsDescendantOf(this))
        bResult = TTRUE;
    return bResult;
}

TGUIWindow *TGUIWidget::GetWindow()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->GetClass()->IsA(&TGUIWindow::ms_oClass))
            return static_cast<TGUIWindow *>(pWidget);
    }
    return TNULL;
}

TGUIScreen *TGUIWidget::GetScreen()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->GetClass()->IsA(&TGUIScreen::ms_oClass))
            return static_cast<TGUIScreen *>(pWidget);
    }
    return TNULL;
}

void TGUIWidget::SetLayoutManager(TGUILayoutManager *a_pLayoutManager)
{
    if (m_pLayoutManager)
        delete m_pLayoutManager;

    m_pLayoutManager = a_pLayoutManager;
}

void TGUIWidget::SetPosition(TINT a_iX, TINT a_iY)
{
    if (m_iXPos != a_iX || m_iYPos != a_iY) {
        m_iXPos = a_iX;
        m_iYPos = a_iY;
    }
}

void TGUIWidget::SetSize(TINT a_iWidth, TINT a_iHeight)
{
    if (m_eSizeModeHoriz != SizeMode_Fixed && m_eSizeModeVert != SizeMode_Fixed) {
        if (m_iWidth != a_iWidth || m_iHeight != a_iHeight)
            m_bValidated = TFALSE;

        m_iWidth = a_iWidth;
        m_iHeight = a_iHeight;
    }
}

void TGUIWidget::TransformDeviceToWidget(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY) const
{
    if (m_pParent) {
        m_pParent->TransformDeviceToWidget(a_iX - m_iXPos, a_iY - m_iYPos, a_rX, a_rY);
        return;
    }

    a_rX = a_iX - m_iXPos;
    a_rY = a_iY - m_iYPos;
}

void TGUIWidget::RequestFocus() { GetScreen()->ChangeWidgetFocus(this, TFALSE); }
TBOOL TGUIWidget::HitTest(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY)
{
    TINT iX = a_iX - m_iXPos;
    TINT iY = a_iY - m_iYPos;

    if (iX >= 0 && iX < m_iWidth && iY >= 0 && iY < m_iHeight) {
        a_rX = iX;
        a_rY = iY;
        return TTRUE;
    }
    return TFALSE;
}

TGUIWidget *TGUIWidget::AllowsFocus(TGUIWidget *a_pWidget)
{
    if (!m_pParent)
        return TNULL;

    if (!a_pWidget->IsEnabled() || !a_pWidget->IsVisible())
        return m_pParent->AllowsFocus(this);

    return m_pParent->AllowsFocus(a_pWidget);
}

TBOOL TGUIWidget::CanFocus()
{
    for (TGUIWidget *pWidget = this; pWidget; pWidget = pWidget->m_pParent) {
        if (!pWidget->IsEnabled() || !pWidget->IsVisible())
            return TFALSE;
    }
    return TTRUE;
}

void TGUIWidget::AddStateSlave(TGUIWidget *a_pSlave, TUINT a_uiMask)
{
    for (TGenericDList::TNode *pNode = m_oStateSlaves.Begin(); pNode != m_oStateSlaves.End(); pNode = pNode->Next()) {
        StateSlaveInfo *pInfo = static_cast<StateSlaveInfo *>(pNode);
        if (pInfo->m_pSlave == a_pSlave) {
            pInfo->m_uiMask |= a_uiMask;
            return;
        }
    }

    StateSlaveInfo *pSlave = new StateSlaveInfo();
    pSlave->m_pSlave = a_pSlave;
    pSlave->m_uiMask = a_uiMask;
    m_oStateSlaves.InsertTail(pSlave);
}

void TGUIWidget::SetStyle(TGUIStyle *a_pStyle)
{
    InvalidateComponentCache(TFALSE);

    if (!a_pStyle) {
        m_pStyle = TNULL;

        if (m_pParameters) {
            DeleteGUIArray(m_pParameters);
            m_pParameters = TNULL;
        }

        if (m_pComponentCaches) {
            DeleteGUIArray(m_pComponentCaches);
            m_pComponentCaches = TNULL;
        }
    } else {
        if (m_pStyle) {
            InvalidateComponentCache(TFALSE);
            m_pStyle = a_pStyle;
            a_pStyle->ApplyFixedWidgetProperties(this);
            return;
        }

        m_pStyle = a_pStyle;

        if (m_pParameters)
            DeleteGUIArray(m_pParameters);

        m_uiNumParameters = m_pStyle->GetParameterCount();

        if (m_pStyle->GetParameterCount() == 0) {
            m_pParameters = TNULL;
        } else {
            m_pParameters = NewGUIArray<PPropertyValue>(m_pStyle->GetParameterCount());
            InitParameters(0, m_pStyle->GetParameterCount());
        }

        if (m_pComponentCaches)
            DeleteGUIArray(m_pComponentCaches);

        m_pComponentCaches = NewGUIArray<TGUIComponentCache>(a_pStyle->GetWidgetInfo()->GetComponentCount());
        m_pStyle->ApplyFixedWidgetProperties(this);
    }
}

void TGUIWidget::InitParameters(TINT a_iFirst, TINT a_iLast)
{
    for (TINT i = a_iFirst; i < a_iLast; i++) {
        const TClass *pType = m_pStyle->GetParameterInfo(i)->GetType();

        if (pType == &TGUITextureSection::ms_oClass)
            m_pParameters[i].SetTObject(TNULL);
        else if (pType == PPropertyValue::TYPE_STRING16)
            m_pParameters[i].SetString16(TNULL);
    }
}

void TGUIWidget::SetParameter(TINT a_iIndex, const TWCHAR *a_wszString)
{
    m_pStyle->GetParameterInfo(a_iIndex);
    m_pParameters[a_iIndex].SetString16(const_cast<TWCHAR *>(a_wszString));
    InvalidateComponentCache(TFALSE);
}

void TGUIWidget::SetParameter(TINT a_iIndex, TGUITextureSection *a_pTextureSection)
{
    m_pStyle->GetParameterInfo(a_iIndex);
    m_pParameters[a_iIndex].SetTObject(a_pTextureSection);
    InvalidateComponentCache(TFALSE);
}

void TGUIWidget::SetParameter(TINT a_iIndex, const PPropertyValue &a_rcValue)
{
    if (m_pStyle->GetParameterInfo(a_iIndex)->GetType() == PPropertyValue::TYPE_UNDEF) {
        m_pParameters[a_iIndex] = a_rcValue;
    } else {
        m_pParameters[a_iIndex] = a_rcValue;
        InvalidateComponentCache(TFALSE);
    }
}

PPropertyValue TGUIWidget::GetParameter(TINT a_iIndex) const
{
    m_pStyle->GetParameterInfo(a_iIndex);
    return m_pParameters[a_iIndex];
}

void TGUIWidget::InvalidateComponentCache(TBOOL a_bRecurse)
{
    if (m_pStyle) {
        for (TINT i = 0; i < ((TGUIWidgetInfo *)GetWidgetInfo())->GetComponentCount(); i++)
            m_pComponentCaches[i].Invalidate();
    }

    if (a_bRecurse == TTRUE) {
        TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
        TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
        for (; it != itEnd; it++)
            it->InvalidateComponentCache(a_bRecurse);
    }
}

void TGUIWidget::Unknown_0x40Children()
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++)
        it->Unknown_0x40();
}

static inline const TUINT8 &Min8(const TUINT8 &a_rA, const TUINT8 &a_rB) { return (a_rA <= a_rB) ? a_rA : a_rB; }

void TGUIWidget::NotifyStyleChanged()
{
    TUINT8 uiNumParameters = m_pStyle->GetParameterCount();

    if (uiNumParameters == 0) {
        if (m_pParameters)
            DeleteGUIArray(m_pParameters);
    } else if (m_uiNumParameters != uiNumParameters) {
        PPropertyValue *pParameters = NewGUIArray<PPropertyValue>(uiNumParameters);
        TINT i = 0;

        for (; i < Min8(m_uiNumParameters, uiNumParameters); i++) {
            if (m_pParameters[i].CanBeType(m_pStyle->GetParameterInfo(i)->GetType()))
                pParameters[i] = m_pParameters[i];
            else
                InitParameters(i, 1);
        }

        DeleteGUIArray(m_pParameters);
        m_pParameters = pParameters;
        m_uiNumParameters = uiNumParameters;

        if (i < uiNumParameters)
            InitParameters(i, uiNumParameters);
    }

    InvalidateComponentCache(TFALSE);
}

//-----------------------------------------------------------------------------
// State, focus, input
//-----------------------------------------------------------------------------

void TGUIWidget::SetState(TUINT a_uiMask, TUINT a_uiValue)
{
    TUINT uiOldState = m_uiState;
    TUINT uiNewState = (uiOldState & ~a_uiMask) | (a_uiValue & a_uiMask);
    TUINT uiChanged = uiOldState ^ uiNewState;
    m_uiState = uiNewState;

    const TUINT uiCanFocus = State_Enabled | State_Visible;

    if ((uiOldState & uiCanFocus) == uiCanFocus) {
        if ((uiNewState & uiCanFocus) != uiCanFocus) {
            TGUIScreen *pScreen = GetScreen();
            if (pScreen)
                pScreen->NotifyDescendantCantFocus(this);
        }
    } else if ((uiNewState & uiCanFocus) == uiCanFocus && CanFocus()) {
        TGUIScreen *pScreen = GetScreen();
        if (pScreen)
            pScreen->NotifyDescendantCanFocus(this);
    }

    if (uiChanged == 0)
        return;

    InvalidateComponentCache(TFALSE);

    for (TGenericDList::TNode *pNode = m_oStateSlaves.Begin(); pNode != m_oStateSlaves.End(); pNode = pNode->Next()) {
        StateSlaveInfo *pInfo = static_cast<StateSlaveInfo *>(pNode);
        TUINT uiSlaveChanged = pInfo->m_uiMask & uiChanged;
        uiSlaveChanged &= m_uiState ^ pInfo->m_pSlave->m_uiState;

        if (uiSlaveChanged != 0) {
            pInfo->m_pSlave->SetState(uiSlaveChanged, m_uiState & uiSlaveChanged);
            pInfo->m_pSlave->NotifySlaveStateChanged(this, uiSlaveChanged);
        }
    }
}

void TGUIWidget::RemoveFocus()
{
    SetState(State_Focused, 0);

    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++)
        it->RemoveFocus();
}

TBOOL TGUIWidget::OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    if (oEvent.m_bHandled)
        return TTRUE;

    TINT iDoodad = a_pEvent->m_iDoodad;
    for (TGenericDList::TNode *pNode = m_oActions.Begin(); pNode != m_oActions.End(); pNode = pNode->Next()) {
        TGUIWidgetAction *pAction = static_cast<TGUIWidgetAction *>(pNode);
        if (pAction->GetDoodadID() != iDoodad)
            continue;

        if (pAction->IsEnabled() && pAction->GetLabel()) {
            GetScreen()->m_pInputContext->FireWidgetAction(this, pAction);
            pAction->Throw(this);
        }

        return TTRUE;
    }

    return TFALSE;
}

TBOOL TGUIWidget::OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnButtonHit(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TGUIWidgetInputEvent oEvent;
    oEvent.m_pEvent = a_pEvent;
    oEvent.m_bHandled = TFALSE;
    m_oInputEmitter.Throw(oEvent);

    return oEvent.m_bHandled != 0;
}

TBOOL TGUIWidget::OnPaint(TGUIDisplayContext *a_pDisplayContext)
{
    if (m_pStyle)
        m_pStyle->Paint(a_pDisplayContext, this, m_uiState, m_pParameters, m_pComponentCaches);

    TGUIWidgetPaintEvent oEvent;
    oEvent.m_pDisplayContext = a_pDisplayContext;
    m_oPaintEmitter.Throw(oEvent);

    return TFALSE;
}

//-----------------------------------------------------------------------------
// Properties
//-----------------------------------------------------------------------------

void TGUIWidget::Set_name_property(const PPropertyValue &a_rcValue) { m_strName = a_rcValue.GetTPString8(); }
PPropertyValue TGUIWidget::Get_name_property() const { return PPropertyValue(m_strName); }
void TGUIWidget::Set_xpos_property(const PPropertyValue &a_rcValue) { m_iXPos = a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_xpos_property() const { return PPropertyValue((TINT)m_iXPos); }
void TGUIWidget::Set_ypos_property(const PPropertyValue &a_rcValue) { m_iYPos = a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_ypos_property() const { return PPropertyValue((TINT)m_iYPos); }

void TGUIWidget::Set_width_property(const PPropertyValue &a_rcValue)
{
    if (m_iWidth != a_rcValue.GetInteger())
        m_bValidated = TFALSE;

    m_iWidth = a_rcValue.GetInteger();
}

PPropertyValue TGUIWidget::Get_width_property() const { return PPropertyValue((TINT)m_iWidth); }

void TGUIWidget::Set_height_property(const PPropertyValue &a_rcValue)
{
    if (m_iHeight != a_rcValue.GetInteger())
        m_bValidated = TFALSE;

    m_iHeight = a_rcValue.GetInteger();
}

PPropertyValue TGUIWidget::Get_height_property() const { return PPropertyValue((TINT)m_iHeight); }

void TGUIWidget::Set_sizemode_horiz_property(const PPropertyValue &a_rcValue) { m_eSizeModeHoriz = (SizeMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_sizemode_horiz_property() const { return PPropertyValue((TINT)m_eSizeModeHoriz); }
void TGUIWidget::Set_sizemode_vert_property(const PPropertyValue &a_rcValue) { m_eSizeModeVert = (SizeMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_sizemode_vert_property() const { return PPropertyValue((TINT)m_eSizeModeVert); }
void TGUIWidget::Set_placemode_property(const PPropertyValue &a_rcValue) { m_ePlaceMode = (PlaceMode)a_rcValue.GetInteger(); }
PPropertyValue TGUIWidget::Get_placemode_property() const { return PPropertyValue((TINT)m_ePlaceMode); }
void TGUIWidget::Set_animsync_property(const PPropertyValue &a_rcValue) { m_fAnimSync = a_rcValue.GetFloat(); }
PPropertyValue TGUIWidget::Get_animsync_property() const { return PPropertyValue(m_fAnimSync); }
void TGUIWidget::Set_alpha_property(const PPropertyValue &a_rcValue) { m_fAlpha = a_rcValue.GetFloat(); }
PPropertyValue TGUIWidget::Get_alpha_property() const { return PPropertyValue(m_fAlpha); }

void TGUIWidget::Set_state_property(const PPropertyValue &a_rcValue, TUINT a_uiMask)
{
    if (a_rcValue.GetBoolean() == TTRUE)
        m_uiState |= a_uiMask;
    else
        m_uiState &= ~a_uiMask;
}

PPropertyValue TGUIWidget::Get_state_property(TUINT a_uiMask) const { return PPropertyValue((unsigned char)((m_uiState & a_uiMask) != 0)); }

void TGUIWidget::Set_style_parameter(const PPropertyValue &a_rcValue, TGUIStyleParameterInfo *a_pParameter)
{
    if (a_rcValue.GetType() == PPropertyValue::TYPE_STRING16)
        SetParameter(a_pParameter->GetIndex(), a_rcValue.GetString16());
    else if (a_rcValue.GetType() == &TGUITextureSection::ms_oClass)
        SetParameter(a_pParameter->GetIndex(), static_cast<TGUITextureSection *>(a_rcValue.GetTObject()));
    else if (a_rcValue.GetType() == PPropertyValue::TYPE_UNDEF)
        SetParameter(a_pParameter->GetIndex(), a_rcValue);
}

PPropertyValue TGUIWidget::Get_style_parameter(TGUIStyleParameterInfo *a_pParameter) const
{
    return GetParameter(a_pParameter->GetIndex());
}


//-----------------------------------------------------------------------------
// TGUIDeserialisable
//-----------------------------------------------------------------------------

TBOOL TGUIWidget::Deserialise(const PProperties *a_pProperties)
{
    TGUIStyle *pStyle = TNULL;
    TGUIManager *pManager = TGUIManager::GetSingleton();
    TPString8 strName;

    const PPropertyValue *pValue = GetOptionalProperty(a_pProperties, s_strWidth, PPropertyValue::TYPE_INT);
    if (pValue)
        m_iWidth = pValue->GetInteger();

    pValue = GetOptionalProperty(a_pProperties, s_strHeight, PPropertyValue::TYPE_INT);
    if (pValue)
        m_iHeight = pValue->GetInteger();

    pValue = GetOptionalProperty(a_pProperties, s_strXPos, PPropertyValue::TYPE_INT);
    if (pValue)
        m_iXPos = pValue->GetInteger();

    pValue = GetOptionalProperty(a_pProperties, s_strYPos, PPropertyValue::TYPE_INT);
    if (pValue)
        m_iYPos = pValue->GetInteger();

    pValue = GetOptionalProperty(a_pProperties, s_strAnimSync, PPropertyValue::TYPE_FLOAT);
    if (pValue)
        m_fAnimSync = pValue->GetFloat();

    pValue = GetOptionalProperty(a_pProperties, s_strAlpha, PPropertyValue::TYPE_FLOAT);
    if (pValue)
        m_fAlpha = pValue->GetFloat();

    pValue = a_pProperties->GetProperty(s_strStyle);
    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error(TString8("TGUIWidget: Incorrect type of 'style' property"));
            return TFALSE;
        }

        pStyle = pManager->FindStyleInstance(pValue->GetTPString8());
    }

    pValue = a_pProperties->GetProperty(s_strName);
    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error(TString8("TGUIWidget: Incorrect type of 'name' property"));
            return TFALSE;
        }

        strName = pValue->GetTPString8();
    }

    if (!TGUIDeserialisable::Deserialise(a_pProperties))
        return TFALSE;

    SetStyle(pStyle);
    SetName(strName);

    if (!DeserialiseParameters(a_pProperties))
        return TFALSE;

    if (!DeserialiseChildren(a_pProperties))
        return TFALSE;

    pValue = a_pProperties->GetProperty(s_strLayout);
    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_PROPS)) {
            TGUIManager::Error(TString8("TGUIWidget: Incorrect type of 'layout' property"));
            return TFALSE;
        }

        m_pLayoutManager = static_cast<TGUILayoutManager *>(TGUIDeserialisable::Create(pValue->GetProperties()));
        if (!m_pLayoutManager)
            return TFALSE;

        m_pLayoutManager->Deserialise(pValue->GetProperties());
    } else {
        m_pLayoutManager = TNULL;
    }

    return TTRUE;
}

TBOOL TGUIWidget::DeserialiseState(const PProperties *a_pProperties)
{
    m_uiState = State_Enabled | State_Visible;

    for (TINT i = 0; i < ((TGUIWidgetInfo *)GetWidgetInfo())->GetStateVarCount(); i++) {
        const TGUIStateVarInfo *pStateVar = ((TGUIWidgetInfo *)GetWidgetInfo())->GetStateVarInfo(i);
        const PPropertyValue *pValue = a_pProperties->GetProperty(pStateVar->m_strName);

        if (!pValue)
            continue;

        if (!pValue->IsType(PPropertyValue::TYPE_BOOL)) {
            TString8 strError;
            TGUIManager::Error(strError.Format("TGUIWidget: Incorrect type of state variable '%s'",
                                               pStateVar->m_strName.GetString()));
            return TFALSE;
        }

        if (pValue->GetBoolean() == TTRUE)
            m_uiState |= pStateVar->m_uiMask;
        else
            m_uiState &= ~pStateVar->m_uiMask;
    }

    return TTRUE;
}

TBOOL TGUIWidget::DeserialiseParameters(const PProperties *a_pProperties)
{
    if (!m_pStyle)
        return TTRUE;

    m_uiNumParameters = m_pStyle->GetParameterCount();
    TGUIManager *pManager = TGUIManager::GetSingleton();

    for (TINT i = 0; i < m_pStyle->GetParameterCount(); i++) {
        const TGUIStyleParameterInfo *pParameter = m_pStyle->GetParameterInfo(i);
        const PPropertyValue *pValue = a_pProperties->GetProperty(pParameter->m_strName);

        if (!pValue)
            continue;

        if (pValue->IsType(PPropertyValue::TYPE_TPSTRING8) && pParameter->m_pType == &TGUITextureSection::ms_oClass) {
            TGUITextureSection *pTextureSection = pManager->FindTextureSection(pValue->GetTPString8());

            if (!pTextureSection) {
                TGUIManager::Error(TString8("TGUIWidget: Cannot find texture section ") + pValue->GetTPString8() +
                                   " for style parameter '" + pParameter->m_strName + "' ");
                return TFALSE;
            }

            m_pParameters[i] = PPropertyValue(pTextureSection);
            continue;
        }

        if (pValue->IsType(PPropertyValue::TYPE_TPSTRING8) && pParameter->m_pType == PPropertyValue::TYPE_STRING16) {
            TWCHAR *wszString = (TWCHAR *)TUnk80196050::GetTPString16Pool()->m_pAllocator->Malloc(
                (pValue->GetTPString8().GetString8().Length() + 1) * 2);
            TStringManager::StringCharToUnicode(wszString, pValue->GetTPString8().GetString(), -1);

            m_pParameters[i].SetString16A(wszString);
            continue;
        }

        if (!pValue->IsType(pParameter->m_pType)) {
            TGUIManager::Error(TString8("TGUIWidget: Incorrect type of style parameter '") + pParameter->m_strName + "'");
            return TFALSE;
        }

        m_pParameters[i] = *pValue;
    }

    return TTRUE;
}

TBOOL TGUIWidget::DeserialiseChildren(const PProperties *a_pProperties)
{
    TGUIManager *pManager = TGUIManager::GetSingleton();
    TQList<PProperty>::Iterator it = const_cast<PProperties *>(a_pProperties)->GetProperties().Begin();

    while (const PProperty *pProperty = a_pProperties->FindProperty(s_strWidget, it)) {
        const PPropertyValue *pValue = &pProperty->m_oValue;
        if (!pValue->IsType(PPropertyValue::TYPE_PROPS)) {
            TString8 strError;
            TGUIManager::Error(strError.Format("TGUIWidget: Incorrect type of 'widget' property"));
            return TFALSE;
        }

        PProperties *pChildProperties = pValue->GetProperties();

        pValue = pChildProperties->GetProperty(s_strStyle);
        if (pValue) {
            TGUIStyle *pStyle = pManager->FindStyleInstance(pValue->GetTPString8());

            if (!pStyle) {
                TString8 strError;
                TGUIManager::Error(strError.Format("TGUIWidget: Unknown widget style '%s'",
                                                   pValue->GetTPString8().GetString()));
                return TFALSE;
            }

            const_cast<PPropertyValue *>(pChildProperties->GetProperty(s_strType))
                ->SetTPString8(pStyle->m_pWidgetInfo->m_strWidgetName);
        }

        TGUIWidget *pChild = static_cast<TGUIWidget *>(TGUIDeserialisable::Create(pChildProperties));
        if (!pChild)
            return TFALSE;

        pChild->Deserialise(pChildProperties);
        AddWidgetPrivate(pChild);
        pChild->SetState(State_Focused, 0);
    }

    return TTRUE;
}

TBOOL TGUIWidget::Serialise(PProperties *a_pProperties)
{
    TGUIDeserialisable::Serialise(a_pProperties);

    a_pProperties->AddProperty(s_strName, PPropertyValue(m_strName));

    if (m_eSizeModeHoriz == SizeMode_Fixed)
        a_pProperties->AddProperty(s_strWidth, PPropertyValue((TINT)m_iWidth));

    if (m_eSizeModeVert == SizeMode_Fixed)
        a_pProperties->AddProperty(s_strHeight, PPropertyValue((TINT)m_iHeight));

    if (m_ePlaceMode == PlaceMode_Fixed || !m_pParent || !m_pParent->m_pLayoutManager) {
        a_pProperties->AddProperty(s_strXPos, PPropertyValue((TINT)m_iXPos));
        a_pProperties->AddProperty(s_strYPos, PPropertyValue((TINT)m_iYPos));
    }

    if (m_fAnimSync != 0.0f)
        a_pProperties->AddProperty(s_strAnimSync, PPropertyValue(m_fAnimSync));

    if (m_fAlpha != 1.0f)
        a_pProperties->AddProperty(s_strAlpha, PPropertyValue(m_fAlpha));

    if (m_pStyle)
        a_pProperties->AddProperty(s_strStyle, PPropertyValue(m_pStyle->m_strName));

    if (m_pLayoutManager) {
        PProperties *pLayoutProperties = new PProperties();
        a_pProperties->AddProperty(s_strLayout, PPropertyValue(pLayoutProperties));
        m_pLayoutManager->Serialise(pLayoutProperties);
    }

    if (!SerialiseParameters(a_pProperties))
        return TFALSE;
    else if (!SerialiseChildren(a_pProperties))
        return TFALSE;
    else
        return TTRUE;
}

TBOOL TGUIWidget::SerialiseState(PProperties *a_pProperties)
{
    for (TINT i = 0; i < ((TGUIWidgetInfo *)GetWidgetInfo())->GetStateVarCount(); i++) {
        const TGUIStateVarInfo *pStateVar = ((TGUIWidgetInfo *)GetWidgetInfo())->GetStateVarInfo(i);
        a_pProperties->AddProperty(pStateVar->m_strName, PPropertyValue((unsigned char)((pStateVar->m_uiMask & m_uiState) != 0)));
    }

    return TTRUE;
}

TBOOL TGUIWidget::SerialiseParameters(PProperties *a_pProperties)
{
    if (m_pStyle) {
        for (TINT i = 0; i < m_pStyle->GetParameterCount(); i++) {
            PPropertyValue oValue(m_pParameters[i]);

            if (!oValue.IsEmpty()) {
                if (oValue.GetType() == &TGUITextureSection::ms_oClass)
                    oValue = PPropertyValue(static_cast<TGUITextureSection *>(oValue.Unk7F2612B4())->GetName());

                a_pProperties->AddProperty(m_pStyle->GetParameterInfo(i)->m_strName, oValue);
            }
        }
    }

    return TTRUE;
}

TBOOL TGUIWidget::SerialiseChildren(PProperties *a_pProperties)
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++) {
        TGUIWidget *pChild = it;
        PProperties *pChildProperties = new PProperties();
        a_pProperties->AddProperty(s_strWidget, PPropertyValue(pChildProperties));
        pChild->Serialise(pChildProperties);
    }

    return TTRUE;
}

//-----------------------------------------------------------------------------
// Properties of the class and of the style's parameters
//-----------------------------------------------------------------------------

TINT TGUIWidget::GetPropertyCount() const
{
    if (!m_pStyle)
        return ((TGUIWidgetInfo *)const_cast<TGUIWidget *>(this)->GetWidgetInfo())->m_pProperties->Size();
    return ((TGUIWidgetInfo *)const_cast<TGUIWidget *>(this)->GetWidgetInfo())->m_pProperties->Size() + m_pStyle->GetParameterCount();
}

const TGUIPropertySpec *TGUIWidget::FindPropertyInfo(const TPString8 &a_rName) const
{
    const TGUIPropertySpec *pSpec = TGUIDeserialisable::FindPropertyInfo(a_rName);

    if (pSpec)
        return pSpec;

    if (m_pStyle) {
        const TGUIStyleParameterInfo *pParameter = m_pStyle->GetParameterInfo(a_rName);
        if (pParameter)
            return pParameter->m_pSpec;
        return TNULL;
    }

    return TNULL;
}

const TGUIPropertySpec *TGUIWidget::GetPropertyInfo(TINT a_iIndex) const
{
    PropertySet *pProperties = ((TGUIWidgetInfo *)const_cast<TGUIWidget *>(this)->GetWidgetInfo())->m_pProperties;
    const TGUIPropertySpec *pSpec;

    if (a_iIndex >= pProperties->Size())
        pSpec = m_pStyle->GetParameterInfo(a_iIndex - ((TGUIWidgetInfo *)const_cast<TGUIWidget *>(this)->GetWidgetInfo())->m_pProperties->Size())->m_pSpec;
    else
        pSpec = (*((TGUIWidgetInfo *)const_cast<TGUIWidget *>(this)->GetWidgetInfo())->m_pProperties)[a_iIndex];

    return pSpec;
}

TBOOL TGUIWidget::ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const
{
    TBOOL bValid = TFALSE;

    if (a_pSpec) {
        if (GetClass()->IsA(a_pSpec->m_pSourceClass) || a_pSpec->m_pSourceClass->IsA(&TGUIStyle::ms_oClass))
            bValid = TTRUE;
    }

    return bValid;
}

//-----------------------------------------------------------------------------
// Tree walks
//-----------------------------------------------------------------------------

TINT TAncestorStack::GetSize() const { return m_iSize; }

TGUIWidget **TAncestorStack::At(TINT a_iIndex)
{
    TINT iIndex = m_iSize - a_iIndex;
    if (iIndex < 0)
        return &m_apWidgets[0];
    return &m_apWidgets[iIndex];
}

TGUIWidget **TAncestorStack::Top()
{
    if (Unk7F2685A4(this) == 1)
        return &m_apWidgets[0];
    return &m_apWidgets[m_iSize - 1];
}

TGUIWidget *TGUIWidget::FindCommonAncestor(TGUIWidget *a_pWidget1, TGUIWidget *a_pWidget2)
{
    while (!Unk7F2685A4(&s_oAncestors1))
        Unk7F2685B4(&s_oAncestors1);

    while (!Unk7F2685A4(&s_oAncestors2))
        Unk7F2685B4(&s_oAncestors2);

    if (a_pWidget1 == a_pWidget2)
        return a_pWidget2;

    TGUIWidget *pWidget = a_pWidget1;
    while (pWidget) {
        Unk7F268580(&s_oAncestors1, &pWidget);
        pWidget = pWidget->m_pParent;
    }

    pWidget = a_pWidget2;
    while (pWidget) {
        Unk7F268580(&s_oAncestors2, &pWidget);
        pWidget = pWidget->m_pParent;
    }

    TGUIWidget *pCommonAncestor = TNULL;
    while (!Unk7F2685A4(&s_oAncestors1) && !Unk7F2685A4(&s_oAncestors2)) {
        TGUIWidget *pAncestor = *s_oAncestors1.Top();
        if (pAncestor != *s_oAncestors2.Top())
            return pCommonAncestor;

        pCommonAncestor = pAncestor;
        Unk7F2685B4(&s_oAncestors1);
        Unk7F2685B4(&s_oAncestors2);
    }

    return pCommonAncestor;
}

void TGUIWidget::WalkUpDownTree(TGUIWidget *a_pFrom, TGUIWidget *a_pTo, t_WalkCallback a_fnUp, t_WalkCallback a_fnDown)
{
    if (a_pFrom == a_pTo)
        return;

    FindCommonAncestor(a_pFrom, a_pTo);

    for (TINT i = s_oAncestors1.GetSize(); i > 0; i--)
        a_fnUp(*s_oAncestors1.At(i));

    while (!Unk7F2685A4(&s_oAncestors2))
        a_fnDown(*Unk7F2685B4(&s_oAncestors2));

    while (!Unk7F2685A4(&s_oAncestors1))
        Unk7F2685B4(&s_oAncestors1);
}

void TGUIWidget::PackChildren()
{
    if (m_pLayoutManager) {
        m_pLayoutManager->DoPack(this);
        return;
    }

    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it++)
        it->Pack();
}

void TGUIWidget::RecurseTree(t_RecurseCallback a_fnPre, t_RecurseCallback a_fnPost, t_RecurseCallback a_fnFilter,
                             void *a_pUserData)
{
    if (!a_fnFilter || a_fnFilter(this, a_pUserData) == TTRUE) {
        if (a_fnPre)
            a_fnPre(this, a_pUserData);

        RecurseTree2(a_fnPre, a_fnPost, a_fnFilter, a_pUserData);

        if (a_fnPost)
            a_fnPost(this, a_pUserData);
    }
}

void TGUIWidget::RecurseTree2(t_RecurseCallback a_fnPre, t_RecurseCallback a_fnPost, t_RecurseCallback a_fnFilter,
                              void *a_pUserData)
{
    if (a_fnFilter && !a_fnFilter(this, a_pUserData))
        return;

    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    while (it != itEnd) {
        TGUIWidget *pChild = it;
        it++;

        if (a_fnPre)
            a_fnPre(pChild, a_pUserData);

        pChild->RecurseTree2(a_fnPre, a_fnPost, a_fnFilter, a_pUserData);

        if (a_fnPost)
            a_fnPost(pChild, a_pUserData);
    }
}

TGUIWidgetAction *TGUIWidget::AddAction(TINT a_iDoodad, const TWCHAR *a_wszLabel, TINT a_iCommand)
{
    TGUIWidgetAction *pAction = static_cast<TGUIWidgetAction *>(m_oActions.Begin());
    while (static_cast<TGenericDList::TNode *>(pAction) != m_oActions.End()) {
        if (pAction->GetDoodadID() == a_iDoodad) {
            pAction->SetLabel(a_wszLabel);
            return pAction;
        }
        pAction = static_cast<TGUIWidgetAction *>(pAction->Next());
    }

    pAction = new TGUIWidgetAction(a_iDoodad, a_wszLabel, a_iCommand, TTRUE);
    m_oActions.InsertTail(pAction);

    return pAction;
}

TGUIWidget *TGUIWidget::HitTestDeepest(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY, TUINT a_uiStateMask,
                                       TUINT a_uiStateValue)
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Tail();
    TNodeList<TGUIWidget>::Iterator itEnd = m_oChildren.End();
    for (; it != itEnd; it--) {
        TGUIWidget *pChild = it;
        if ((pChild->m_uiState & a_uiStateMask) == a_uiStateValue && pChild->HitTest(a_iX, a_iY, a_rX, a_rY)) {
            TGUIWidget *pWidget = pChild->HitTestDeepest(a_rX, a_rY, a_rX, a_rY, a_uiStateMask, a_uiStateValue);

            if (pWidget)
                return pWidget;
        }
    }

    if (((TGUIWidgetInfo *)GetWidgetInfo())->GetComponentCount() == 0 ||
        (m_pStyle && m_pStyle->HitTest(this, a_iX, a_iY, m_uiState, m_pParameters, m_pComponentCaches))) {
        a_rX = a_iX;
        a_rY = a_iY;
        return this;
    }

    return TNULL;
}

TGUIWidget *TGUIWidget::Paint(TGUIDisplayContext *a_pDisplayContext, TGUIWidget *a_pFrom)
{
    if (m_oChildren.IsEmpty())
        return TNULL;

    TGUIWidget *pWidget = a_pFrom;
    if (!pWidget) {
        pWidget = m_oChildren.Head();
        a_pDisplayContext->PushClip(m_iXPos, m_iYPos, m_iWidth, m_iHeight);
    }

    TBOOL bStop = TFALSE;
    TGUIColour oColour(255, 255, 255, 255);

    while (TTRUE) {
        if (pWidget->IsVisible()) {
            a_pDisplayContext->PushClip(pWidget->m_iXPos, pWidget->m_iYPos, pWidget->m_iWidth, pWidget->m_iHeight);
            a_pDisplayContext->m_fTime = a_pDisplayContext->m_fCurrentTime + pWidget->m_fAnimSync;

            if (pWidget->m_fAlpha != 1.0f) {
                oColour.m_uiAlpha = (TUINT8)(TINT)(pWidget->m_fAlpha * 255.0f);
                a_pDisplayContext->PushModulateColour(oColour);
            }

            bStop = pWidget->OnPaint(a_pDisplayContext);

            if (!pWidget->m_oChildren.IsEmpty()) {
                pWidget = pWidget->m_oChildren.Head();
                continue;
            }

            a_pDisplayContext->PopClip();

            if (pWidget->m_fAlpha != 1.0f)
                a_pDisplayContext->PopModulateColour();
        }

        while (!pWidget->Next()->IsLinked()) {
            pWidget = pWidget->m_pParent;
            a_pDisplayContext->PopClip();

            if (pWidget->m_fAlpha != 1.0f)
                a_pDisplayContext->PopModulateColour();

            if (pWidget == this)
                return TNULL;
        }

        pWidget = pWidget->Next();

        if (bStop)
            return pWidget;
    }
}

// A function the original linker dropped left 0.0f and 1.0f here.
static TSTRIPPED TFLOAT TGUIWidget_StrippedConstants(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}

static inline void InsertStateVar(TGUIWidgetInfo *a_pWidgetInfo, const TGUIStateVarInfo &a_rcInfo)
{
    TBOOL bNotUnique;
    TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator> &rStateVars = a_pWidgetInfo->m_aStateVars;
    rStateVars.Insert(rStateVars.FindInsertionPoint(a_rcInfo, bNotUnique), a_rcInfo);
}

void TGUIWidget::DeclareStateVar(const TClass *a_pClass, const TCHAR *a_szName, TUINT a_uiMask,
                                 const TPString8 &a_rcCategory, TINT &a_rSortHint, TGUIWidgetInfo *a_pWidgetInfo,
                                 PropertySet *a_pPropertySet, PropertySet *a_pOrderedSet)
{
    // The info is a named object made from the created name, so the
    // created string is released before the insert and the info at the end.
    // It is inserted without AddStateVar (its Push sets the flag twice):
    // the original stores bNotUnique once, in FindInsertionPoint.
    TGUIStateVarInfo oInfo(TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName), a_uiMask);
    InsertStateVar(a_pWidgetInfo, oInfo);

    // The mask is set after the new-expression: the original stores it
    // after the created name is released.
    TGUIStateVarSpec *pSpec = new TGUIStateVarSpec(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName), PPropertyValue::TYPE_BOOL, a_rcCategory, TTRUE, a_pClass, a_rSortHint++,
        (TGUIStateVarSpec::t_Setter)&TGUIWidget::Set_state_property,
        (TGUIStateVarSpec::t_Getter)&TGUIWidget::Get_state_property);
    pSpec->m_uiMask = a_uiMask;

    a_pPropertySet->Push(pSpec);
    static_cast<OrderedPropertySet *>(a_pOrderedSet)->Push(pSpec);
}

TPString8 *TGUIWidget::GetDirectionName(NeighbourDirection a_eDirection) { return ms_apDirectionNames[a_eDirection]; }

TGUIWidget::NeighbourDirection TGUIWidget::GetDirectionEnum(const TPString8 &a_rName)
{
    for (TINT i = 0; i < NeighbourDirection_NUMOF; i++) {
        if (*ms_apDirectionNames[i] == a_rName)
            return (NeighbourDirection)i;
    }
    return NeighbourDirection_NUMOF;
}

//-----------------------------------------------------------------------------
// The class
//-----------------------------------------------------------------------------

