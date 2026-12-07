/* PR target/127718 */
/* { dg-do assemble } */
/* { dg-options "-O2 -save-temps" } */

/* Existing asm templates use the %U modifier with the 'm' constraint.
   They must keep working: 'm' never yields an address that needs a
   suffix, so %U must print nothing.  The unrestricted 'e' constraint
   still accepts every address, and %U must print the right suffix for
   it.  */

typedef unsigned short hi;
typedef unsigned int si;

/* 'm' with %U.  */

#define M_INDEX(T)						\
  void m_st_index_##T (T *p, int i, T v)			\
  { __asm__ ("st%U0 %1, %0" : "=m" (p[i]) : "r" (v)); }		\
  T m_ld_index_##T (T *p, int i)				\
  { T v; __asm__ ("ld%U1 %0, %1" : "=r" (v) : "m" (p[i])); return v; }

#define M_FAR(T, IDX)						\
  void m_st_far_##T (T *p, T v)					\
  { __asm__ ("st%U0 %1, %0" : "=m" (p[IDX]) : "r" (v)); }	\
  T m_ld_far_##T (T *p)						\
  { T v; __asm__ ("ld%U1 %0, %1" : "=r" (v) : "m" (p[IDX])); return v; }

#define M_GLOBAL(T, G)						\
  T G;								\
  void m_st_global_##T (T v)					\
  { __asm__ ("st%U0 %1, %0" : "=m" (G) : "r" (v)); }		\
  T m_ld_global_##T (void)					\
  { T v; __asm__ ("ld%U1 %0, %1" : "=r" (v) : "m" (G)); return v; }

#define M_POSTINC(T)						\
  void m_st_postinc_##T (T *p, T v)				\
  {								\
    __asm__ ("st%U0 %1, %0" : "=m" (*p++) : "r" (v));		\
    __asm__ ("st%U0 %1, %0" : "=m" (*p++) : "r" (v));		\
  }

M_INDEX (si)
M_FAR (hi, 200)
M_FAR (si, 100)
M_GLOBAL (si, m_gsi)
M_POSTINC (si)

/* 'e' with %U.  */

void e_st_far_si (si *p, si v)
{ __asm__ ("st%U0 %1, %0" : "=e" (p[100]) : "r" (v)); }
si e_ld_far_si (si *p)
{ si v; __asm__ ("ld%U1 %0, %1" : "=r" (v) : "e" (p[100])); return v; }

si e_gsi;
void e_st_global_si (si v)
{ __asm__ ("st%U0 %1, %0" : "=e" (e_gsi) : "r" (v)); }
si e_ld_global_si (void)
{ si v; __asm__ ("ld%U1 %0, %1" : "=r" (v) : "e" (e_gsi)); return v; }

/* The asm templates separate the mnemonic with a space, unlike the
   compiler's own tab, so these only match asm output.  */

/* 'm': %U prints no suffix, and the address is in range for a store.  */
/* { dg-final { scan-assembler-times {\t(ld|st) r[0-9]+, \[r[0-9]+\]} 9 } } */
/* { dg-final { scan-assembler-times {\tst r[0-9]+, \[r[0-9]+,4\]} 1 } } */
/* { dg-final { scan-assembler-not {\t(ld|st)\.(a|ab) } } } */
/* { dg-final { scan-assembler-not {\[r[0-9]+,r[0-9]+\]} } } */
/* { dg-final { scan-assembler-not {@m_gsi@sda} } } */

/* 'e': %U still selects the scaled forms.  */
/* { dg-final { scan-assembler-times {\t(ld|st)\.as } 4 } } */
/* { dg-final { scan-assembler-times {\tst\.as r[0-9]+, \[r[0-9]+,100\]} 1 } } */
/* { dg-final { scan-assembler-times {\tld\.as r[0-9]+, \[r[0-9]+,100\]} 1 } } */
/* { dg-final { scan-assembler-times {\tst\.as r[0-9]+, \[gp,@e_gsi@sda\]} 1 } } */
/* { dg-final { scan-assembler-times {\tld\.as r[0-9]+, \[gp,@e_gsi@sda\]} 1 } } */
