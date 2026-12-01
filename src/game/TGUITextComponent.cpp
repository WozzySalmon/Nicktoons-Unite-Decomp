// Unit 0x7F2804F8-0x7F280CDC (was game/Unk7F2804F8.cpp): TGUITextComponent,
// the "Multiline Text" GUI component (OpenBarnyard's TGUITextComponent.cpp).
// The functions are in the original's order: dtk resolves the vtable's
// relocations against this object's function offsets.

#include <new>

#include "toshi/TGUITextComponent.h"
#include "toshi/TGUIManager.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"

TClass *TGUITextComponent::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUITextComponent::CreateTObject()
{
    return new TGUITextComponent();
}

TObject *TGUITextComponent::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) TGUITextComponent();
}

const TGUIComponentInfo *TGUITextComponent::GetComponentInfo() const
{
    return &ms_oComponentInfo;
}

TGUITextComponent::TGUITextComponent()
{
}

TGUITextComponent::TGUITextComponent(const TGUITextComponent &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUITextComponent::~TGUITextComponent()
{
}

TClass TGUITextComponent::ms_oClass("TGUITextComponent", &TGUIComponent::ms_oClass,
                                    TGUITextComponent::CreateTObject,
                                    TGUITextComponent::CreateTObjectInPlace,
                                    TGUITextComponent::InitialiseClass,
                                    TGUITextComponent::DeinitialiseClass, 0x10000,
                                    sizeof(TGUITextComponent), 4);

TGUITextComponentInfo TGUITextComponent::ms_oComponentInfo;

void TGUITextComponent::InitialiseClass()
{
    ms_oComponentInfo.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "text"));
    ms_oComponentInfo.SetComponentName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUITextComponent"));
    ms_oComponentInfo.SetComponentLabel(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Multiline Text"));
    TGUIManager::AddComponentClass(&ms_oComponentInfo);
}

void TGUITextComponent::DeinitialiseClass()
{
    ms_oComponentInfo.Clear();
}

TGUITextComponent *TGUITextComponent::Clone() const
{
    return new TGUITextComponent(*this);
}

TBOOL TGUITextComponent::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                          TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    if (a_iMaxWidth == -1) {
        a_rWidth = 0;
        a_rHeight = 0;
        return TFALSE;
    }

    m_aElements[Element_Text].FormatText(a_pParameters, a_rWidth, a_rHeight,
                                         (TINT16)(a_iMaxWidth - (m_iMarginLeft + m_iMarginRight)),
                                         (TINT16)(a_iMaxHeight - (m_iMarginTop + m_iMarginBottom)), TNULL);
    a_rWidth += m_iMarginLeft + m_iMarginRight;
    a_rHeight += m_iMarginTop + m_iMarginBottom;
    return TTRUE;
}

void TGUITextComponent::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                              const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    if (a_rcRect.m_iWidth <= 0 || a_rcRect.m_iHeight <= 0)
        return;

    TGUIFormattedText *pText = (TGUIFormattedText *)a_pCache->GetData(this);
    if (!pText) {
        pText = BuildCache(a_pParameters, a_pCache);
        a_pCache->SetData(this, pText);
    }

    a_pDisplayContext->DrawFormattedText(*pText, a_rcRect.m_iX + m_iMarginLeft, a_rcRect.m_iY + m_iMarginTop,
                                         a_rcRect.m_iWidth - m_iMarginLeft - m_iMarginRight,
                                         a_rcRect.m_iHeight - m_iMarginTop - m_iMarginBottom);
}

void TGUITextComponent::DestroyCache(void *a_pData) const
{
    if (a_pData)
        ((TGUIFormattedText *)a_pData)->Unk7F280BB4(3);
}

TGUIFormattedText *TGUITextComponent::BuildCache(PPropertyValue *a_pParameters, TGUIComponentCache *a_pCache) const
{
    TGUIFormattedText *pText = new TGUIFormattedText();
    TINT iWidth = a_pCache->GetBBox().m_iWidth - m_iMarginLeft - m_iMarginRight;
    TINT iHeight = a_pCache->GetBBox().m_iHeight - m_iMarginTop - m_iMarginBottom;
    m_aElements[Element_Text].FormatText(a_pParameters, iWidth, iHeight, iWidth, iHeight, pText);
    return pText;
}

// These two inline functions come after the static initialiser, in this order.
// Unk7F280BB4 is the formatted text's inline destructor: its argument is the
// C++ destructor flag (3 from DestroyCache's delete).
inline void TGUIFormattedText::Unk7F280BB4(TINT a_iFlag)
{
    DeleteAll();
    if (a_iFlag & 1)
        TFree(this);
}

inline TGUIElement *TGUITextComponent::GetElements() { return m_aElements; }
