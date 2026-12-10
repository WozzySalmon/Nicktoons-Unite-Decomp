// Unit 0x7F26546C-0x7F268718: TGUIPropertySpec, TGUIPropertySpecSimple and
// TGUIScreen, as in OpenBarnyard's Toshi/TGUI (TGUIPropertySpec.cpp,
// TGUIPropertySpecSimple.cpp and TGUIScreen.cpp).
#include <new>
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIAudioContext.h"
#include "toshi/TGUISoundFactory.h"
#include "toshi/TGUIWindow.h"
#include "toshi/TGUIActionMap.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TStringManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"

extern TPString8 lbl_80197534 __asm__("lbl_80197534");
static TINT lbl_80197528 __asm__("lbl_80197528");
extern TGUIWidgetInfo lbl_8012E28C __asm__("lbl_8012E28C");

// Provided by other units; their owners aren't visible in this one.
extern void Unk7F273224(TGUIWidget *a_pWidget) __asm__("fn_7F273224");
extern TBOOL CanFocus__7TGUIWidget(TGUIWidget *a_pWidget) __asm__("fn_7F273E0C");
extern TBOOL Unk7F273CA0(TGUIWidget *a_pWidget) __asm__("fn_7F273CA0");
extern TGUIWidget *Unk7F273AE4(TGUIWidget *a_pWidget) __asm__("fn_7F273AE4");
extern TGUIWidget *Unk7F2749C0(TGUIWidget *a_pWidget) __asm__("fn_7F2749C0");
extern TGUIWidget *FindFocusNeighbour__10TGUIWindowP10TGUIWidgetQ210TGUIWidget18NeighbourDirection(
    TGUIWidget *a_pWidget, TGUIWidget *a_pFrom, TGUIWidget::NeighbourDirection a_eDirection);
extern TINT Unk7F2743C8(TGUIScreen *a_pScreen, TGUIInputContext *a_pContext, TINT a_iUnk) __asm__("fn_7F2743C8");
extern void Unk7F274908(void *a_pWidget, void *a_pManager, void *a_pPre, void *a_pPost)
    __asm__("fn_7F274908");
extern void Unk7F273CD0(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY, TINT *a_pX, TINT *a_pY)
    __asm__("fn_7F273CD0");
extern void Unk7F274C44(void) __asm__("fn_7F274C44");
void Unk7F267EB4(TGUIWidget *a_pWidget);
void Unk7F267EE8(TGUIWidget *a_pWidget);
extern void Unk7F273F5C(void *a_pUnk, TINT a_iA, TINT a_iB) __asm__("fn_7F273F5C");

extern void *Unk7F0060D4(void *a_pUnk) __asm__("Top__t6TStack2ZP16TGUIInputManageri8");

static TBOOL IsWidgetOrDescendant(TGUIWidget *a_pWidget, TGUIWidget *a_pAncestor);

// The focus path is a stack of at most 32 widgets; its count is the first word.
extern TUnk8012DFF4 s_oFocusPath;
static void Unk7F268580(TUnk8012DFF4 *a_pStack, TGUIWidget **a_ppWidget);
static TBOOL Unk7F2685A4(TUnk8012DFF4 *a_pStack);
static TGUIWidget **Unk7F2685B4(TUnk8012DFF4 *a_pStack);

// ---------------------------------------------------------------------------
// TGUIPropertySpec
// ---------------------------------------------------------------------------

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName)
    : TUnk7F26546C(PPropertyValue::TYPE_UNDEF)
{
    m_strName.m_pPtr = TNULL;
    m_strName = a_rName;
    m_strUnknown.m_pPtr = TNULL;
    m_strUnknown = lbl_80197534;
    m_bAutoInstall = TFALSE;
    m_pSourceClass = TNULL;
    m_iSortHint = 0;
    m_eKind = KIND_VALUE;
}

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType,
                                   const TPString8 &a_rcUnknown, TBOOL a_bAutoInstall,
                                   const TClass *a_pSourceClass, TINT a_iSortHint)
    : TUnk7F26546C(a_pType)
{
    m_strName.m_pPtr = TNULL;
    m_strName = a_rName;
    m_strUnknown.m_pPtr = TNULL;
    m_strUnknown = a_rcUnknown;
    m_bAutoInstall = a_bAutoInstall;
    m_pSourceClass = a_pSourceClass;
    m_iSortHint = a_iSortHint;
    m_eKind = KIND_VALUE;
}

