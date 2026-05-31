// cl_asm_msvc_x64.cc -- Missing symbol implementations for CLN on MSVC x64.
//
// On MSVC x64:  __x86_64__ is undefined (_M_X64 is used instead).
// CLN's cl_low.h only emits extern "C" declarations for mulu32_ / divu_6432_3232_
// when __x86_64__ is defined, so MSVC misses both the declarations and their
// assembly-provided definitions.
// cln/string.h uses a block-scope extern (global) for cl_make_heap_string, but
// the real implementation lives in namespace cln; MSVC resolves them differently.

#ifdef _MSC_VER

#include <cstdlib>
#include <cstring>

typedef unsigned int       uint32;
typedef unsigned long long uint64;

// ── mulu32_: 32x32 → 64 multiply ─────────────────────────────────────────────
extern "C" uint64 mulu32_(uint32 x, uint32 y) {
    return (uint64)x * (uint64)y;
}

// ── divu_6432_3232_: (xhi*2^32+xlo)/y → quotient; remainder in divu_32_rest ─
// divu_32_rest IS already defined in cl_low_div.obj (via NEED_FUNCTION_divu_6432_3232_).
// Declare (don't define) it here for use in our implementation.
extern "C" uint32 divu_32_rest;  // declaration only

extern "C" uint32 divu_6432_3232_(uint32 xhi, uint32 xlo, uint32 y) {
    uint64 x = ((uint64)xhi << 32) | (uint64)xlo;
    uint32 q = (uint32)(x / (uint64)y);
    divu_32_rest = (uint32)(x % (uint64)y);
    return q;
}

// ── cl_make_heap_string (global alias) ────────────────────────────────────────
// cln/string.h has a block-scope `extern cl_heap_string* cl_make_heap_string(const char *)`
// inside the inline constructor. MSVC resolves this to ::cl_make_heap_string (global),
// but the real definition is cln::cl_make_heap_string in cl_st_make1.cc.
// Define a global forwarder here.

namespace cln {
    struct cl_heap_string;
    cl_heap_string* cl_make_heap_string(const char* s);  // defined in cl_st_make1.cc
}

cln::cl_heap_string* cl_make_heap_string(const char* s) {
    return cln::cl_make_heap_string(s);
}

#endif // _MSC_VER
