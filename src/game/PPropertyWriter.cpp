// Unit 0x7F28CCCC-0x7F28DF4C: PPropertyWriter, as in OpenBarnyard's
// Plugins/PPropertyParser/PPropertyWriter. Writes the .gui property files.

#include <new>
#include "toshi/PPropertyWriter.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString16.h"
#include "toshi/TMemory.h"

// The character flags table used by isalpha/isalnum in this Toshi version.
extern const TUINT8 lbl_800B6591[];

TDEFINE_CLASS(PPropertyWriter, TObject, 0x10000, 4);

PPropertyWriter::PPropertyWriter()
    : m_pFile(TNULL), m_aDefinitionBlocks(10, 0), m_iWriteBufferUsed(0), m_bPrintUnsignedAsHex(TTRUE)
{
    m_pWriteBuffer = (TCHAR *)TMalloc(WRITE_BUFFER_SIZE, TNULL, TNULL, -1);
}

PPropertyWriter::~PPropertyWriter()
{
    if (m_pFile) {
        FlushWriteBuffer();
        TFile::Destroy(m_pFile);
    }

    if (m_pWriteBuffer)
        TFree(m_pWriteBuffer);

}

// Stand-ins for functions the original linker stripped (declared TSTRIPPED
// in the header): their strings come first in this unit's .rodata.
TBOOL PPropertyWriter::Open(const TString8 &a_rcFileName)
{
    Error(TString8("Can't save: ") + a_rcFileName);
    return TFALSE;
}

TBOOL PPropertyWriter::Open(const TString8 &a_rcFileName, TFile *a_pFile)
{
    Error(TString8("Can't save: ") + a_rcFileName);
    return TFALSE;
}

void PPropertyWriter::Close()
{
    if (m_pFile)
        m_pFile->Destroy();
}

TBOOL PPropertyWriter::PutPropertyName(const TPString8 &a_rcName, const TPString8 &a_rcSubName)
{
    return Put(a_rcName) && PutLiteral("[") && Put(a_rcSubName) && PutLiteral("]");
}

TBOOL PPropertyWriter::PutBlockHeader(const TPString8 &a_rcName)
{
    TString8 strName(a_rcName.GetString8().m_pBuffer);
    return BufferCPrintf("\n[%s]\n", strName.m_pBuffer) > 0;
}

TBOOL PPropertyWriter::PutPropertyBlock(const PProperties *a_pProperties)
{
    return PutPropertyBlock(0, a_pProperties);
}

TBOOL PPropertyWriter::PutPropertyBlock(TINT a_iIndent, const PProperties *a_pProperties)
{
    TQList<PProperty> &rProperties = const_cast<PProperties *>(a_pProperties)->GetProperties();

    TQList<PProperty>::Iterator it = rProperties.Begin();
    TQList<PProperty>::Iterator end = rProperties.End();

    if (it != end) {
        do {
            const PProperty &rcProperty = *it;
            const PPropertyValue &rcValue = rcProperty.GetValue();

            if (rcValue.IsType(PPropertyValue::TYPE_PROPS)) {
                if (!Put('\t', a_iIndent) || !Put(rcProperty.GetName()) || BufferCPrintf(" {\n") < 0)
                    return TFALSE;
                if (!PutPropertyBlock(a_iIndent + 1, rcValue.GetProperties()) || !Put('\t', a_iIndent) || BufferCPrintf("}\n") < 0)
                    return TFALSE;
            } else if (rcValue.IsType(PPropertyValue::TYPE_UNDEF)) {
                if (!Put('\t', a_iIndent) || !Put(rcProperty.GetName()) || BufferCPrintf(";\n") < 0)
                    return TFALSE;
            } else {
                if (!Put('\t', a_iIndent) || !Put(rcProperty.GetName()) || BufferCPrintf(" = ") < 0)
                    return TFALSE;
                if (!Put(rcValue, a_iIndent) || BufferCPrintf(";\n") < 0)
                    return TFALSE;
            }

            ++it;
        } while (it != end);
    }

    return TTRUE;
}

TBOOL PPropertyWriter::PutSpace()
{
    return BufferCPrintf("\t") >= 0;
}

TBOOL PPropertyWriter::PutEndLine()
{
    return BufferCPrintf(";\n") >= 0;
}

// Stand-in (stripped): its "\n" follows PutSpace's "\t".
TBOOL PPropertyWriter::PutNewLine()
{
    return BufferCPrintf("\n") >= 0;
}