TGUIPropertySpec::TGUIPropertySpec(const TPString8 &a_rName, const TClass *a_pType,
                                   const TPString8 &a_rcUnknown, TBOOL a_bAutoInstall,
                                   const TClass *a_pSourceClass, TINT a_iSortHint,
                                   TINT a_iEnumCount, const TCHAR *const *a_ppEnumNames)
    : TUnk7F26546C(a_pType, a_rName, a_rcUnknown)
{
    m_bAutoInstall = a_bAutoInstall;
    m_pSourceClass = a_pSourceClass;
    m_iSortHint = a_iSortHint;
    m_eKind = KIND_ENUMERATED;
    m_iEnumCount = a_iEnumCount;
    m_pEnumNames = new TPString8[a_iEnumCount];
    for (TINT i = 0; i < m_iEnumCount; i++)
        m_pEnumNames[i] = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_ppEnumNames[i], TNULL);
}

TGUIPropertySpec::TGUIPropertySpec(const TGUIPropertySpec &a_rcOther)
    : TUnk7F26546C(a_rcOther)
{
    m_bAutoInstall = a_rcOther.m_bAutoInstall;
    m_pSourceClass = a_rcOther.m_pSourceClass;
    m_eKind = a_rcOther.m_eKind;
    switch (m_eKind) {
        case KIND_ENUMERATED:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            m_pEnumNames = new TPString8[m_iEnumCount];
            for (TINT i = 0; i < m_iEnumCount; i++)
                m_pEnumNames[i] = a_rcOther.m_pEnumNames[i];
            break;
        case KIND_CLASS_NAME:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            break;
    }
}

TGUIPropertySpec::~TGUIPropertySpec()
{
    if (m_eKind == KIND_ENUMERATED && m_pEnumNames)
        delete[] m_pEnumNames;
}

TGUIPropertySpec &TGUIPropertySpec::operator=(const TGUIPropertySpec &a_rcOther)
{
    m_pType = a_rcOther.m_pType;
    m_strName = a_rcOther.m_strName;
    m_strUnknown = a_rcOther.m_strUnknown;
    m_bAutoInstall = a_rcOther.m_bAutoInstall;
    m_pSourceClass = a_rcOther.m_pSourceClass;
    m_iSortHint = a_rcOther.m_iSortHint;
    switch (m_eKind) {
        case KIND_ENUMERATED:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            if (m_pEnumNames)
                delete[] m_pEnumNames;
            if (!a_rcOther.m_pEnumNames) {
                m_pEnumNames = TNULL;
            }
            else {
                m_pEnumNames = new TPString8[m_iEnumCount];
                for (TINT i = 0; i < m_iEnumCount; i++)
                    m_pEnumNames[i] = a_rcOther.m_pEnumNames[i];
            }
            break;
        case KIND_CLASS_NAME:
            m_iEnumCount = a_rcOther.m_iEnumCount;
            break;
    }
    return *this;
}

TINT TGUIPropertySpec::GetEnumValue(const TPString8 &a_rName) const
{
    for (TINT i = 0; i < m_iEnumCount; i++) {
        if (m_pEnumNames[i] == a_rName)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// TGUIPropertySpecSimple
// ---------------------------------------------------------------------------

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName)
    : TGUIPropertySpec(a_rName), m_fnSet(TNULL), m_fnGet(TNULL)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter,
                                               t_Getter a_pGetter, const TClass *a_pType,
                                               const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                                               const TClass *a_pSourceClass, TINT a_iSortHint)
    : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint),
      m_fnSet(a_pSetter), m_fnGet(a_pGetter)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPString8 &a_rName, t_Setter a_pSetter,
                                               t_Getter a_pGetter, const TClass *a_pType,
                                               const TPString8 &a_rcCategory, TBOOL a_bAutoInstall,
                                               const TClass *a_pSourceClass, TINT a_iSortHint,
                                               TINT a_iEnumCount, const TCHAR *const *a_ppEnumNames)
    : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint,
                       a_iEnumCount, a_ppEnumNames),
      m_fnSet(a_pSetter), m_fnGet(a_pGetter)
{
}

TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TGUIPropertySpecSimple &a_rcOther)
    : TGUIPropertySpec(a_rcOther), m_fnSet(a_rcOther.m_fnSet), m_fnGet(a_rcOther.m_fnGet),
      m_fnValidate(a_rcOther.m_fnValidate)
{
}

TGUIPropertySpecSimple::~TGUIPropertySpecSimple() {}

TGUIPropertySpec *TGUIPropertySpecSimple::Clone() const
{
    return new TGUIPropertySpecSimple(*this);
}

void TGUIPropertySpecSimple::set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
{
    (a_pObject->*m_fnSet)(a_rcValue);
}

