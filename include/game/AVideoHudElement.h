#ifndef GAME_AVIDEOHUDELEMENT_H
#define GAME_AVIDEOHUDELEMENT_H

#include "toshi/T2DList.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

// 0x50 bytes: a list node at 0x4 (like AHudElement), a word at 0xC that
// Show and Hide set, two vectors and a word at 0x40. No Toshi decomp has this
// class. The code is in src/game/AVideoHudElement.cpp.
class AVideoHudElement : public TObject, public T2GenericDList::Node {
    TDECLARE_CLASS();

public:
    AVideoHudElement();
    virtual ~AVideoHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual void Show();
    virtual void Hide();
    virtual void Update();
    virtual void Reset();

    TUINT32 m_uiShown;      // 0xC
    TUINT32 m_uiUnk10;      // 0x10
    TUINT8 m_aUnk14[0xC];   // 0x14
    TVector4 m_vec20;       // 0x20
    TVector4 m_vec30;       // 0x30
    TUINT8 m_aUnk40[0x10];  // 0x40
};

#endif
