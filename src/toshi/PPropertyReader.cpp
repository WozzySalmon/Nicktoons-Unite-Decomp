// toshi/PPropertyReader.cpp (0x7F287130-0x7F28A998): PPropertyReader, as in
// OpenBarnyard's Plugins/PPropertyParser. PPropertyName's source file
// (0x7F2869F8-0x7F287130) is the unit before this one.

#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"

#include "toshi/T2Locale.h"

// ---------------------------------------------------------------------------
// PPropertyReader

TClass *PPropertyReader::GetClass() const { return &ms_oClass; }
TObject *PPropertyReader::CreateTObject() { return new PPropertyReader(); }
TObject *PPropertyReader::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) PPropertyReader(); }
void PPropertyReader::InitialiseClass() {}
void PPropertyReader::DeinitialiseClass() {}

TClass PPropertyReader::ms_oClass("PPropertyReader", &TObject::ms_oClass, PPropertyReader::CreateTObject,
                                  PPropertyReader::CreateTObjectInPlace, PPropertyReader::InitialiseClass,
                                  PPropertyReader::DeinitialiseClass, 0x10000, sizeof(PPropertyReader), 4);
TPString8Static PPropertyReader::ms_strTrue("true");
TPString8Static PPropertyReader::ms_strFalse("false");

PPropertyReader::PPropertyReader()
    : m_strFileName((T2Allocator *)TNULL), m_pFile(TNULL), m_pLexer(TNULL), m_aDefinitionBlocks(10, 0),
      m_bLoadComments(TFALSE), m_bAssertOnError(TTRUE), m_aBlockLines(10, 0),
      m_oEmitter(this), m_oLexerListener()
{
}

PPropertyReader::~PPropertyReader()
{
    if (m_pFile)
        TFile::Destroy(m_pFile);

    if (m_pLexer)
        delete m_pLexer;
}

TBOOL PPropertyReader::Open(const TString8 &a_rcFileName, TINT a_iTokenLookahead)
{
    m_strFileName = a_rcFileName;

    if (m_pFile) {
        TFile::Destroy(m_pFile);
        m_pFile = TNULL;
    }

    if (m_pLexer) {
        delete m_pLexer;
        m_pLexer = TNULL;
    }

    m_pFile = TFile::Create(a_rcFileName, TFILEMODE_READ);
    if (m_pFile == TNULL) {
        TString8 strError;
        Error(strError.Format("Can't open file", a_rcFileName.m_pBuffer));
        return TFALSE;
    }

    m_pLexer = new TFileLexerUTF8(m_pFile, a_iTokenLookahead);
    m_pLexer->SetOutputComments(m_bLoadComments);
    m_oLexerListener.Connect(m_pLexer->GetParseErrorEmitter(), this, (TGenericListener::t_Callback)OnLexerParseError, 0);
    return TTRUE;
}

TBOOL PPropertyReader::Open(const TString8 &a_rcFileName, TFile *a_pFile, TINT a_iTokenLookahead)
{
    m_strFileName = a_rcFileName;

    if (m_pFile) {
        TFile::Destroy(m_pFile);
        m_pFile = TNULL;
    }

    if (m_pLexer) {
        delete m_pLexer;
        m_pLexer = TNULL;
    }

    m_pFile = a_pFile;
    m_pLexer = new TFileLexerUTF8(m_pFile, a_iTokenLookahead);
    m_pLexer->SetOutputComments(m_bLoadComments);
    m_oLexerListener.Connect(m_pLexer->GetParseErrorEmitter(), this, (TGenericListener::t_Callback)OnLexerParseError, 0);
    return TTRUE;
}

void PPropertyReader::Close()
{
    if (m_pFile) {
        TFile::Destroy(m_pFile);
        m_pFile = TNULL;
    }

    if (m_pLexer) {
        delete m_pLexer;
        m_pLexer = TNULL;
    }
}

// Adds the block to the ones sorted by name (after any of the same name).
void PPropertyReader::AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock)
{
    TSortedArray<DefinitionBlock, DefinitionBlockSort> &rBlocks = m_aDefinitionBlocks;
    TBOOL bNotUnique = TFALSE;
    DefinitionBlock oBlock(a_pBlock->m_strName, a_pBlock);
    rBlocks.Insert(rBlocks.FindInsertionPoint(oBlock, bNotUnique), oBlock);
}