PPropertyValue TGUIPropertySpecSimple::get(const TGUIDeserialisable *a_pObject) const
{
    return (a_pObject->*m_fnGet)();
}

TBOOL TGUIPropertySpecSimple::validate(const TGUIDeserialisable *a_pObject,
                                       const PPropertyValue &a_rcValue) const
{
    return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnValidate)(a_rcValue);
}

// ---------------------------------------------------------------------------
// TGUIScreen
// ---------------------------------------------------------------------------

TClass *TGUIScreen::GetClass() const { return &ms_oClass; }
TObject *TGUIScreen::CreateTObject() { return TNULL; }
TObject *TGUIScreen::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }

TGUIScreen::TGUIScreen()
    : TGUIWidget(), TGUIInputManager(),
      m_pUnk9C(TNULL), m_pUnkA0(this), m_pUnkA4(this),
      m_oFocusChangeEmitter(this), m_oRolloverEmitter(this), m_oScreenPaintEmitter(this),
      m_pDisplayContext(TNULL), m_pAudioContext(TNULL), m_pInputContext(TNULL),
      m_iInputManagerTop(0), m_pFocusedWindow(TNULL), m_pFocusedWidget(TNULL),
      m_pPointerGrabWidget(TNULL), m_aFocusGrabs(4, 4), m_pWidgetUnderPointer(this),
      m_bRolloverUpdated(TTRUE), m_bAllowRolloverUpdate(TTRUE), m_iPointerX(0), m_iPointerY(0),
      m_fPointerSpeed(1.0f), m_iNavigateSound(0), m_iNavigateFailSound(0),
      m_pPointerImage(TNULL), m_iPointerHotSpotX(0), m_iPointerHotSpotY(0),
      m_bPointerVisible(TFALSE), m_pPaintContinuation(TNULL), m_iUnknown(0),
      m_iPointerAccelThreshold1(6), m_iPointerAccelThreshold2(10), m_iPointerAccelMode(1)
{
    m_aFocusGrabs.Push(TNULL);
    m_apInputManagers[m_iInputManagerTop] = this;

    TGUISoundFactory *pFactory = TGUIManager::GetSingleton()->GetSoundFactory();
    m_iNavigateSound = pFactory->GetSoundID(PPropertyName(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIScreen", TNULL),
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "navigate", TNULL)));
    m_iNavigateFailSound = pFactory->GetSoundID(PPropertyName(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIScreen", TNULL),
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "navigate_fail", TNULL)));
}

TGUIScreen::TGUIScreen(const TGUIScreen &a_rcOther)
    : TGUIWidget(a_rcOther), TGUIInputManager(),
      m_pUnk9C(TNULL), m_pUnkA0(this), m_pUnkA4(this),
      m_oFocusChangeEmitter(this), m_oRolloverEmitter(this), m_oScreenPaintEmitter(this),
      m_pDisplayContext(a_rcOther.m_pDisplayContext), m_pAudioContext(a_rcOther.m_pAudioContext),
      m_pInputContext(a_rcOther.m_pInputContext), m_iInputManagerTop(0),
      m_pFocusedWindow(TNULL), m_pFocusedWidget(TNULL), m_pPointerGrabWidget(TNULL),
      m_aFocusGrabs(4, 4), m_pWidgetUnderPointer(this), m_bRolloverUpdated(TFALSE),
      m_bAllowRolloverUpdate(TTRUE), m_iPointerX(0), m_iPointerY(0),
      m_fPointerSpeed(a_rcOther.m_fPointerSpeed),
      m_pPointerImage(a_rcOther.m_pPointerImage),
      m_bPointerVisible(a_rcOther.m_bPointerVisible), m_pPaintContinuation(TNULL), m_iUnknown(0)
{
    m_aFocusGrabs.Push(TNULL);
    *(TGUIInputManager **)Unk7F0060D4(&m_iInputManagerTop) = (TGUIInputManager *)this;
}

TGUIScreen::~TGUIScreen()
{
    Unk7F273224(this);
}

