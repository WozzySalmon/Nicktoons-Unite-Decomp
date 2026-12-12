#ifndef TOSHI_TUNK8012DFF4_H
#define TOSHI_TUNK8012DFF4_H

class TGUIWidget;

// The screen's focus path: a stack of at most 32 widgets, with the count at 0.
struct TUnk8012DFF4 {
    TUnk8012DFF4() : m_iSize(0) {}

    TINT m_iSize;
    TGUIWidget *m_apWidgets[32];
};

#endif