// Stand-in for the removed Load() that reads each "[name]" block with its
// definition block (OpenBarnyard's PPropertyReader::Load()): the linker left
// it out (TSTRIPPED), but its warning stays here in .rodata.
static TSTRIPPED const TCHAR *PPropertyReader_StrippedLoadWarning()
{
    return "Unknown block labelled '%s' found -- skipping";
}

TBOOL PPropertyReader::Load(const TString8 &a_rcFileName, PProperties &a_rProperties, TBOOL a_bLowerCase)
{
    if (!Open(a_rcFileName, 2))
        return TFALSE;

    if (a_bLowerCase)
        m_pLexer->SetFlag(TFileLexerUTF8::FLAG_LOWERCASE, TTRUE);

    TFileLexerUTF8::Token oToken = m_pLexer->PeekNextToken(0);

    if (oToken.m_eType != TFileLexer::TOKEN_EOF) {
        m_aBlockLines.FreeData();

        if (LoadProperty(&a_rProperties)) {
            {
                TFileLexerUTF8::Token oNextToken = m_pLexer->PeekNextToken(0);

                if (oNextToken.m_eType != TFileLexer::TOKEN_EOF) {
                    // A walk over the loaded properties whose body is compiled
                    // out (the original keeps both iterators on the stack).
                    TDList<PProperty>::Iterator it = a_rProperties.m_llProperties.IteratorBegin();
                    TDList<PProperty>::Iterator end = a_rProperties.m_llProperties.IteratorEnd();
                    while (it != end)
                        ++it;

                    Warning("Unexpected data at end of file!");
                    // Out of oNextToken's scope: its destructor runs here,
                    // before the shared Close() (OpenBarnyard's early return
                    // puts the success path first instead).
                    goto failed;
                }
            }

            // NOTE: the file isn't closed when it succeeds
            return TTRUE;
        }
    }

failed:
    Close();
    return TFALSE;
}

TBOOL PPropertyReader::LoadPropertyName(TPString8 &a_rName, TPString8 &a_rSubName)
{
    TFileLexerUTF8::Token oCloseToken;
    TFileLexerUTF8::Token oToken = m_pLexer->GetNextToken();
    TFileLexerUTF8::Token oNextToken = m_pLexer->PeekNextToken(0);

    if (oToken.GetType() != TFileLexer::TOKEN_IDENT && oToken.GetType() != TFileLexer::TOKEN_STRING) {
        Error(oToken, "Expecting property name to be identifer");
        return TFALSE;
    }

    a_rName = oToken.GetString();

    if (oNextToken.GetType() == TFileLexer::TOKEN_OPENSQR) {
        m_pLexer->GetNextToken();
        TFileLexerUTF8::Token oSubNameToken = m_pLexer->GetNextToken();

        if (m_pLexer->Expect(TFileLexer::TOKEN_CLOSESQR, oCloseToken) != TTRUE) {
            Error(oCloseToken, "Expected close bracket after property sub-name");
            return TFALSE;
        }

        if (oSubNameToken.GetType() == TFileLexer::TOKEN_IDENT || oSubNameToken.GetType() == TFileLexer::TOKEN_STRING) {
            a_rSubName = oSubNameToken.GetString();
        } else if (oSubNameToken.GetType() == TFileLexer::TOKEN_INTEGER) {
            a_rSubName = TPString8::Create(TUnk80196050::GetTPString8Pool(), oSubNameToken.GetInteger());
        } else {
            Error(oSubNameToken, "Expecting property subname to be identifier or integer");
            return TFALSE;
        }
    }

    return TTRUE;
}

PPropertyValue PPropertyReader::Token2Value(const TFileLexerUTF8::Token &a_rcToken)
{
    switch (a_rcToken.GetType()) {
        case TFileLexer::TOKEN_INTEGER:
            return PPropertyValue(a_rcToken.GetInteger());
        case TFileLexer::TOKEN_UINTEGER:
            return PPropertyValue(a_rcToken.GetUInteger());
        case TFileLexer::TOKEN_FLOAT:
            return PPropertyValue(a_rcToken.GetFloat());
        case TFileLexer::TOKEN_STRING:
            return PPropertyValue(a_rcToken.GetString());
        case TFileLexer::TOKEN_IDENT: {
            const TPString8 &strValue = a_rcToken.GetString();
            if (strValue.m_pPtr == ms_strTrue.m_oString.m_pPtr)
                return PPropertyValue((unsigned char)1);
            if (strValue.m_pPtr == ms_strFalse.m_oString.m_pPtr)
                return PPropertyValue((unsigned char)0);
            return PPropertyValue(a_rcToken.GetString());
        }
        default:
            return PPropertyValue();
    }
}