void TGUIScreen::InitialiseClass()
{
    TGUIDeserialisable::CreatePropertySets(ms_oPropertySet, ms_oPropertySetOrdered, *TGUIWidget::ms_oPropertySet);
    TPString8 strCategory = TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIScreen", TNULL);
    ms_pWidgetInfo.SetWidgetName(strCategory);
    ms_pWidgetInfo.SetWidgetLabel(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Screen", TNULL));
    ms_pWidgetInfo.SetProperties(ms_oPropertySet, ms_oPropertySetOrdered);
    ms_pWidgetInfo.AddStateVars(lbl_8012E28C.m_aStateVars);
    ms_pWidgetInfo.SetConcrete(TFALSE);
    ms_pWidgetInfo.m_aComponentNames.Clear();
    TGUIManager::AddWidgetClass(&ms_pWidgetInfo);
}

void TGUIScreen::DeinitialiseClass()
{
    ms_pWidgetInfo.Clear();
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
    ms_oPropertySetOrdered = TNULL;
    ms_oPropertySet = TNULL;
}

TGUIWidget *TGUIScreen::Clone() const { return new TGUIScreen(*this); }
void TGUIScreen::Pack() { Unk7F274C44(); }
void TGUIScreen::Layout(TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) { m_bLayoutValid = TTRUE; }

void TGUIScreen::SetInputContext(TGUIInputContext *a_pInputContext)
{
    if (m_pInputContext)
        m_pInputContext->SetScreen(TNULL);
    m_pInputContext = a_pInputContext;
    if (a_pInputContext)
        a_pInputContext->SetScreen(this);
}

// The input manager at the top of the stack (the screen itself at index 0).
TGUIInputManager *TGUIScreen::GetInputManager() { return m_apInputManagers[m_iInputManagerTop]; }
void TGUIScreen::PushInputManager(TGUIInputManager *a_pManager)
{
    if (++m_iInputManagerTop < MAX_INPUT_MANAGERS)
        m_apInputManagers[m_iInputManagerTop] = a_pManager;
}
void TGUIScreen::PopInputManager(TGUIInputManager *a_pManager)
{
    if (--m_iInputManagerTop < 0)
        m_iInputManagerTop = 0;
}

void TGUIScreen::Unk7F266CE8(TGUIWidget *a_pFrom)
{
    if (!IsVisible())
        return;
    TINT iPhase;
    if (!a_pFrom) {
        m_pDisplayContext->PushClip(0, 0, m_iWidth, m_iHeight);
        iPhase = 0;
        m_oScreenPaintEmitter.Throw((void *)&iPhase);
    }
    m_pPaintContinuation = TGUIWidget::Paint(m_pDisplayContext, a_pFrom);
    if (!m_pPaintContinuation) {
        iPhase = 1;
        m_oScreenPaintEmitter.Throw((void *)&iPhase);
        if (m_pPointerImage && m_bPointerVisible) {
            TGUIColour oColour;
            m_pDisplayContext->Imp_DrawTextureSection(m_pPointerImage, oColour,
                                                      m_iPointerX - m_iPointerHotSpotX,
                                                      m_iPointerY - m_iPointerHotSpotY,
                                                      m_pPointerImage->GetWidth(),
                                                      m_pPointerImage->GetHeight(),
                                                      TGUIAlignment_Left, TGUIAlignment_Top);
        }
        m_pDisplayContext->PopClip();
    }
}

void TGUIScreen::ChangeWidgetFocus(TGUIWidget *a_pWidget, TBOOL a_bExact)
{
    TGUIWidget *pWidget = a_pWidget;
    TGUIWidget *pGrab = m_aFocusGrabs[m_aFocusGrabs.Size() - 1];
    if (pGrab) {
        if (!pWidget || !IsWidgetOrDescendant(pWidget, pGrab))
            pWidget = pGrab;
    }
    if (pWidget && pWidget != this) {
        pWidget = pWidget->AllowsFocus(pWidget);
        if (!pWidget->AcceptsFocus() && pWidget == Unk7F273AE4(pWidget))
            pWidget = TNULL;
    }
    if (!pWidget) {
        pWidget = this;
        for (TINT i = m_aFocusGrabs.Size() - 1; i >= 0; i--)
            pWidget = m_aFocusGrabs[i];
    }
    if (!CanFocus__7TGUIWidget(pWidget) || !pWidget->AcceptsFocus())
        pWidget = this;
    if (!a_bExact && pWidget->GetClass()->IsA(&TGUIWindow::ms_oClass))
        pWidget = ((TGUIWindow *)pWidget)->GetAutoFocus();
    if (pWidget == m_pFocusedWidget)
        return;

    TGUIWidget *pOldFocus = m_pFocusedWidget;
    TGUIWidget *pCommonAncestor = this;
    if (pOldFocus) {
        pCommonAncestor = Unk7F2749C0(pWidget);
        for (TGUIWidget *pLosing = pOldFocus; pLosing != pCommonAncestor; pLosing = Unk7F273AE4(pLosing)) {
            Unk7F273F5C(pLosing, TGUIWidget::State_Focused, 0);
            pLosing->NotifyFocusLost(pWidget, pOldFocus);
        }
    }
    m_pFocusedWidget = pWidget;
    m_pFocusedWindow = Unk7F273AE4(pWidget);
    if (pWidget != pCommonAncestor) {
        for (TGUIWidget *pGaining = pWidget; pGaining != pCommonAncestor; pGaining = Unk7F273AE4(pGaining))
            Unk7F268580(&s_oFocusPath, &pGaining);
    }
    else {
        Unk7F268580(&s_oFocusPath, &pWidget);
    }
    while (!Unk7F2685A4(&s_oFocusPath)) {
        TGUIWidget *pGaining = *Unk7F2685B4(&s_oFocusPath);
        Unk7F273F5C(pGaining, TGUIWidget::State_Focused, TGUIWidget::State_Focused);
        pGaining->NotifyFocusGained(pWidget, pOldFocus);
    }
    if (m_pInputContext)
        m_pInputContext->UpdateStatusDisplay();
    m_oFocusChangeEmitter.Throw((void *)&pOldFocus);
}

TBOOL TGUIScreen::MoveFocus(TGUIWidget::NeighbourDirection a_eDirection)
{
    if (!m_pFocusedWidget || m_pFocusedWidget == this)
        return TFALSE;
    TGUIWidget *pNeighbour = ((TGUIWindow *)m_pFocusedWindow)->FindFocusNeighbour(m_pFocusedWidget, a_eDirection);
    if (pNeighbour && pNeighbour != m_pFocusedWidget) {
        m_pAudioContext->PlaySound(m_iNavigateSound);
        ChangeWidgetFocus(pNeighbour, TTRUE);
        return TTRUE;
    }
    return TFALSE;
}

void TGUIScreen::Unk7F2672C0(TGUIWidget *a_pWidget)
{
    if (a_pWidget != m_pPointerGrabWidget)
        return;
    TGUIWidget *pParent = a_pWidget->m_pParent;
    if (!m_bRolloverUpdated) {
        TGUIInputManager *pManager = *(TGUIInputManager **)Unk7F0060D4(&m_iInputManagerTop);
        pManager->DoRolloverUpdate();
    }
    Unk7F274908(pParent, m_pWidgetUnderPointer,
                (void *)&Unk7F267EB4, (void *)&Unk7F267EE8);
    m_pPointerGrabWidget = TNULL;
}

void TGUIScreen::Unk7F26734C(TGUIWidget *a_pWidget)
{
    for (TINT i = m_aFocusGrabs.Size() - 1; i >= 0; i--) {
        if (m_aFocusGrabs[i] == a_pWidget) {
            m_aFocusGrabs.Erase(m_aFocusGrabs.IteratorAt(i));
            return;
        }
    }
}

TBOOL TGUIScreen::OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    if (TGUIWidget::OnButtonPress(a_pEvent, a_uiActions) == 1)
        return TTRUE;
    if ((a_uiActions & Action_Navigate) && m_pFocusedWidget != this && m_pFocusedWidget) {
        a_pEvent->m_pSource->StartRepeat(a_pEvent->m_iDoodad, 0.5f, 0.25f);
        if (a_uiActions & Action_North) return MoveFocus(TGUIWidget::NeighbourDirection_North);
        else if (a_uiActions & Action_East) return MoveFocus(TGUIWidget::NeighbourDirection_East);
        else if (a_uiActions & Action_South) return MoveFocus(TGUIWidget::NeighbourDirection_South);
        else if (a_uiActions & Action_West) return MoveFocus(TGUIWidget::NeighbourDirection_West);
    }
    return TFALSE;
}

