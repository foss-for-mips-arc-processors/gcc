/* { dg-do compile { target rv32 } } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld" } */

double
test_fpld_no_spill (double *p)
{
  return p[0];
}

/* { dg-final { scan-assembler "fmvp.d.x" } } */
/* { dg-final { scan-assembler-not "fld" } } */