// Stand-in for the removed inline LoadBlockHeader(): keeps the three block
// header error strings in their original order in .rodata.
TSTRIPPED TBOOL PPropertyReader::LoadBlockHeader(TPString8 &a_rName)
{
    TFileLexerUTF8::Token oToken;
    if (!m_pLexer->Expect(TFileLexer::TOKEN_OPENSQR, oToken)) {
        Error(oToken, TString8("Block header not found (expected '[')"));
        return TFALSE;
    }
    if (!m_pLexer->Expect(TFileLexer::TOKEN_IDENT, oToken)) {
        Error(oToken, TString8("Block header not found (expected identifier)"));
        return TFALSE;
    }
    if (!m_pLexer->Expect(TFileLexer::TOKEN_CLOSESQR, oToken)) {
        Error(oToken, TString8("Block header not found (expected ']')"));
        return TFALSE;
    }
    a_rName = oToken.GetString();
    return TTRUE;
}

PProperties *PPropertyReader::LoadPropertyBlock()
{
    if (m_pLexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_EOF)
        return TNULL;

    PProperties *pProperties = new PProperties();
    m_aBlockLines.FreeData();

    // NOTE: the properties leak if it fails
    if (!LoadProperty(pProperties))
        return TNULL;

    return pProperties;
}

