/* { dg-do compile } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-O3" "-Oz" "-Os" } } */
/* { dg-options "-O2 -mtune=arc-v-rhx-100-series -march=rv32im -mabi=ilp32 -mno-arc-v-rmx-500-series-advanced-fusion -dp" { target { rv32 } } } */
/* { dg-options "-O2 -mtune=arc-v-rpx-100-series -march=rv64im -mabi=lp64 -mno-arc-v-rmx-500-series-advanced-fusion -dp" { target { rv64 } } } */

/* Without advanced fusion the multiply-add is not emitted as a fused pair.  */

int
madd (short a, short b, int c)
{
  return a * b + c;
}

/* { dg-final { scan-assembler-not "madd_split_fused" } } */
