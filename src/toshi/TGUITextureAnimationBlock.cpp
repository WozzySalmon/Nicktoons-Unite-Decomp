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

    for (;;) {
        TFileLexerUTF8::Token oToken = pLexer->PeekNextToken(0);
        PPropertyValue oValue;
        if (oToken.GetType() != TFileLexer::TOKEN_STRING && pLexer->PeekNextToken(0).GetType() != TFileLexer::TOKEN_IDENT)
            return TTRUE;
        TPString8 strName = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TPString8 strTexture = a_pReader->Token2Value(pLexer->GetNextToken()).GetTPString8();
        TINT16 iTexture = pManager->FindTexture(strTexture);
        if (iTexture == -1) {
            a_pReader->Error(oToken, TString8("Couldn't find texture named '") + strTexture + "'");
            return TFALSE;
        }

        if (pManager->FindTextureSection(strName)) {
            // The message shows the texture name, not the section's name.
            TString8 strWarning;
            strWarning.Format("Texture section '%s' already declared!", strTexture.GetString8().m_pBuffer);
            a_pReader->Warning(strWarning);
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

        if (!a_pReader->GetValue(oValue) || !oValue.IsType(PPropertyValue::TYPE_ARRAY) ||
            !oValue.GetArray()->CanBeTypeArray(PPropertyValue::TYPE_ARRAY, -1)) {
            TString8 strWarning;
            strWarning.Format("Expected list of texture coordinates!");
            a_pReader->Warning(strWarning);
            return TFALSE;
        }

        PPropertyValue oFrames(oValue);
        if (!pLexer->Expect(TFileLexer::TOKEN_SEMI))
            return TFALSE;

        PPropertyValueArray *pFrames = oFrames.GetArray();
        TGUITextureAnimation *pAnimation = new TGUITextureAnimation(iTexture, strName, pFrames->Size(), fFrequency,
                                                                    iX, iY, iWidth, iHeight, iRotation, bWrap,
                                                                    bMirrorX, bMirrorY);
        for (TINT i = 0; i < pFrames->Size(); i++) {
            oValue = *pFrames->GetValue(i);
            PPropertyValueArray *pFrame = oValue.GetArray();
            if (!pFrame->CanBeTypeArray(PPropertyValue::TYPE_INT, 4)) {
                TString8 strWarning;
                strWarning.Format("Expected a set of texture coordinates!");
                a_pReader->Warning(strWarning);
                return TFALSE;
            }

            TGUITextureAnimation::Frame &rFrame = pAnimation->m_aFrames[i];
            rFrame.uiX = TUINT16(pFrame->GetValue(0)->GetInteger());
            rFrame.uiY = TUINT16(pFrame->GetValue(1)->GetInteger());
            rFrame.uiWidth = TUINT16(pFrame->GetValue(2)->GetInteger());
            rFrame.uiHeight = TUINT16(pFrame->GetValue(3)->GetInteger());
        }

        pManager->AddTextureSection(pAnimation);
    }
}

TBOOL TGUITextureAnimationBlock::Save(PPropertyWriter *a_pWriter)
{
    if (!a_pWriter->PutBlockHeader(m_strName))
        return TFALSE;

    TGUIManager *pManager = TGUIManager::GetSingleton();
    TNodeList<TGUITextureSection> *pSections = pManager->GetTextureSectionList();
    TNodeList<TGUITextureSection>::Iterator it = pSections->Begin();
    TNodeList<TGUITextureSection>::Iterator itEnd = pSections->End();
    for (; it != itEnd; it++) {
        if (it->GetClass() != &TGUITextureAnimation::ms_oClass)
            continue;

        TGUITextureAnimation *pAnimation = static_cast<TGUITextureAnimation *>((TGUITextureSection *)it);
        TINT iNumFrames = pAnimation->m_aFrames.Size();

        PPropertyValue oFrames(new PPropertyValueArray());
        oFrames.GetArray()->Resize(iNumFrames);
        oFrames.GetArray()->SetSize(iNumFrames);
        for (TINT i = 0; i < iNumFrames; i++) {
            PPropertyValue oFrame(new PPropertyValueArray());
            oFrame.GetArray()->Resize(4);
            oFrame.GetArray()->SetSize(4);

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
        a_pWriter->Put(TUINT(pAnimation->m_uiX));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(pAnimation->m_uiY));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(pAnimation->m_uiWidth));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(pAnimation->m_uiHeight));
        a_pWriter->PutSpace();
        a_pWriter->Put(TUINT(pAnimation->m_uiRotation));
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
