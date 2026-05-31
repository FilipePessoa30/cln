load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

# Config headers are pre-generated for Windows/MinGW-W64 (x64, long=32 bits, long long=64 bits).
# To re-generate for a different platform, run:
#   python3 scripts/gen_cln_headers.py  (see project scripts/)
# or manually apply substitutions from include/cln/config.h.cmake etc.

package(default_visibility = ["//visibility:public"])

# ── Pre-generated config headers (no expand_template needed) ─────────────────

cc_library(
    name = "cln_generated",
    hdrs = glob([
        "include/cln/config.h",
        "include/cln/host_cpu.h",
        "include/cln/intparam.h",
        "autoconf/cl_config.h",
        "src/base/cl_base_config.h",
        "src/base/cl_gmpconfig.h",
        "src/timing/cl_t_config.h",
    ], allow_empty = True),
    includes = ["include/", "autoconf/", "src/"],
    visibility = ["//visibility:public"],
    linkstatic = 1,
)

# ── CLN library ───────────────────────────────────────────────────────────────

cc_library(
    name = "cln",
    srcs = glob(
        ["src/**/*.c", "src/**/*.cc"],
        allow_empty = True,
        exclude = [
            # Platform assembly files (not valid C++ on all compilers)
            "src/base/digitseq/cl_asm_hppa_.cc",
            "src/base/digitseq/cl_asm_i386_.cc",
            "src/base/digitseq/cl_asm_arm_.cc",
            "src/base/digitseq/cl_asm_mips_.cc",
            "src/base/digitseq/cl_asm_mipsel_.cc",
            "src/base/digitseq/cl_asm_m68k_.cc",
            "src/base/digitseq/cl_asm_sparc64_.cc",
            "src/base/digitseq/cl_asm_sparc_.cc",
            "src/polynomial/elem/cl_asm_sparc_GF2.cc",
            # Include-only .cc files (used as headers in other .cc files; must NOT be compiled standalone)
            "src/float/sfloat/**/*.cc",
            "src/float/ffloat/**/*.cc",
            "src/float/dfloat/**/*.cc",
            "src/float/lfloat/**/*.cc",
            "src/rational/misc/**/*.cc",
            "src/integer/misc/**/*.cc",
            "src/integer/conv/**/*.cc",
            "src/complex/algebraic/cl_C_abs_aux.cc",
            "src/real/conv/cl_F_from_R_def.cc",
            "src/real/algebraic/cl_RA_sqrt.cc",
        ],
    ),
    hdrs = glob([
        "include/**/*.h",
        "src/**/*.h",
        "autoconf/**/*.h",
        "src/float/sfloat/**/*.cc",
        "src/float/ffloat/**/*.cc",
        "src/float/dfloat/**/*.cc",
        "src/float/lfloat/**/*.cc",
        "src/rational/misc/**/*.cc",
        "src/integer/misc/**/*.cc",
        "src/integer/conv/**/*.cc",
        "src/complex/algebraic/cl_C_abs_aux.cc",
        "src/real/conv/cl_F_from_R_def.cc",
        "src/integer/misc/cl_I_signum.cc",
        "src/rational/misc/cl_RA_signum.cc",
        "src/real/algebraic/cl_RA_sqrt.cc",
    ], allow_empty = True),
    includes = ["include/", "src/", "autoconf/"],
    deps = [":cln_generated"],   # no GMP: using CLN's own arithmetic (CL_USE_GMP disabled)
    visibility = ["//visibility:public"],
)

cc_binary(
    name = "cln_example_fibonacci",
    srcs = ["examples/fibonacci.cc"],
    deps = [":cln"],
    visibility = ["//visibility:public"],
    linkstatic = 1,
)
