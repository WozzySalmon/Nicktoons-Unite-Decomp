#ifndef TOSHI_TGUIWIDGET_H
#define TOSHI_TGUIWIDGET_H

#include "toshi/TGUIDeserialisable.h"

// The base of GUI widgets, as in OpenBarnyard (TGUI/TGUIWidget.h). Only its
// TClass object is used here; the class itself isn't decompiled yet.
class TGUIWidget : public TGUIDeserialisable {
public:
    static TClass ms_oClass;
};

#endif
