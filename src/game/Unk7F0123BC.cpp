// Unit 0x7F0123BC-0x7F012BB0: the text formatting of localised strings, as
// OpenBarnyard's ALocale::FormatTags and FormatValue. A "%N" tag is replaced
// by argument N (1 to 9), "%{N:spec}" by argument N formatted with spec,
// "%{N:a:b}" by a if argument N is 1 (b otherwise), "%{command:NAME}" by
// the localised name of input command NAME, and "%%" by "%".
#include <new>
#include "toshi/TString8.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/TPString16.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"
#include "game/AInputMapManager.h"

// TSingleton<AInputMapManager>::ms_pSingleton (defined in game/AInputMapManager.cpp).
extern AInputMapManager *g_pInputMapManager __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");

// newlib's ctype table (_ctype_ + 1); 4 marks the digits.
extern const TCHAR lbl_800B6591[];

#define MAX_NUM_TAG_TOKENS 4

void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, TINT a_iNumArgs,
                const PPropertyValue *a_pArgs) __asm__("FormatTags__FPUsiPCUsiPC14PPropertyValue");
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, const PPropertyValue &a_rcArg1)
    __asm__("fn_7F0123BC");
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId) __asm__("fn_7F012460");
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId, const PPropertyValue &a_rcArg1)
    __asm__("fn_7F0124B0");
void FormatValue(const PPropertyValue &a_rcValue, const TString8 &a_rcSpec, TString16 &a_rOutString)
    __asm__("fn_7F012A2C");

void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, const PPropertyValue &a_rcArg1)
{
    PPropertyValue aArgs[1];
    aArgs[0] = a_rcArg1;
    FormatTags(a_wszOutString, a_iOutSize, a_wszString, 1, aArgs);
}

void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId)
{
    FormatTags(a_wszOutString, a_iOutSize, T2Locale::ms_pSingleton->GetString(a_iLocaleId), 0, TNULL);
}

void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId, const PPropertyValue &a_rcArg1)
{
    FormatTags(a_wszOutString, a_iOutSize, T2Locale::ms_pSingleton->GetString(a_iLocaleId), a_rcArg1);
}

