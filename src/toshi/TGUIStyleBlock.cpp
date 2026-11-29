// Unit 0x7F281CE0-0x7F28210C: TGUIStyleBlock, as in OpenBarnyard
// (TGUI/TGUIStyleBlock.cpp).

#include <new>
#include "toshi/TGUIStyleBlock.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyWriter.h"
#include "toshi/TGUIDeserialisable.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TGUIManager.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS_NORUNTIME(TGUIStyleBlock, PPropertyBlock, 0x10000, 1);

// Created by this unit's static initialiser (as OpenBarnyard notes).
static TPString8Static s_strStyle("TGUIStyle");

TGUIStyleBlock::TGUIStyleBlock()
    : PPropertyBlock(TPString8::Create(TUnk80196050::GetTPString8Pool(), "style"), Priority(2))
{
}

TGUIStyleBlock::~TGUIStyleBlock()
{
}

TBOOL TGUIStyleBlock::Load(PPropertyReader *a_pReader)
{
    PProperties *pProperties = a_pReader->LoadPropertyBlock();
    if (pProperties) {
        TGUIManager *pManager = TGUIManager::GetSingleton();
        TGUIDeserialisable *pObject = TGUIDeserialisable::Create(pProperties);
        // Two exits with the same tail: the compiler merges them after
        // scheduling, and the warning's block is scheduled as one with its
        // own delete (one `if (!pObject || ...)` exit schedules differently).
        if (!pObject) {
            delete pProperties;
            return TFALSE;
        }

        if (!pObject->GetClass()->IsA(&TGUIStyle::ms_oClass)) {
            a_pReader->Warning("Top-level style is not a TGUIStyle!");
            delete pProperties;
            return TFALSE;
        }

        TGUIStyle *pStyle = static_cast<TGUIStyle *>(pObject);
        if (pStyle->Deserialise(pProperties) == TTRUE)
            pManager->AddStyleInstance(pStyle);
        else
            delete pStyle;

        delete pProperties;
        return TTRUE;
    }

    return TTRUE;
}

TBOOL TGUIStyleBlock::Save(PPropertyWriter *a_pWriter)
{
    TNodeList<TGUIStyle> *pStyles = TGUIManager::GetSingleton()->GetStyleInstanceList();
    TNodeList<TGUIStyle>::Iterator it = pStyles->Begin();
    TNodeList<TGUIStyle>::Iterator end = pStyles->End();
    for (; it != end;) {
        if (!a_pWriter->PutBlockHeader(m_strName))
            return TFALSE;

        PProperties oProperties;
        it->Serialise(&oProperties);
        if (!a_pWriter->PutPropertyBlock(&oProperties))
            return TFALSE;

        it++;
    }

    return TTRUE;
}