// Loads properties into a_pProperties until the end of the block ('}',
// consumed), the end of the file, or a token that can't start a property.
TBOOL PPropertyReader::LoadProperty(PProperties *a_pProperties)
{
    // Changed by the "name.name" paths, only reset after an assignment.
    PProperties *pProperties = a_pProperties;
    TFileLexerUTF8::Token oSemiToken;

    while (TTRUE) {
        TFileLexerUTF8::Token oToken = m_pLexer->PeekNextToken(0);

        if (oToken.GetType() == TFileLexer::TOKEN_CLOSEBRACE) {
            // The end of the block
            if (m_aBlockLines.Size() > 0)
                m_aBlockLines.SetSize(m_aBlockLines.Size() - 1);

            m_pLexer->GetNextToken();
            return TTRUE;
        }

        if (oToken.GetType() == TFileLexer::TOKEN_EOF && m_aBlockLines.Size() != 0) {
            Error(oToken, TString8().Format("Unexpected end of file in middle of property block (started at line %d)",
                                            m_aBlockLines.Back()));

            if (m_aBlockLines.Size() > 0)
                m_aBlockLines.SetSize(m_aBlockLines.Size() - 1);

            return TFALSE;
        }

        if (oToken.GetType() == TFileLexer::TOKEN_INCLUDE) {
            TPString8 strInclude = oToken.GetString();
            TString8 strPath;

            if (ResolveIncludePath(strInclude.GetString8(), strPath)) {
                // Always loaded into the properties of the call, not those of
                // a "name.name" path.
                if (LoadInclude(strPath, *a_pProperties)) {
                    m_pLexer->GetNextToken();
                    continue;
                }

                return TFALSE;
            }

            // NOTE: not a failure: the include token then ends the block
            // as a token that can't start a property.
            TString8 strError;
            Error(oToken, strError.Format("Invalid #include filename '%s'", strInclude.GetString()));
        }

        if (oToken.GetType() != TFileLexer::TOKEN_IDENT && oToken.GetType() != TFileLexer::TOKEN_STRING &&
            oToken.GetType() != TFileLexer::TOKEN_COMMENT)
            return TTRUE;

        TPString8 strComment;
        TPString8 strName;
        TPString8 strSubName;

        if (oToken.GetType() == TFileLexer::TOKEN_COMMENT) {
            // Only the last comment before the property is kept.
            do {
                strComment = oToken.GetString();
                m_pLexer->GetNextToken();
                TFileLexerUTF8::Token oNextToken = m_pLexer->PeekNextToken(0);
                oToken = oNextToken;
            } while (oToken.GetType() == TFileLexer::TOKEN_COMMENT);
        }

        TINT iLine = oToken.GetLine();

        if (!LoadPropertyName(strName, strSubName))
            return TFALSE;

        PPropertyName oName(strName, strSubName);
        TFileLexerUTF8::Token oOperatorToken = m_pLexer->GetNextToken();

        switch (oOperatorToken.GetType()) {
            case TFileLexer::TOKEN_OPENBRACE: {
                // A nested block
                m_aBlockLines.Push(oOperatorToken.GetLine());

                PProperties *pNewProperties = new PProperties(pProperties);

                {
                    PPropertyValue oValue(pNewProperties);
                    pProperties->AddCommentedProperty(oName, oValue, strComment, iLine);
                }

                if (!LoadProperty(pNewProperties))
                    return TFALSE;

                break;
            }
            case TFileLexer::TOKEN_DOT: {
                // name.name: continue in the properties of the first name,
                // created if needed.
                const PPropertyValue *pValue = pProperties->GetProperty(oName);

                if (pValue == TNULL) {
                    PProperties *pNewProperties = new PProperties(pProperties);
                    PPropertyValue oValue(pNewProperties);
                    PProperties *pParent = pProperties;

                    pProperties = pNewProperties;
                    pParent->AddCommentedProperty(oName, oValue, strComment, iLine);
                }
                else {
                    pProperties = pValue->GetProperties();
                }

                break;
            }
            case TFileLexer::TOKEN_SEMI: {
                // A property without a value
                PPropertyValue oValue;
                pProperties->AddCommentedProperty(oName, oValue, strComment, iLine);
                break;
            }
            case TFileLexer::TOKEN_EQUAL: {
                PPropertyValue oValue;

                if (!GetValue(oValue))
                    return TFALSE;

                pProperties->AddCommentedProperty(oName, oValue, strComment, iLine);

                if (!m_pLexer->Expect(TFileLexer::TOKEN_SEMI, oSemiToken)) {
                    TString8 strError;
                    Error(oSemiToken, strError.Format("Expected semicolon at end of property assignment"));
                    return TFALSE;
                }

                pProperties = a_pProperties;
                break;
            }
            default: {
                TString8 strError;
                Error(oOperatorToken,
                      strError.Format("Unexpected operator after property '%s'", oName.GetString().GetString()));
                return TFALSE;
            }
        }
    }
}

TBOOL PPropertyReader::ResolveIncludePath(const TString8 &a_rcIncludeName, TString8 &a_rOutPath)
{
    TINT iLength = a_rcIncludeName.Length();
    TBOOL bNoExtension = TFALSE;

    if (iLength <= 0)
        return TFALSE;

    if (iLength < 5 || a_rcIncludeName[iLength - 4] != '.')
        bNoExtension = TTRUE;
    TBOOL bAbsolute = iLength >= 5 && a_rcIncludeName[1] == ':';
    TINT iSeparator = TMath::Max(m_strFileName.FindReverse('/', -1), m_strFileName.FindReverse('\\', -1));

    if (iSeparator == -1 || bAbsolute) {
        a_rOutPath = a_rcIncludeName;
        return TTRUE;
    }

    a_rOutPath = m_strFileName;
    a_rOutPath.Truncate(iSeparator + 1);
    a_rOutPath += a_rcIncludeName;

    if (bNoExtension)
        a_rOutPath += ".ini";

    return TTRUE;
}

TBOOL PPropertyReader::LoadInclude(const TString8 &a_rcPath, PProperties &a_rProperties)
{
    if (a_rcPath == m_strFileName) {
        TString8 strWarning;
        strWarning.Format("Trying to nested include file '%s' inside itself", a_rcPath.m_pBuffer);
        Warning(strWarning);

        return TFALSE;
    }

    PPropertyReader oReader;

    if (!oReader.Load(a_rcPath, a_rProperties, TFALSE)) {
        TString8 strWarning;
        strWarning.Format("Failed to parse nested include file '%s'", a_rcPath.m_pBuffer);
        Warning(strWarning);
        return TFALSE;
    }

    return TTRUE;
}

