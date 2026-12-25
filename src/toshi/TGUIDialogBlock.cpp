// Unit 0x7F2817AC-0x7F281CE0 (was toshi/TGUIDialogBlock.cpp): TGUIDialogBlock,
// as in OpenBarnyard (TGUI/TGUIDialogBlock.cpp).

#include <new>
#include "toshi/TGUIDialogBlock.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyWriter.h"
#include "toshi/TPString8Static.h"
#include "toshi/TGUIDeserialisable.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIManager.h"
#include "toshi/TStringManager.h"

extern TPString8Static s_strSkuFunction __asm__("s_strSkuFunction");

TDEFINE_CLASS_NORUNTIME(TGUIDialogBlock, PPropertyBlock, 0x10000, 1);

TGUIDialogBlock::TGUIDialogBlock()
    : PPropertyBlock(TPString8::Create(TStringPools::GetTPString8Pool(), "dialog"), Priority(3))
{
}

TGUIDialogBlock::~TGUIDialogBlock()
{
}

TBOOL TGUIDialogBlock::Load(PPropertyReader *a_pReader)
{
    PProperties *pProperties = a_pReader->LoadPropertyBlock();
    if (!pProperties)
        return TTRUE;

    TGUIDeserialisable *pObject = TGUIDeserialisable::Create(pProperties);
    if (!pObject || !pObject->GetClass()->IsA(&TGUIWidget::ms_oClass)) {
        {
            TString8 strMessage("Top-level dialog is not a TGUIWidget!");
            a_pReader->Warning(strMessage);
        }
        delete pProperties;
        return TFALSE;
    }

    pObject->Deserialise(pProperties);
    TSumOfMinterms oSkuFunction;
    TGUIManager::ms_pSingleton->AddTopLevelInstance((TGUIWidget *)pObject, oSkuFunction);
    delete pProperties;
    return TTRUE;
}

TBOOL TGUIDialogBlock::Save(PPropertyWriter *a_pWriter)
{
    TGUIManager *pManager = TGUIManager::ms_pSingleton;
    TNodeList<TGUIManager::TopLevelInfo> &rInstances = pManager->GetTopLevelInstanceList();
    TNodeList<TGUIManager::TopLevelInfo>::Iterator it = rInstances.Begin();
    TNodeList<TGUIManager::TopLevelInfo>::Iterator itEnd = rInstances.End();

    while (it != itEnd) {
        if (!a_pWriter->PutBlockHeader(m_strName))
            return TFALSE;

        PProperties oProperties;
        TGUIManager::TopLevelInfo *pInfo = it;
        if (pInfo->m_oSkuFunction.Size() != 0) {
            oProperties.AddProperty(s_strSkuFunction.m_oString,
                                    PPropertyValue(pInfo->m_oSkuFunction.MakeFunctionString(
                                        TMinterm::ms_aEnglishOpNames, pManager->GetSkuArray())));
        }
        pInfo->m_pWidget->Serialise(&oProperties);

        if (!a_pWriter->PutPropertyBlock(&oProperties)) {
            return TFALSE;
        }
        it++;
    }
    return TTRUE;
}

// The dialog's SKU condition is always empty, so this string isn't read here.
TPString8Static s_strSkuFunction("skufunction");
