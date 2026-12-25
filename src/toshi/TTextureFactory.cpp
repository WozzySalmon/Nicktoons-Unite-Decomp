// Unit 0x7F2A6EC8-0x7F2A7224 (was toshi/TTextureFactory.cpp): TTextureFactory
// (include/toshi/TTextureFactory.h), as in OpenBarnyard.

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TTextureResource.h"
#include "toshi/TString8.h"

// An empty function the game calls with each formatted string (in
// toshi/TString.cpp).
void DebugPrintString(const TString8 &a_rString) __asm__("DebugPrintString__FRC8TString8");

// The debug print (OpenBarnyard's TTRACE) as an inline wrapper.
static inline void TDebugPrint(const TString8 &a_rString) { DebugPrintString(a_rString); }

TDEFINE_CLASS_NORUNTIME(TTextureFactory, TResource, 0x10000, 1);

TTextureFactory::~TTextureFactory()
{
}

void TTextureFactory::Dump() const
{
    TUINT uiTexIndex = 0;
    for (TUINT32 i = 0; i < NUM_LISTS; i++) {
        const TNodeList<NameEntry> *pList = &m_aLists[i];
        for (TNodeList<NameEntry>::Iterator it = pList->Begin(); it != pList->End(); it++) {
            NameEntry *pEntry = it;
            TString8 strText;
            TDebugPrint(strText.Format("[%d] Texture [%s]: W=%d , H=%d\n", uiTexIndex++, pEntry->GetName(),
                                       pEntry->GetTexture()->GetWidth(), pEntry->GetTexture()->GetHeight()));
        }
    }
}

void TTextureFactory::DeregisterTexture(TTextureResource *a_pTexture)
{
    if (a_pTexture->m_pNameEntry) {
        a_pTexture->m_pNameEntry->Remove();
        delete a_pTexture->m_pNameEntry;
    }
}
