/* PR target/127718 */
/* { dg-do compile } */
/* { dg-options "-O2" } */

/* The 'm' constraint must only accept addresses that a plain asm template
   can print and that both loads and stores can encode.  None of the
   templates below use the %U modifier.  */

typedef unsigned char qi;
typedef unsigned short hi;
typedef unsigned int si;

#define INDEX(T)						\
  void st_index_##T (T *p, int i, T v)				\
  { __asm__ ("st %1, %0" : "=m" (p[i]) : "r" (v)); }		\
  T ld_index_##T (T *p, int i)					\
  { T v; __asm__ ("ld %0, %1" : "=r" (v) : "m" (p[i])); return v; }

#define NEAR(T)							\
  void st_near_##T (T *p, T v)					\
  { __asm__ ("st %1, %0" : "=m" (p[3]) : "r" (v)); }		\
  T ld_near_##T (T *p)						\
  { T v; __asm__ ("ld %0, %1" : "=r" (v) : "m" (p[3])); return v; }

#define FAR(T, IDX)						\
  void st_far_##T (T *p, T v)					\
  { __asm__ ("st %1, %0" : "=m" (p[IDX]) : "r" (v)); }		\
  T ld_far_##T (T *p)						\
  { T v; __asm__ ("ld %0, %1" : "=r" (v) : "m" (p[IDX])); return v; }

#define GLOBAL(T, G)						\
  T G;								\
  void st_global_##T (T v)					\
  { __asm__ ("st %1, %0" : "=m" (G) : "r" (v)); }		\
  T ld_global_##T (void)					\
  { T v; __asm__ ("ld %0, %1" : "=r" (v) : "m" (G)); return v; }

#define POSTINC(T)						\
  void st_postinc_##T (T *p, T v)				\
  {								\
    __asm__ ("st %1, %0" : "=m" (*p++) : "r" (v));		\
    __asm__ ("st %1, %0" : "=m" (*p++) : "r" (v));		\
  }

INDEX (qi)
INDEX (hi)
INDEX (si)

NEAR (qi)
NEAR (hi)
NEAR (si)

FAR (hi, 200)
FAR (si, 100)

GLOBAL (si, gsi)
GLOBAL (hi, ghi)

POSTINC (si)

/* No register index, address writeback, scaled offset or small data
   forms.  */
/* { dg-final { scan-assembler-not {\[r[0-9]+,r[0-9]+\]} } } */
/* { dg-final { scan-assembler-not {(ld|st)\.(a|ab|as) } } } */
/* { dg-final { scan-assembler-not {@sda} } } */
/* { dg-final { scan-assembler-not {\[(r[0-9]+|gp),(400|200|100)\]} } } */

/* Small unscaled offsets are kept in the address.  */
/* { dg-final { scan-assembler-times {st r[0-9]+, \[r[0-9]+,3\]} 1 } } */
/* { dg-final { scan-assembler-times {st r[0-9]+, \[r[0-9]+,6\]} 1 } } */
/* { dg-final { scan-assembler-times {st r[0-9]+, \[r[0-9]+,12\]} 1 } } */
/* { dg-final { scan-assembler-times {ld r[0-9]+, \[r[0-9]+,3\]} 1 } } */
/* { dg-final { scan-assembler-times {ld r[0-9]+, \[r[0-9]+,6\]} 1 } } */
/* { dg-final { scan-assembler-times {ld r[0-9]+, \[r[0-9]+,12\]} 1 } } */
/* { dg-final { scan-assembler-times {st r[0-9]+, \[r[0-9]+,4\]} 1 } } */
