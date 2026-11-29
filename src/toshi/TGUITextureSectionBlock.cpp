// TGUITextureSectionBlock, the definition block of "[texturesections]" in
// the .gui files, as in OpenBarnyard (TGUI/TGUITextureSectionBlock.cpp).
// The code is in src/toshi/TGUITextureSectionBlock.cpp once linked.

#include <new>
#include "toshi/TGUITextureSectionBlock.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyWriter.h"
#include "toshi/TFileLexerUTF8.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TGUITextureFactory.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS_NORUNTIME(TGUITextureSectionBlock, PPropertyBlock, 0x10000, 1);

TGUITextureSectionBlock::TGUITextureSectionBlock()
    : PPropertyBlock(TPString8::Create(TUnk80196050::GetTPString8Pool(), "texturesections"), Priority(1))
{
}

TGUITextureSectionBlock::~TGUITextureSectionBlock()
{
}

TBOOL TGUITextureSectionBlock::Load(PPropertyReader *a_pReader)
{
    TGUIManager *pManager = TGUIManager::GetSingleton();
    TFileLexerUTF8 *pLexer = a_pReader->GetLexer();

    for (;;) {
        TFileLexerUTF8::Token oToken = pLexer->PeekNextToken(0);
        // The game only reads the second token's type.
        TFileLexerUTF8::TokenTypeResult oNext;
        TFileLexerUTF8::Unk7F2B6FAC(&oNext, pLexer, 0);
        if (oToken.GetType() != TFileLexer::TOKEN_STRING && oNext.m_eType != TFileLexer::TOKEN_IDENT)
            return TTRUE;

        // The game has this unused value; the animation block declares it too
        // before reading the token values.
        PPropertyValue oValue;
        TPString8 strName = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TPString8 strTexture = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TINT iX = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iY = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iWidth = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iHeight = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iRotation = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TBOOL bWrap = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();
        TBOOL bMirrorX = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();
        TBOOL bMirrorY = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();

        if (!pLexer->Expect(TFileLexer::TOKEN_SEMI))
            return TFALSE;

        TINT16 iTexture = pManager->FindTexture(strTexture);
        if (iTexture == -1) {
            // The game adds the TPString8 itself, not its characters
            // (the operator+ overload for a pooled string).
            a_pReader->Error(oToken, TString8("Couldn't find texture named '") + strTexture + "'");
            return TFALSE;
        }

        TGUITextureSection *pSection = pManager->FindTextureSection(strName);
        if (pSection)
            pSection->Set(iTexture, strName, iX, iY, iWidth, iHeight, iRotation, bWrap, bMirrorX, bMirrorY);
        else
            pManager->AddTextureSection(new TGUITextureSection(iTexture, strName, iX, iY, iWidth, iHeight,
                                                               iRotation, bWrap, bMirrorX, bMirrorY));
    }
}

TBOOL TGUITextureSectionBlock::Save(PPropertyWriter *a_pWriter)
{
    if (!a_pWriter->PutBlockHeader(m_strName))
        return TFALSE;

    TGUIManager *pManager = TGUIManager::GetSingleton();
    TNodeList<TGUITextureSection> *pSections = pManager->GetTextureSectionList();
    TNodeList<TGUITextureSection>::Iterator itObj = pSections->Begin();
    TNodeList<TGUITextureSection>::Iterator itEnd = pSections->End();
    if (itObj == itEnd)
        return TTRUE;

    const TClass *pClass = &TGUITextureSection::ms_oClass;
    for (; itObj != itEnd; itObj++) {
        TGUITextureSection *it = itObj;
        if (it->GetClass() != pClass)
            continue;

        a_pWriter->Put(it->m_strName);
        a_pWriter->PutSpace();
        a_pWriter->Put(pManager->GetTextureFactory()->GetTextureName(it->m_iTexture));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(it->m_uiX));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(it->m_uiY));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(it->m_uiWidth));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(it->m_uiHeight));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(it->m_uiRotation));
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(it->m_bWrap));
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(it->m_bMirrorX));
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(it->m_bMirrorY));
        a_pWriter->PutEndLine();
    }

    return TTRUE;
}