// OpenBarnyard's checks, each group of returns written as one condition: the
// original's jumps go straight to one shared "return TTRUE" (the first
// a_iLength == -1 compare is then kept in cr3 for the later test). The loops
// index the character table as character + table.
TBOOL PPropertyWriter::string_needs_quotes(const TCHAR *a_szString, TINT a_iLength) const
{
    if ((a_iLength == -1 && *a_szString == '\0') || a_iLength == 0 || !(lbl_800B6591[(TINT8)*a_szString] & 3))
        return TTRUE;

    if (TStringManager::String8Compare(a_szString, "true", -1) == 0)
        return TTRUE;

    if (TStringManager::String8Compare(a_szString, "false", -1) == 0)
        return TTRUE;

    if (a_iLength == -1) {
        const TCHAR *pcChar = a_szString;
        for (; *pcChar != '\0'; pcChar++) {
            if (TINT8(*pcChar) < 0 || (!(*((TINT8)*pcChar + lbl_800B6591) & 7) && *pcChar != '_'))
                return TTRUE;
        }

        return TFALSE;
    }

    const TCHAR *pcChar = a_szString;
    while (a_iLength > 0) {
        if (TINT8(*pcChar) < 0 || (!(*((TINT8)*pcChar + lbl_800B6591) & 7) && *pcChar != '_'))
            return TTRUE;

        pcChar++;
        a_iLength--;
    }

    return TFALSE;
}

TBOOL PPropertyWriter::Put(const PPropertyValue &a_rcValue, TINT a_iIndent)
{
    const TClass *pType = a_rcValue.GetType();

    if (pType == PPropertyValue::TYPE_INT)
        return Unk7F28D9CC(a_rcValue.GetInteger());

    if (pType == PPropertyValue::TYPE_UINT32)
        return Put(a_rcValue.GetUINT32());

    if (pType == PPropertyValue::TYPE_FLOAT)
        return Put(a_rcValue.GetFloat());

    if (pType == PPropertyValue::TYPE_BOOL)
        return Put(a_rcValue.GetBoolean());

    if (pType == PPropertyValue::TYPE_TPSTRING8)
        return Put(a_rcValue.GetTPString8());

    if (pType == PPropertyValue::TYPE_TPSTRING16)
        return Put(a_rcValue.GetTPString16());

    if (pType == PPropertyValue::TYPE_STRING16)
        return Put(a_rcValue.GetString16());

    if (pType == PPropertyValue::TYPE_PROPNAME)
        return Put(*a_rcValue.GetPropertyName());

    if (pType == PPropertyValue::TYPE_ARRAY) {
        if (!PutToken(TFileLexer::TOKEN_OPENBRACE) || !Put('\n', 1))
            return TFALSE;

        TArray<PPropertyValue>::Iterator it = a_rcValue.GetArray()->Begin();
        TArray<PPropertyValue>::Iterator end = a_rcValue.GetArray()->End();

        if (it.Index() != end.Index()) {
            const PPropertyValue &rFirst = *it;
            if (!Put('\t', a_iIndent + 1) || !Put(rFirst, a_iIndent + 1))
                return TFALSE;
            ++it;
        }

        while (it.Index() != end.Index()) {
            const PPropertyValue &rValue = *it;
            if (!PutToken(TFileLexer::TOKEN_COMMA) || !Put('\n', 1))
                return TFALSE;
            if (!Put('\t', a_iIndent + 1) || !Put(rValue, a_iIndent + 1))
                return TFALSE;
            ++it;
        }

        if (!Put('\n', 1) || !Put('\t', a_iIndent) || !PutToken(TFileLexer::TOKEN_CLOSEBRACE))
            return TFALSE;
        return TTRUE;
    }

    return TFALSE;
}

TBOOL PPropertyWriter::Put(const PPropertyName &a_rcName)
{
    if (!Put(a_rcName.GetName()))
        return TFALSE;

    if (a_rcName.GetSubName().GetString8().Length() != 0) {
        TBOOL bResult = TFALSE;
        if (BufferCPrintf("[") >= 0 && Put(a_rcName.GetSubName()) == 1)
            bResult = BufferCPrintf("]") >= 0;
        return bResult;
    }

    return TTRUE;
}

TBOOL PPropertyWriter::Put(const TPString8 &a_rcString)
{
    const TString8 &rString = a_rcString.GetPtr() == TNULL ? TPString8::ms_sEmpty : a_rcString.GetPtr()->m_oString;
    return Put(rString);
}

TBOOL PPropertyWriter::Put(const TPString16 &a_rcString)
{
    const TString16 *pString;
    if (!a_rcString.m_pPtr) {
        pString = &TPString16::ms_sEmpty;
    } else {
        pString = &a_rcString.m_pPtr->m_oString;
    }
    TString8 strString(pString->GetString());
    return Put(strString);
}

TBOOL PPropertyWriter::Put(const TWCHAR *a_wszString)
{
    if (a_wszString == TNULL) {
        TString8 strEmpty("");
        return Put(strEmpty);
    }
    return Put(a_wszString);
}

