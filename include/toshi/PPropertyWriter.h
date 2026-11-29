#ifndef TOSHI_PPROPERTYWRITER_H
#define TOSHI_PPROPERTYWRITER_H

#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "toshi/TRef.h"
#include "toshi/TFile.h"
#include "toshi/TFileLexerUTF8.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyName.h"
#include "toshi/PPropertyBlock.h"

// Writes PProperties in the text format read by PPropertyReader and the
// "[name]" blocks of the registered definition blocks (OpenBarnyard's
// Plugins/PPropertyParser/PPropertyWriter). The game's writer is 0x24 bytes.
// The code is in src/toshi/PPropertyWriter.cpp.
class PPropertyWriter : public TObject {
    TDECLARE_CLASS();

public:
    PPropertyWriter();
    virtual ~PPropertyWriter();

    enum { WRITE_BUFFER_SIZE = 0x4000 };

    // The functions below that were inline in the original are not in the
    // game: with -fno-weak GCC wrote them out of line in this unit and the
    // linker removed them, leaving their strings in .rodata. Their bodies
    // only stand for those strings (as in game/ALoadTimeProfiler.h).
    TBOOL Open(const TString8 &a_rcFileName) TSTRIPPED;
    TBOOL Open(const TString8 &a_rcFileName, TFile *a_pFile) TSTRIPPED;
    void Close() TSTRIPPED;
    TBOOL PutPropertyName(const TPString8 &a_rcName, const TPString8 &a_rcSubName) TSTRIPPED;

    TBOOL PutBlockHeader(const TPString8 &a_rcName);
    TBOOL PutPropertyBlock(const PProperties *a_pProperties);
    TBOOL PutPropertyBlock(TINT a_iIndent, const PProperties *a_pProperties);

    TBOOL Put(const PPropertyValue &a_rcValue, TINT a_iIndent);
    TBOOL Put(const PPropertyName &a_rcName);
    TBOOL Put(const TPString8 &a_rcString);
    TBOOL Put(const TPString16 &a_rcString);
    TBOOL Put(const TCHAR *a_szString) TSTRIPPED;
    TBOOL Put(const TWCHAR *a_wszString);
    TBOOL Put(TCHAR a_cChar, TINT a_iCount);
    TBOOL Put(const TString8 &a_rcString);
    // OpenBarnyard's Put(TINT): TBOOL is an int here, so it can't overload
    // Put(TBOOL).
    TBOOL Unk7F28D9CC(TINT a_iValue);
    TBOOL Put(TUINT a_uiValue);
    TBOOL Put(TFLOAT a_fValue);
    TBOOL Put(TBOOL a_bValue);

    TBOOL PutToken(TFileLexer::TOKEN a_eType);
    TBOOL PutLiteral(const TCHAR *a_szLiteral) TSTRIPPED;
    TBOOL PutNewLine() TSTRIPPED;
    TBOOL PutEndLine();
    TBOOL PutSpace();

    void Error(const TString8 &a_rcMessage) TSTRIPPED;
    void PrintUnsignedAsHex(TBOOL a_bHex) TSTRIPPED;

protected:
    TBOOL string_needs_quotes(const TCHAR *a_szString, TINT a_iLength) const;
    TINT BufferCChar(const TCHAR &a_rcChar);
    TINT BufferCPrintf(const TCHAR *a_szFormat, ...);
    TINT FlushWriteBuffer();

private:
    TFile *m_pFile;                             // 0x4
    TArray<TRef<PPropertyBlock> > m_aDefinitionBlocks; // 0x8, sorted by pointer
    TCHAR *m_pWriteBuffer;                      // 0x18
    TINT m_iWriteBufferUsed;                    // 0x1C
    TBOOL m_bPrintUnsignedAsHex;                // 0x20
};

#endif
