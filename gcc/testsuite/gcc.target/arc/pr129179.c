/* PR target/129179 */
/* { dg-do compile } */
/* { dg-require-effective-target archs } */
/* { dg-options "-O3 -mmpy-option=plus_qmacw -fdump-rtl-expand" } */

#define N 128

unsigned int m;
unsigned int a[N];
short b[N];

__attribute__((noipa))
unsigned int
sum_v2si (_Bool include_defs)
{
  int size = 0;

  for (unsigned int regno = 0; regno < m; regno++)
    if (include_defs)
      size += a[regno];
  return size;
}

__attribute__((noipa))
short
sum_v4hi (int n)
{
  short s = 0;

  for (int i = 0; i < n; i++)
    s += b[i];
  return s;
}

/* { dg-final { scan-rtl-dump {\(set \(reg:DI [0-9]+\)\s+\(unspec:DI \[\s+\(reg:V2SI [^\n]*\n\s+\] UNSPEC_ARC_DMPYWH} "expand" } } */
/* { dg-final { scan-rtl-dump {\(set \(reg:DI [0-9]+\)\s+\(unspec:DI \[\s+\(reg:V4HI [^\n]*\n\s+\] UNSPEC_ARC_QMPYH} "expand" } } */
/* { dg-final { scan-assembler {\tdmpywh\s} } } */
/* { dg-final { scan-assembler {\tqmpyh\s} } } */
/* { dg-final { scan-assembler-not {\tdmpywh\s+r[0-9]*[13579],} } } */
/* { dg-final { scan-assembler-not {\tqmpyh\s+r[0-9]*[13579],} } } */
