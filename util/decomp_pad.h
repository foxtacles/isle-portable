#ifndef DECOMP_PAD_H
#define DECOMP_PAD_H

// The decompilation fills its source files with unused declarations and calls, because VC++ 4.2 generates different code
// for the same function depending on how much it has seen before it. Other compilers don't need them, so here they all
// expand to nothing.

#define DECOMP_PAD(id, a, b, c)
#define DECOMP_PAD_CALLS(id, a, b)
#define DECOMP_PAD_CALLER(id)
#define DECOMP_PAD_MORE_CALLS(id, caller, a, b, c, d)
#define DECOMP_PAD_INLINE(id, a, b, call)
#define DECOMP_PAD_EMIT(id, x, y, z)

#define DECOMP_PAD_C1(f)
#define DECOMP_PAD_C2(f)
#define DECOMP_PAD_C3(f)
#define DECOMP_PAD_C4(f)
#define DECOMP_PAD_C5(f)
#define DECOMP_PAD_C6(f)
#define DECOMP_PAD_C7(f)
#define DECOMP_PAD_C8(f)
#define DECOMP_PAD_C9(f)
#define DECOMP_PAD_T1(f)
#define DECOMP_PAD_T2(f)
#define DECOMP_PAD_T3(f)
#define DECOMP_PAD_T4(f)
#define DECOMP_PAD_T5(f)
#define DECOMP_PAD_T6(f)
#define DECOMP_PAD_T7(f)
#define DECOMP_PAD_T8(f)
#define DECOMP_PAD_T9(f)

#endif // DECOMP_PAD_H