void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, TINT a_iNumArgs,
                const PPropertyValue *a_pArgs)
{
    TString16 strString(a_wszString);
    TString16 strResult;
    TString16 strValue;
    TString16 astrTokens[MAX_NUM_TAG_TOKENS];
    TString8 astrTokens8[MAX_NUM_TAG_TOKENS];

    TINT iPos = 0;
    TINT iTagPos;
    TINT aiSeparators[MAX_NUM_TAG_TOKENS + 1];

    // The search for the closing brace takes the string through this
    // reference: the original passes its address from a saved register
    // there, and as strString elsewhere.
    TString16 &rString = strString;
    while ((iTagPos = strString.Find('%', iPos)) != -1) {
        // The text before the tag.
        if (iTagPos > iPos)
            strResult.Concat(strString.GetString() + iPos, iTagPos - iPos);

        TINT iOpen = iTagPos + 1;
        const TWCHAR *pNext = strString.m_pBuffer + iOpen;
        TWCHAR wcNext = *pNext;

        if (wcNext == '{') {
            // %{token0:token1:...}
            TINT iClose = rString.Find('}', iOpen);
            TINT iNumTokens = 0;
            aiSeparators[0] = iOpen;

            do {
                TINT iColon = strString.Find(':', aiSeparators[iNumTokens] + 1);
                if (iColon == -1)
                    aiSeparators[iNumTokens + 1] = iClose;
                else
                    aiSeparators[iNumTokens + 1] = TMath::Min(iColon, iClose);

                astrTokens[iNumTokens].Copy(strString.GetString() + aiSeparators[iNumTokens] + 1,
                                            aiSeparators[iNumTokens + 1] - aiSeparators[iNumTokens] - 1);
                astrTokens8[iNumTokens].Copy(strString.GetString() + aiSeparators[iNumTokens] + 1,
                                             aiSeparators[iNumTokens + 1] - aiSeparators[iNumTokens] - 1);
                iNumTokens++;
            } while (aiSeparators[iNumTokens] != iClose);

            if (astrTokens8[0].Compare("command", -1) == 0) {
                // %{command:NAME}
                TBOOL bFound;
                TPString8Pool *pPool = TUnk80196050::GetTPString8Pool();
                TINT iCommand = g_pInputMapManager->GetCommandCode(TPString8::Create(pPool, astrTokens8[1], &bFound));
                const TWCHAR *wszName;
                TBOOL bHasName = g_pInputMapManager->GetCommandLocalisedName(iCommand, wszName);
                bFound = (bFound != 0) & (bHasName != 0);
                if (bFound == TTRUE)
                    strResult.Concat(wszName, -1);
            } else if (astrTokens8[0].Length() == 1 && (lbl_800B6591[astrTokens8[0][0]] & 4)) {
                TINT iArg = astrTokens8[0][0] - '1';

                if (iNumTokens == 2) {
                    // %{N:spec}
                    FormatValue(a_pArgs[iArg], astrTokens8[1], strValue);
                    strResult.Concat(strValue, -1);
                } else if (iNumTokens == 3) {
                    // %{N:text if 1:text otherwise}
                    if (a_pArgs[iArg].GetInteger() == 1)
                        strResult.Concat(astrTokens[1], -1);
                    else
                        strResult.Concat(astrTokens[2], -1);
                }
            }

            iPos = iClose + 1;
        } else if (*(lbl_800B6591 + (unsigned)wcNext) & 4) {
            // %N
            iPos = iTagPos + 2;
            TINT iArg = wcNext - '1';
            FormatValue(a_pArgs[iArg], TString8(), strValue);
            strResult.Concat(strValue, -1);
        } else if (wcNext == '%') {
            strResult.Concat(TS16_LITERAL("\000%\000"), -1);
            iPos = iTagPos + 2;
        } else {
            strResult.Concat(TS16_LITERAL("\000%\000"), -1);
            iPos = iOpen;
        }
    }

    // The rest of the string.
    if (iPos < strString.Length())
        strResult.Concat(strString.GetString() + iPos, strString.Length() - iPos);

    TStringManager::String16Copy(a_wszOutString, strResult.GetString(), a_iOutSize);
}

// "$" (money) and "#" aren't supported here (OpenBarnyard formats them).
void FormatValue(const PPropertyValue &a_rcValue, const TString8 &a_rcSpec, TString16 &a_rOutString)
{
    const TClass *pType = a_rcValue.GetType();

    if (pType == PPropertyValue::TYPE_INT || pType == PPropertyValue::TYPE_UINT32) {
        if (a_rcSpec == "$")
            a_rOutString = TS16_LITERAL("\000*\000E\000R\000R\000O\000R\000*\000");
        else if (a_rcSpec == "#")
            a_rOutString = TS16_LITERAL("\000*\000E\000R\000R\000O\000R\000*\000");
        else
            a_rOutString.Format(TS16_LITERAL("\000%\000d\000"), a_rcValue.GetInteger());
    } else if (pType == PPropertyValue::TYPE_FLOAT) {
        if (a_rcSpec == "#")
            a_rOutString = TS16_LITERAL("\000*\000E\000R\000R\000O\000R\000*\000");
        else if (a_rcSpec == "$")
            a_rOutString = TS16_LITERAL("\000*\000E\000R\000R\000O\000R\000*\000");
        else
            a_rOutString.Format(TS16_LITERAL("\000%\000f\000"), a_rcValue.GetFloat());
    } else if (pType == PPropertyValue::TYPE_STRING16) {
        a_rOutString.Copy(a_rcValue.GetString16(), -1);
    } else if (pType == PPropertyValue::TYPE_TPSTRING16) {
        a_rOutString.Copy(a_rcValue.GetTPString16().GetString16().GetString(), -1);
    } else {
        a_rOutString = TS16_LITERAL("\000*\000E\000R\000R\000O\000R\000*\000");
    }
}
