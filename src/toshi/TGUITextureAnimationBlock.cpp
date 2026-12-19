// Unit 0x7F28210C-0x7F283730 (was game/Unk7F28210C.cpp):
// TGUITextureAnimationBlock, as in OpenBarnyard
// (TGUI/TGUITextureAnimationBlock.cpp).

#include <new>
#include "toshi/TGUITextureAnimationBlock.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyWriter.h"
#include "toshi/TFileLexerUTF8.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUITextureAnimation.h"
#include "toshi/TGUITextureFactory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Pool.h"

TDEFINE_CLASS_NORUNTIME(TGUITextureAnimationBlock, PPropertyBlock, 0x10000, 1);

TGUITextureAnimationBlock::TGUITextureAnimationBlock()
    : PPropertyBlock(TPString8::Create(TUnk80196050::GetTPString8Pool(), "textureanimations"), Priority(1))
{
}

TGUITextureAnimationBlock::~TGUITextureAnimationBlock()
{
}

TBOOL TGUITextureAnimationBlock::Load(PPropertyReader *a_pReader)
{
    TGUIManager *pManager = TGUIManager::GetSingleton();
    TFileLexerUTF8 *pLexer = a_pReader->GetLexer();

    while (pLexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_STRING ||
           pLexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_IDENT) {
        // Default-constructed: the error below reports an empty token.
        TFileLexerUTF8::Token oToken;
        PPropertyValue oValue;
        TPString8 strName = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TPString8 strTexture = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TINT16 iTexture = pManager->FindTexture(strTexture);
        if (iTexture == -1) {
            a_pReader->Error(oToken, TString8("Couldn't find texture named '") + strTexture + "'");
            return TFALSE;
        }

        if (pManager->FindTextureSection(strName)) {
            // The message shows the texture name, not the section's name.
            a_pReader->Warning(TString8().Format("Texture section '%s' already declared!", strTexture.GetString8().m_pBuffer));
            return TFALSE;
        }

        TFLOAT fFrequency = a_pReader->Token2Value(pLexer->GetNextToken()).GetFloat();
        TINT iX = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iY = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iWidth = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iHeight = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TINT iRotation = a_pReader->Token2Value(pLexer->GetNextToken()).GetInteger();
        TBOOL bWrap = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();
        TBOOL bMirrorX = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();
        TBOOL bMirrorY = a_pReader->Token2Value(pLexer->GetNextToken()).GetBoolean();

        if (!a_pReader->GetValue(oValue) || !oValue.IsType(PPropertyValue::TYPE_ARRAY)) {
            a_pReader->Warning(TString8().Format("Expected list of texture coordinates!"));
            return TFALSE;
        }
        if (!oValue.GetArray()->CanBeTypeArray(PPropertyValue::TYPE_ARRAY, -1)) {
            a_pReader->Warning(TString8().Format("Expected list of texture coordinates!"));
            return TFALSE;
        }

        PPropertyValue oFrames(oValue);
        if (!pLexer->Expect(TFileLexer::TOKEN_SEMI))
            return TFALSE;

        TGUITextureAnimation *pAnimation = new TGUITextureAnimation(iTexture, strName, oFrames.GetArray()->Size(), fFrequency,
                                                                    iX, iY, iWidth, iHeight, iRotation, bWrap,
                                                                    bMirrorX, bMirrorY);
        for (TINT i = 0; i < oFrames.GetArray()->Size(); i++) {
            oValue = *oFrames.GetArray()->GetValue(i);
            PPropertyValueArray *pFrame = oValue.GetArray();
            if (!pFrame->CanBeTypeArray(PPropertyValue::TYPE_INT, 4)) {
                a_pReader->Warning(TString8().Format("Expected a set of texture coordinates!"));
                return TFALSE;
            }

            TGUITextureAnimation::Frame &rFrame = pAnimation->m_aFrames[i];
            TUINT16 uiX = TUINT16(pFrame->GetValue(0)->GetInteger());
            TUINT16 uiY = TUINT16(pFrame->GetValue(1)->GetInteger());
            TUINT16 uiWidth = TUINT16(pFrame->GetValue(2)->GetInteger());
            TUINT16 uiHeight = TUINT16(pFrame->GetValue(3)->GetInteger());
            rFrame.uiX = uiX;
            rFrame.uiY = uiY;
            rFrame.uiWidth = uiWidth;
            rFrame.uiHeight = uiHeight;
        }

        pManager->AddTextureSection(pAnimation);
    }
    return TTRUE;
}

TBOOL TGUITextureAnimationBlock::Save(PPropertyWriter *a_pWriter)
{
    TGUIManager *pManager = TGUIManager::GetSingleton();
    TNodeList<TGUITextureSection> *pSections = pManager->GetTextureSectionList();
    if (!a_pWriter->PutBlockHeader(m_strName))
        return TFALSE;

    TNodeList<TGUITextureSection>::Iterator it = pSections->Begin();
    TNodeList<TGUITextureSection>::Iterator itEnd = pSections->End();
    for (; it != itEnd; ++it) {
        TGUITextureSection *pSection = it;
        if (pSection->GetClass() != &TGUITextureAnimation::ms_oClass)
            continue;

        TGUITextureAnimation *pAnimation = static_cast<TGUITextureAnimation *>(pSection);
        PPropertyValue oFrames(new PPropertyValueArray());
        oFrames.GetArray()->SetNumElements(pAnimation->m_aFrames.Size());
        for (TINT i = 0; i < pAnimation->m_aFrames.Size(); i++) {
            PPropertyValue oFrame(new PPropertyValueArray());
            oFrame.GetArray()->SetNumElements(4);

            TUINT16 uiX, uiY, uiWidth, uiHeight;
            pAnimation->GetBBox(uiX, uiY, uiWidth, uiHeight, i + 1);
            *oFrame.GetArray()->GetValue(0) = PPropertyValue(TINT(uiX));
            *oFrame.GetArray()->GetValue(1) = PPropertyValue(TINT(uiY));
            *oFrame.GetArray()->GetValue(2) = PPropertyValue(TINT(uiWidth));
            *oFrame.GetArray()->GetValue(3) = PPropertyValue(TINT(uiHeight));
            *oFrames.GetArray()->GetValue(i) = oFrame;
        }

        a_pWriter->Put(pAnimation->m_strName);
        a_pWriter->PutSpace();
        a_pWriter->Put(pManager->GetTextureFactory()->GetTextureName(pAnimation->m_iTexture));
        a_pWriter->PutSpace();
        a_pWriter->Put(pAnimation->m_fFrequency);
        a_pWriter->PutSpace();
        a_pWriter->Unk7F28D9CC(pAnimation->m_uiX);
        a_pWriter->PutSpace();
        a_pWriter->Unk7F28D9CC(pAnimation->m_uiY);
        a_pWriter->PutSpace();
        a_pWriter->Unk7F28D9CC(pAnimation->m_uiWidth);
        a_pWriter->PutSpace();
        a_pWriter->Unk7F28D9CC(pAnimation->m_uiHeight);
        a_pWriter->PutSpace();
        a_pWriter->Unk7F28D9CC(pAnimation->m_uiRotation);
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(pAnimation->m_bWrap));
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(pAnimation->m_bMirrorX));
        a_pWriter->PutSpace();
        a_pWriter->Put(TBOOL(pAnimation->m_bMirrorY));
        a_pWriter->PutSpace();
        a_pWriter->Put(PPropertyValue(oFrames), 0);
        a_pWriter->PutEndLine();
    }

    return TTRUE;
}
