/* { dg-do compile } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-O3" "-Oz" "-Os" } } */
/* { dg-options "-O2 -mtune=arc-v-rhx-100-series -march=rv32im -mabi=ilp32" { target { rv32 } } } */
/* { dg-options "-O2 -mtune=arc-v-rpx-100-series -march=rv64im -mabi=lp64" { target { rv64 } } } */

/* The multiply and the add of a widening multiply-add must share the
   destination register so that they can be fused.  */

int
madd (short a, short b, int c)
{
  return a * b + c;
}

unsigned int
umadd (unsigned short a, unsigned short b, unsigned int c)
{
  return a * b + c;
}

/* { dg-final { scan-assembler-times {\smul\s([ast][0-9]+),a[0-9],a[0-9]\n\sadd\s\1,\1,a[0-9]\n} 2 { target { rv32 } } } } */
/* { dg-final { scan-assembler-times {\smulw\s([ast][0-9]+),a[0-9],a[0-9]\n\saddw\s\1,\1,a[0-9]\n} 2 { target { rv64 } } } } */
