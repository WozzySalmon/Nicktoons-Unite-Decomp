// toshi/PPropertyReader.cpp (0x7F287130-0x7F28A998): PPropertyReader, as in
// OpenBarnyard's Plugins/PPropertyParser. PPropertyName's source file
// (0x7F2869F8-0x7F287130) is the unit before this one.

#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"

#include "game/TUnk80196100.h"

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
    // Not decompiled yet: the original is 0xBC bytes.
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

void PPropertyReader::AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock)
{
    // Not decompiled yet: the original is 0x750 bytes.
}

TBOOL PPropertyReader::Load(const TString8 &a_rcFileName, PProperties &a_rProperties, TBOOL a_bLowerCase)
{
    // Not decompiled yet: the original is 0x28C bytes.
}

TBOOL PPropertyReader::LoadPropertyName(TPString8 &a_rName, TPString8 &a_rSubName)
{
    // Not decompiled yet: the original is 0x618 bytes.
}

PPropertyValue PPropertyReader::Token2Value(const TFileLexerUTF8::Token &a_rcToken)
{
    switch (a_rcToken.GetType()) {
        case TFileLexer::TOKEN_INTEGER:
            return PPropertyValue(a_rcToken.m_uValue.iValue);
        case TFileLexer::TOKEN_UINTEGER:
            return PPropertyValue(a_rcToken.m_uValue.iValue);
        case TFileLexer::TOKEN_FLOAT:
            return PPropertyValue(a_rcToken.m_uValue.fValue);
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
    PProperties *pProperties = TNULL;
    {
        TFileLexerUTF8::Token oToken = m_pLexer->PeekNextToken(0);
        if ((TUINT)(oToken.m_eType - TFileLexer::TOKEN_IDENT) <= 1 ||
            oToken.m_eType == TFileLexer::TOKEN_COMMENT || oToken.m_eType == TFileLexer::TOKEN_INCLUDE) {
            pProperties = new PProperties();
            m_aBlockLines.FreeData();

            if (!LoadProperty(pProperties))
                pProperties = TNULL;
        }
    }
    return pProperties;
}

TBOOL PPropertyReader::LoadProperty(PProperties *a_pProperties)
{
    // Not decompiled yet: the original is 0xD14 bytes.
}

TBOOL PPropertyReader::ResolveIncludePath(const TString8 &a_rcIncludeName, TString8 &a_rOutPath)
{
    TINT iLength = a_rcIncludeName.Length();

    if (iLength <= 0)
        return TFALSE;

    TBOOL bShort = iLength < 5;
    TBOOL bNoExtension = bShort || a_rcIncludeName[iLength - 4] != '.';
    TBOOL bAbsolute = !bShort && a_rcIncludeName[1] == ':';

    TINT iSlash = m_strFileName.FindReverse('/', -1);
    TINT iBackSlash = m_strFileName.FindReverse('\\', -1);
    TINT iSeparator = (iSlash >= iBackSlash) ? iSlash : iBackSlash;

    if (iSeparator == -1 || bAbsolute) {
        a_rOutPath = a_rcIncludeName;
        return TTRUE;
    }

    a_rOutPath = m_strFileName;
    a_rOutPath.Truncate(iSeparator + 1);
    a_rOutPath.Concat(a_rcIncludeName);

    if (bNoExtension)
        a_rOutPath.Concat(".ini");

    return TTRUE;
}

TBOOL PPropertyReader::LoadInclude(const TString8 &a_rcPath, PProperties &a_rProperties)
{
    TBOOL bResult;

    if (a_rcPath == m_strFileName) {
        TString8 strWarning;
        strWarning.Format("Trying to nested include file '%s' inside itself", a_rcPath.m_pBuffer);
        Warning(strWarning);
        bResult = TFALSE;
    } else {
        PPropertyReader oReader;

        if (oReader.Load(a_rcPath, a_rProperties, TFALSE))
            bResult = TTRUE;
        else {
            TString8 strWarning;
            strWarning.Format("Failed to parse nested include file '%s'", a_rcPath.m_pBuffer);
            Warning(strWarning);
            bResult = TFALSE;
        }
    }

    return bResult;
}

TBOOL PPropertyReader::GetValue(PPropertyValue &a_rValue)
{
    // Not decompiled yet: the original is 0xB64 bytes.
}

TBOOL PPropertyReader::OnLexerParseError(PPropertyReader *a_pReader, TFileLexerUTF8 *a_pLexer,
                                         TFileLexerUTF8::ParseError *a_pError)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token(TFileLexer::TOKEN_EOF, a_pError->m_iLine);
    oError.m_szMessage = a_pError->m_szError;

    a_pReader->m_oEmitter.Throw(&oError);
    return TTRUE;
}

void PPropertyReader::Error(const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token(TFileLexer::TOKEN_EOF, 0);
    oError.m_szMessage = a_rcMessage.m_pBuffer;
    oError.m_szFileName = m_strFileName.m_pBuffer;

    m_oEmitter.Throw(&oError);
}

void PPropertyReader::Warning(const TString8 &a_rcMessage)
{
    const TString8 &msg = a_rcMessage;
    PPropertyReaderParseError oError;
    oError.m_oToken = TFileLexerUTF8::Token();
    oError.m_szMessage = msg.m_pBuffer;
    oError.m_szFileName = m_strFileName.m_pBuffer;

    m_oEmitter.Throw(&oError);
}

void PPropertyReader::Error(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = a_rcToken;
    oError.m_szMessage = a_rcMessage.m_pBuffer;

    m_oEmitter.Throw(&oError);

    if (m_bAssertOnError == TTRUE) {
        TString8 strError;
        strError.Format("%s(%d) : error : %s\n", m_strFileName.m_pBuffer, a_rcToken.m_iLine, a_rcMessage.m_pBuffer);
    }
}

void PPropertyReader::Warning(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage)
{
    PPropertyReaderParseError oError;
    oError.m_oToken = a_rcToken;
    oError.m_szMessage = a_rcMessage.m_pBuffer;

    m_oEmitter.Throw(&oError);
}