TBOOL PPropertyWriter::Put(TCHAR a_cChar, TINT a_iCount)
{
    TUINT i = a_iCount;
    while (i-- > 0) {
        if (BufferCChar(a_cChar) < 0)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL PPropertyWriter::Put(const TString8 &a_rcString)
{
    TBOOL bQuotes = string_needs_quotes(a_rcString.m_pBuffer, a_rcString.Length());

    if (bQuotes)
        BufferCChar('"');

    const TCHAR *pcChar = a_rcString;
    TINT iLength = a_rcString.Length();
    for (TINT i = 0; i < iLength; i++) {
        TCHAR cChar = *pcChar++;
        if (cChar == '"' || cChar == '\\')
            BufferCChar('\\');
        BufferCChar(cChar);
    }

    if (bQuotes)
        BufferCChar('"');

    return TTRUE;
}

TBOOL PPropertyWriter::Unk7F28D9CC(TINT a_iValue)
{
    return BufferCPrintf("%d", a_iValue) >= 0;
}

TBOOL PPropertyWriter::Put(TUINT a_uiValue)
{
    if (m_bPrintUnsignedAsHex)
        return BufferCPrintf("0x%08Xu", a_uiValue) >= 0;

    return BufferCPrintf("%du", a_uiValue) >= 0;
}

TBOOL PPropertyWriter::Put(TFLOAT a_fValue)
{
    return BufferCPrintf("%gf", a_fValue) >= 0;
}

TBOOL PPropertyWriter::Put(TBOOL a_bValue)
{
    return BufferCPrintf(a_bValue ? "true" : "false") >= 0;
}

TBOOL PPropertyWriter::PutToken(TFileLexer::TOKEN a_eType)
{
    switch (a_eType) {
        case TFileLexer::TOKEN_SEMI: {
            TCHAR cChar = ';';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_COLON: {
            TCHAR cChar = ':';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_DOT: {
            TCHAR cChar = '.';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_ASTERISK: {
            TCHAR cChar = '*';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_COMMA: {
            TCHAR cChar = ',';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_DOLLAR: {
            TCHAR cChar = '$';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_OPENSQR: {
            TCHAR cChar = '[';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_CLOSESQR: {
            TCHAR cChar = ']';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_OPENBRACE: {
            TCHAR cChar = '{';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_CLOSEBRACE: {
            TCHAR cChar = '}';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_OPENPAREN: {
            TCHAR cChar = '(';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_CLOSEPAREN: {
            TCHAR cChar = ')';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_LESSTHAN: {
            TCHAR cChar = '<';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_GREATERTHAN: {
            TCHAR cChar = '>';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_EQUAL: {
            TCHAR cChar = '=';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_EXCLAMATION: {
            TCHAR cChar = '!';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_HYPHEN: {
            TCHAR cChar = '-';
            return BufferCChar(cChar) != -1;
        }
        case TFileLexer::TOKEN_EOF:
        case TFileLexer::TOKEN_IDENT:
        case TFileLexer::TOKEN_STRING:
        case TFileLexer::TOKEN_INTEGER:
        case TFileLexer::TOKEN_UINTEGER:
        case TFileLexer::TOKEN_FLOAT:
        case TFileLexer::TOKEN_COMMENT:
        case TFileLexer::TOKEN_INCLUDE:
            return TFALSE;
        default:
            return TFALSE;
    }
}

TINT PPropertyWriter::BufferCChar(const TCHAR &a_rcChar)
{
    TINT iResult = a_rcChar;

    if (m_iWriteBufferUsed >= WRITE_BUFFER_SIZE)
        iResult = FlushWriteBuffer();

    m_pWriteBuffer[m_iWriteBufferUsed] = a_rcChar;
    m_iWriteBufferUsed++;
    return iResult;
}

TINT PPropertyWriter::FlushWriteBuffer()
{
    if (m_iWriteBufferUsed > 0) {
        TINT iResult = (TINT)m_pFile->Write(m_pWriteBuffer, m_iWriteBufferUsed);
        m_iWriteBufferUsed = 0;
        return iResult;
    }

    return -1;
}

TINT PPropertyWriter::BufferCPrintf(const TCHAR *a_szFormat, ...)
{
    FlushWriteBuffer();

    va_list args;
    va_start(args, a_szFormat);
    TINT iResult = m_pFile->VCPrintf(a_szFormat, args);
    va_end(args);

    return iResult;
}

// Stand-in for the removed PutLiteral: its format string is the last string
// of this unit's .rodata.
TBOOL PPropertyWriter::PutLiteral(const TCHAR *a_szLiteral)
{
    TString8 strLiteral(a_szLiteral);
    return BufferCPrintf("%s", strLiteral.GetString()) >= 0;
}

// Stand-ins for the functions the original linker stripped; their bodies
// only keep the strings in this unit's .rodata. They are declared TSTRIPPED
// in the header and defined here so other units that include the header
// don't emit these strings.
TBOOL PPropertyWriter::Put(const TCHAR *a_szString)
{
    return Put(TString8(a_szString));
}

void PPropertyWriter::Error(const TString8 &a_rcMessage)
{
    PutLiteral(a_rcMessage.GetString());
}
