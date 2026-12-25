// Unit 0x7F015978-0x7F015BD8: AVideoHudElement (include/game/AVideoHudElement.h).

#include <new>
#include "game/AVideoHudElement.h"

TDEFINE_CLASS(AVideoHudElement, TObject, 0x10000, 16);

AVideoHudElement::AVideoHudElement()
{
    m_uiUnk10 = 0;
    m_vec20 = TVector4::VEC_ZERO;
    m_vec30 = TVector4::VEC_ZERO;
    *(TUINT32 *)&m_aUnk40 = 0;
}

AVideoHudElement::~AVideoHudElement() {}

TBOOL AVideoHudElement::OnAttach() { return TTRUE; }
void AVideoHudElement::OnDetach() {}
void AVideoHudElement::Show() { m_uiShown = 1; }
void AVideoHudElement::Hide() { m_uiShown = 0; }
void AVideoHudElement::Update() {}
void AVideoHudElement::Reset() {}
