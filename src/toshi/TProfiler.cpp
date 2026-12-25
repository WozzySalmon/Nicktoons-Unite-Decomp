// Unit with no code (between toshi/TPlane.cpp and toshi/TQuaternion.cpp):
// Toshi's profiler. The original linker left out all of its functions
// (nothing calls them), but its strings and float constants are still in
// .rodata (0x800AE058-0x800AE1D0): the profile's file names and the columns
// of its report. One TSTRIPPED function (include/toshi/Defines.h) gives them
// in the original's order: the strings, then the constant that converts an
// int to a float, 1000.0f, 100.0f and a double 0.0. What the functions did
// can't be seen.

#include <new>
#include "toshi/Defines.h"

// The profile's file name (in .sdata, 0x80196034). Its name is unknown.
extern const TCHAR *g_szProfileFile __asm__("g_szProfileFile");
const TCHAR *g_szProfileFile = "TProfile.txt";

TSTRIPPED void TProfiler_Stripped(const TCHAR **a_ppszOut, TFLOAT *a_pfOut, TINT a_iValue, double *a_pdOut)
{
    a_ppszOut[1] = "------------------------------------------------------\n";
    a_ppszOut[2] = "";
    a_ppszOut[3] = "|-Child|Total ";
    a_ppszOut[4] = "|Time (ms) ";
    a_ppszOut[5] = "|  Hits  ";
    a_ppszOut[6] = "|Time/call ";
    a_ppszOut[7] = "|   MIN   |   MAX   ";
    a_ppszOut[8] = "| Function    \n";
    a_ppszOut[9] = "Profile.txt";
    a_ppszOut[10] = "\n";
    a_ppszOut[11] = "%s";
    a_ppszOut[12] = "|      |%6.2f";
    a_ppszOut[13] = "|%6.2f|      ";
    a_ppszOut[14] = "|%6.2f|%6.2f";
    a_ppszOut[15] = "%-*.*s(%3d) :";
    a_ppszOut[16] = " ";
    a_ppszOut[17] = "|%10.2f";
    a_ppszOut[18] = "|%8ld";
    a_ppszOut[19] = "|%10.3f";
    a_ppszOut[20] = "|";
    a_ppszOut[21] = "%9.3f|%9.3f|";
    a_ppszOut[22] = "  ";
    a_ppszOut[23] = "ID:(%d):";
    a_ppszOut[24] = "\t";
    a_ppszOut[25] = "(%3.1f%%) PID:%d";
    a_pfOut[0] = (TFLOAT)a_iValue * 1000.0f;
    a_pfOut[1] = a_pfOut[0] * 100.0f;
    *a_pdOut = 0.0;
}