TBOOL TGUIScreen::OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    if (TGUIWidget::OnButtonRepeat(a_pEvent, a_uiActions) == 1)
        return TTRUE;
    if ((a_uiActions & Action_Navigate) && m_pFocusedWidget != this && m_pFocusedWidget) {
        if (a_uiActions & Action_North) return MoveFocus(TGUIWidget::NeighbourDirection_North);
        else if (a_uiActions & Action_East) return MoveFocus(TGUIWidget::NeighbourDirection_East);
        else if (a_uiActions & Action_South) return MoveFocus(TGUIWidget::NeighbourDirection_South);
        else if (a_uiActions & Action_West) return MoveFocus(TGUIWidget::NeighbourDirection_West);
    }
    return TFALSE;
}

TBOOL TGUIScreen::OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    TUINT uiMask = a_uiActions & Action_Navigate;
    if (uiMask == 0)
        return TGUIWidget::OnButtonRelease(a_pEvent, a_uiActions);
    return TFALSE;
}

TBOOL TGUIScreen::DoButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    if (a_uiActions & Action_PointerClick) {
        if (!m_bRolloverUpdated) {
            TGUIInputManager *pManager = *(TGUIInputManager **)Unk7F0060D4(&m_iInputManagerTop);
            pManager->DoRolloverUpdate();
        }
        ChangeWidgetFocus(m_pWidgetUnderPointer, TTRUE);
        if (m_pWidgetUnderPointer != this && m_pFocusedWidget == this)
            return TTRUE;
    }
    for (TGUIWidget *pWidget = m_pFocusedWidget; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->OnButtonPress(a_pEvent, a_uiActions) == 1)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIScreen::DoButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    for (TGUIWidget *pWidget = m_pFocusedWidget; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->OnButtonRepeat(a_pEvent, a_uiActions) == 1)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIScreen::DoButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    for (TGUIWidget *pWidget = m_pFocusedWidget; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->OnButtonRelease(a_pEvent, a_uiActions) == 1)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIScreen::DoAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    for (TGUIWidget *pWidget = m_pFocusedWidget; pWidget; pWidget = pWidget->m_pParent) {
        if (pWidget->OnAxisMove(a_pEvent, a_uiActions) == 1)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIScreen::DoPointerMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
{
    return NotifyInputEvent(a_pEvent);
}

void TGUIScreen::DoRolloverUpdate()
{
    TINT iX = 0, iY = 0;
    TGUIWidget *pWidget = Unk7F2746FC(m_iPointerX, m_iPointerY, &iX, &iY, 4, 4);
    Unk7F267C1C(pWidget, iX, iY);
}

TBOOL TGUIScreen::NotifyInputEvent(TInputInterface::InputEvent *a_pEvent)
{
    TUINT uiActions = TGUIManager::GetSingleton()->m_oActionMap.FindMapping(a_pEvent->m_iDoodad);
    TGUIInputManager *pManager = *(TGUIInputManager **)Unk7F0060D4(&m_iInputManagerTop);
    if (uiActions & Action_PointerMove) {
        TBOOL bResult = pManager->DoPointerMove(a_pEvent, uiActions);
        if (m_bAllowRolloverUpdate)
            pManager->DoRolloverUpdate();
        return bResult;
    }
    switch (a_pEvent->m_eEventType) {
        case TInputInterface::EVENT_TYPE_GONE_DOWN:
            return pManager->DoButtonPress(a_pEvent, uiActions);
        case TInputInterface::EVENT_TYPE_GONE_UP:
            return pManager->DoButtonRelease(a_pEvent, uiActions);
        case TInputInterface::EVENT_TYPE_REPEAT:
            return pManager->DoButtonRepeat(a_pEvent, uiActions);
        case TInputInterface::EVENT_TYPE_VIRTUAL:
        case TInputInterface::EVENT_TYPE_MOVED:
            return pManager->DoAxisMove(a_pEvent, uiActions);
        default:
            return TFALSE;
    }
}

static TBOOL IsWidgetOrDescendant(TGUIWidget *a_pWidget, TGUIWidget *a_pAncestor)
{
    for (TGUIWidget *p = a_pWidget; p; p = p->m_pParent) {
        if (p == a_pAncestor)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TGUIScreen::SetPointerPosition(TINT a_iX, TINT a_iY)
{
    TINT iX = TMath::Max(0, TMath::Min((TINT)m_iWidth - 1, a_iX));
    TINT iY = TMath::Max(0, TMath::Min((TINT)m_iHeight - 1, a_iY));
    if (iX == m_iPointerX && iY == m_iPointerY)
        return TFALSE;
    m_iPointerX = iX;
    m_iPointerY = iY;
    return TTRUE;
}

void TGUIScreen::SetPointerVisible(TBOOL a_bVisible)
{
    if (a_bVisible != m_bPointerVisible) {
        m_bPointerVisible = a_bVisible;
        if (a_bVisible == TTRUE)
            SetPointerPosition(m_iWidth / 2, m_iHeight / 2);
    }
}

TBOOL TGUIScreen::Unk7F267C1C(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY)
{
    TGUIWidget *aEvent[2];
    if (m_pPointerGrabWidget) {
        if (a_pWidget != m_pWidgetUnderPointer) {
            if (a_pWidget == m_pPointerGrabWidget)
                m_pPointerGrabWidget->OnPointerEnter();
            else if (m_pWidgetUnderPointer == m_pPointerGrabWidget)
                m_pWidgetUnderPointer->OnPointerExit();
            aEvent[0] = m_pWidgetUnderPointer;
            aEvent[1] = a_pWidget;
            m_pWidgetUnderPointer = a_pWidget;
            m_oRolloverEmitter.Throw((void *)aEvent);
        }
        m_pPointerGrabWidget->TransformDeviceToWidget(m_iPointerX, m_iPointerY, a_iX, a_iY);
        return m_pPointerGrabWidget->OnPointerMove(a_iX, a_iY);
    }
    TGUIWidget *pWidget = a_pWidget;
    TGUIWidget *pGrab = m_aFocusGrabs[m_aFocusGrabs.Size() - 1];
    if (pGrab && !pGrab->IsAncestorOf(pWidget))
        pWidget = this;
    if (pWidget != m_pWidgetUnderPointer) {
        Unk7F274908(m_pWidgetUnderPointer, pWidget, (void *)&Unk7F267EB4, (void *)&Unk7F267EE8);
        aEvent[0] = m_pWidgetUnderPointer;
        aEvent[1] = pWidget;
        m_pWidgetUnderPointer = pWidget;
        m_oRolloverEmitter.Throw((void *)aEvent);
    }
    for (TGUIWidget *pTarget = m_pWidgetUnderPointer; pTarget; pTarget = pTarget->m_pParent) {
        if (pTarget->OnPointerMove(a_iX, a_iY) == 1)
            return TTRUE;
        a_iX += pTarget->m_iXPos;
        a_iY += pTarget->m_iYPos;
    }
    return TFALSE;
}

void TGUIScreen::ApplyPointerAccel(TINT &a_rX, TINT &a_rY)
{
    if ((a_rX < 0 ? -a_rX : a_rX) > m_iPointerAccelThreshold1 && m_iPointerAccelMode != 0)
        a_rX *= 2;
    TINT iAbsX = a_rX < 0 ? -a_rX : a_rX;
    if (iAbsX > m_iPointerAccelThreshold1 && m_iPointerAccelMode == 2)
        a_rX *= 2;
    if ((a_rY < 0 ? -a_rY : a_rY) > m_iPointerAccelThreshold1 && m_iPointerAccelMode != 0)
        a_rY *= 2;
    TINT iAbsY = a_rY < 0 ? -a_rY : a_rY;
    if (iAbsY > m_iPointerAccelThreshold1 && m_iPointerAccelMode == 2)
        a_rY *= 2;
}

// ---------------------------------------------------------------------------
// Small functions of this unit, some of them inline in the original and
// therefore emitted after the static initialiser.
// ---------------------------------------------------------------------------

static void Unk7F268580(TUnk8012DFF4 *a_pStack, TGUIWidget **a_ppWidget)
{
    a_pStack->m_apWidgets[a_pStack->m_iSize] = *a_ppWidget;
    ++a_pStack->m_iSize;
}

static TBOOL Unk7F2685A4(TUnk8012DFF4 *a_pStack) { return a_pStack->m_iSize == 0; }

static TGUIWidget **Unk7F2685B4(TUnk8012DFF4 *a_pStack)
{
    TINT iSize = a_pStack->m_iSize - 1;
    a_pStack->m_iSize = iSize;
    if (iSize < 0)
        a_pStack->m_iSize = 0;
    return &a_pStack->m_apWidgets[a_pStack->m_iSize];
}

TClass TGUIScreen::ms_oClass("TGUIScreen", &TGUIWidget::ms_oClass, TGUIScreen::CreateTObject,
                             TGUIScreen::CreateTObjectInPlace, TGUIScreen::InitialiseClass,
                             TGUIScreen::DeinitialiseClass, 0x10000, sizeof(TGUIScreen), 1);
TGUIWidgetInfo TGUIScreen::ms_pWidgetInfo;
TGUIDeserialisable::PropertySet *TGUIScreen::ms_oPropertySet = TNULL;
TGUIDeserialisable::PropertySet *TGUIScreen::ms_oPropertySetOrdered = TNULL;
TUnk8012DFF4 s_oFocusPath;

// Inline in the original, emitted after the static initialiser.
TBOOL TGUIScreen::Deserialise(const PProperties *a_pProperties) { return TFALSE; }
TBOOL TGUIScreen::Serialise(PProperties *a_pProperties) { return TFALSE; }
TGUIDeserialisable::PropertySet *TGUIScreen::GetPropertyInfoSet() const { return ms_oPropertySet; }
TGUIDeserialisable::PropertySet *TGUIScreen::GetPropertyInfoOrderedSet() const { return ms_oPropertySetOrdered; }
void *TGUIScreen::GetWidgetInfo() { return &ms_pWidgetInfo; }
TGUIWidget *TGUIScreen::AllowsFocus(TGUIWidget *a_pWidget) { return a_pWidget; }
void TGUIScreen::NotifyDescendantAddition(TGUIWidget *a_pWidget)
{
    if (!m_pPointerGrabWidget)
        CanFocus__7TGUIWidget(a_pWidget);
    a_pWidget->Unknown_0x40();
    TGUIWidget::NotifyDescendantAddition(a_pWidget);
}
void TGUIScreen::NotifyDescendantRemoval(TGUIWidget *a_pWidget)
{
    for (TINT i = m_aFocusGrabs.Size() - 1; i >= 0; i--) {
        TGUIWidget *pGrab = m_aFocusGrabs[i];
        if (pGrab && (pGrab == a_pWidget || pGrab->IsDescendantOf(a_pWidget)))
            m_aFocusGrabs.Erase(m_aFocusGrabs.IteratorAt(i));
    }
    if (m_pFocusedWidget &&
        (m_pFocusedWidget == a_pWidget || m_pFocusedWidget->IsDescendantOf(a_pWidget)))
        ChangeWidgetFocus(a_pWidget->m_pParent, TFALSE);
    if (m_pPointerGrabWidget &&
        (m_pPointerGrabWidget == a_pWidget || m_pPointerGrabWidget->IsDescendantOf(a_pWidget)))
        Unk7F2672C0(m_pPointerGrabWidget);
    if (m_pWidgetUnderPointer &&
        (m_pWidgetUnderPointer == a_pWidget || m_pWidgetUnderPointer->IsDescendantOf(a_pWidget))) {
        Unk7F274908(m_pWidgetUnderPointer, a_pWidget->m_pParent, (void *)&Unk7F267EB4,
                    (void *)&Unk7F267EE8);
        TGUIWidget *aEvent[2];
        aEvent[0] = m_pWidgetUnderPointer;
        aEvent[1] = a_pWidget;
        m_pWidgetUnderPointer = a_pWidget->m_pParent;
        m_oRolloverEmitter.Throw((void *)aEvent);
    }
    TGUIWidget::NotifyDescendantRemoval(a_pWidget);
}

void TGUIScreen::NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent)
{
    if (m_pWidgetUnderPointer &&
        (m_pWidgetUnderPointer == a_pWidget || m_pWidgetUnderPointer->IsDescendantOf(a_pWidget))) {
        TINT iX, iY;
        TGUIWidget *aEvent[2];
        TGUIWidget *pWidget = Unk7F2746FC(m_iPointerX, m_iPointerY, &iX, &iY, 5, 5);
        if (!pWidget)
            pWidget = this;
        aEvent[0] = m_pWidgetUnderPointer;
        aEvent[1] = pWidget;
        m_pWidgetUnderPointer = pWidget;
        m_oRolloverEmitter.Throw((void *)aEvent);
        Unk7F274908(a_pOldParent, m_pWidgetUnderPointer, (void *)&Unk7F267EB4,
                    (void *)&Unk7F267EE8);
    }
    TGUIWidget::NotifyDescendantRemoved(a_pWidget, a_pOldParent);
}

void Unk7F267EB4(TGUIWidget *a_pWidget) { a_pWidget->OnPointerExit(); }
void Unk7F267EE8(TGUIWidget *a_pWidget) { a_pWidget->OnPointerEnter(); }
void TGUIScreen::NotifyFocusGained() {}
void TGUIScreen::Unk7F267F1C(TGUIWidget *a_pWidget)
{
    Unk7F26734C(a_pWidget);
    if (m_pFocusedWidget && IsWidgetOrDescendant(m_pFocusedWidget, a_pWidget))
        ChangeWidgetFocus(a_pWidget->m_pParent, TFALSE);
    if (m_pPointerGrabWidget && IsWidgetOrDescendant(m_pPointerGrabWidget, a_pWidget))
        Unk7F2672C0(m_pPointerGrabWidget);
    if (m_pWidgetUnderPointer && IsWidgetOrDescendant(m_pWidgetUnderPointer, a_pWidget)) {
        Unk7F274908(m_pWidgetUnderPointer, a_pWidget->m_pParent,
                    (void *)&Unk7F267EB4, (void *)&Unk7F267EE8);
        TGUIWidget *pOld = m_pWidgetUnderPointer;
        m_pWidgetUnderPointer = a_pWidget->m_pParent;
        TGUIWidget *aEvent[2] = { pOld, m_pWidgetUnderPointer };
        m_oRolloverEmitter.Throw((void *)aEvent);
    }
}