TBOOL PPropertyReader::GetValue(PPropertyValue &a_rValue)
{
    TFileLexerUTF8::Token oToken = m_pLexer->PeekNextToken(0);

    if (oToken.GetType() == TFileLexer::TOKEN_OPENBRACE) {
        // An array: { value, value... }
        PPropertyValueArray *pArray = new PPropertyValueArray(3);
        m_pLexer->GetNextToken();

        while (TTRUE) {
            if (m_pLexer->PeekNextToken(0).GetType() == TFileLexer::TOKEN_CLOSEBRACE) {
                m_pLexer->GetNextToken();
                break;
            }

            if (!GetValue(pArray->PushBack())) {
                delete pArray;
                return TFALSE;
            }

            TFileLexerUTF8::Token oNextToken = m_pLexer->GetNextToken();

            if (oNextToken.GetType() == TFileLexer::TOKEN_COMMA)
                continue;

            if (oNextToken.GetType() == TFileLexer::TOKEN_CLOSEBRACE)
                break;

            Error(oNextToken, "Expected a comma or close brace inside a list");
            delete pArray;
            return TFALSE;
        }

        a_rValue = pArray;
    }
    else if (oToken.GetType() == TFileLexer::TOKEN_DOLLAR) {
        // A localised string: $123 (a name, $Name, leaves the value unchanged)
        m_pLexer->GetNextToken();
        oToken = m_pLexer->GetNextToken();

        if (oToken.GetType() != TFileLexer::TOKEN_IDENT) {
            if (oToken.GetType() == TFileLexer::TOKEN_INTEGER) {
                const TWCHAR *wszString = T2Locale::ms_pSingleton->GetString(oToken.GetInteger());

                if (wszString) {
                    a_rValue = wszString;
                }
                else if (m_bAssertOnError != TTRUE) {
                    Warning(oToken, TString8().Format("Localised string numbered '%d' not found in locale!",
                                                      oToken.GetInteger()));
                    a_rValue = 0;
                }
            }
            else {
                Error(oToken, "Expected identifier after '$' for localised string name");
                return TFALSE;
            }
        }
    }
    else if (m_pLexer->PeekNextToken(1).GetType() == TFileLexer::TOKEN_OPENSQR) {
        // A reference to a property: name[subname]
        TPString8 strName;
        TPString8 strSubName;

        LoadPropertyName(strName, strSubName);
        a_rValue = PPropertyValue(PPropertyName(strName, strSubName));
    }
    else {
        m_pLexer->GetNextToken();
        a_rValue = Token2Value(oToken);

        if (!a_rValue.IsDefined()) {
            Error(oToken, "Expected a value");
            return TFALSE;
        }
    }

    return TTRUE;
}

TBOOL PPropertyReader::OnLexerParseError(PPropertyReader *a_pReader, TFileLexerUTF8 *a_pLexer,
                                         TFileLexerUTF8::ParseError *a_pError)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token(TFileLexer::TOKEN_EOF, a_pError->m_iLine);
    oError.m_szMessage = a_pError->m_szError;

    a_pReader->m_oEmitter.Throw(oError);
    return TTRUE;
}

void PPropertyReader::Warning(const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token();
    oError.m_szMessage = a_rcMessage.m_pBuffer;
    oError.m_szFileName = m_strFileName.m_pBuffer;

    m_oEmitter.Throw(oError);
}

void PPropertyReader::Error(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = a_rcToken;
    oError.m_szMessage = a_rcMessage.m_pBuffer;

    m_oEmitter.Throw(oError);

    if (m_bAssertOnError == TTRUE) {
        TString8 strError;
        strError.Format("%s(%d) : error : %s\n", m_strFileName.m_pBuffer, a_rcToken.m_iLine, a_rcMessage.m_pBuffer);
    }
}

void PPropertyReader::Error(const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token(TFileLexer::TOKEN_EOF, 0);
    oError.m_szMessage = a_rcMessage.m_pBuffer;
    oError.m_szFileName = m_strFileName.m_pBuffer;

    m_oEmitter.Throw(oError);
}

void PPropertyReader::Warning(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = a_rcToken;
    oError.m_szMessage = a_rcMessage.m_pBuffer;

    m_oEmitter.Throw(oError);
}

