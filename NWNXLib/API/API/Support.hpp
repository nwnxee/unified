#pragma once

#include <cstddef>
#include <cstdint>

#define SHA1_DIGEST_SIZE 20
#define CRULES_HASHEDSTR(lbl) CNWRules::fnv1a(lbl, sizeof(lbl)-1)
#define CSCRIPTCOMPILER_OPTIMIZE_DEAD_FUNCTIONS 0x00000001
#define CSCRIPTCOMPILER_OPTIMIZE_MELD_INSTRUCTIONS 0x00000002
#define CSCRIPTCOMPILER_OPTIMIZE_DEAD_BRANCHES 0x00000004
#define CSCRIPTCOMPILER_OPTIMIZE_NOTHING 0x00000000
#define CSCRIPTCOMPILER_OPTIMIZE_SAFE (CSCRIPTCOMPILER_OPTIMIZE_DEAD_FUNCTIONS)
#define CSCRIPTCOMPILER_OPTIMIZE_AGGRESSIVE (CSCRIPTCOMPILER_OPTIMIZE_SAFE | CSCRIPTCOMPILER_OPTIMIZE_DEAD_BRANCHES)
#define CSCRIPTCOMPILER_OPTIMIZE_EXPERIMENTAL (CSCRIPTCOMPILER_OPTIMIZE_AGGRESSIVE | CSCRIPTCOMPILER_OPTIMIZE_MELD_INSTRUCTIONS)

extern class CExoBase *g_pExoBase;
extern class CExoResMan *g_pExoResMan;
extern class CExoString g_sDefaultOverwriteName;

extern "C" {
int hydro_hex2bin(uint8_t *bin, size_t bin_maxlen, const char *hex, size_t hex_len, const char *ignore, const char **hex_end_p);
char *hydro_bin2hex(char *hex, size_t hex_maxlen, const uint8_t *bin, size_t bin_len);
void sha1(unsigned char hval[], const unsigned char data[], unsigned long len);
}
