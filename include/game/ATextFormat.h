#ifndef GAME_ATEXTFORMAT_H
#define GAME_ATEXTFORMAT_H

#include "toshi/Defines.h"

class PPropertyValue;

// Writes a text into a_wszOutString (a_iOutSize characters) with its "%N"
// tags replaced by the arguments. The text is a string or the number of one
// of the locale's strings. The code is in src/game/ATextFormat.cpp.
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, TINT a_iNumArgs,
                const PPropertyValue *a_pArgs);
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, const TWCHAR *a_wszString, const PPropertyValue &a_rcArg1);
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId);
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iLocaleId, const PPropertyValue &a_rcArg1);

#endif
