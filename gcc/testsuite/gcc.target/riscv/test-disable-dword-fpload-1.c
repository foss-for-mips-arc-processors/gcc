/* { dg-do compile { target rv32 } } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld" { target { rv32 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-Os" "-O1" "-Og" "-g" "-Oz" "-flto" } } */

double
test_fpld_no_spill (double *p)
{
  return p[0];
}

/* { dg-final { scan-assembler-times "lw" 2 } } */
/* { dg-final { scan-assembler-times "fmvp.d.x" 1 } } */
/* { dg-final { scan-assembler-not "fld" } } */

