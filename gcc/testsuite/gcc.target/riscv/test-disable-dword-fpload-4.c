/* { dg-do compile { target rv32 } } */
/* { dg-require-effective-target fpic } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld -fpic -mno-explicit-relocs" } */

static double g;

double
scale (unsigned x)
{
  return x / 255.0;
}

double
load (void)
{
  return g;
}

void
store (double x)
{
  g = x;
}

/* { dg-final { scan-assembler "fmvp.d.x" } } */
/* { dg-final { scan-assembler-not "fsd\t\\." } } */
/* { dg-final { scan-assembler-not "fld" } } */
