/* { dg-do compile } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-O3" "-Oz" "-Os" } } */
/* { dg-options "-O2 -mtune=arc-v-rhx-100-series -march=rv32im -mabi=ilp32 -fdump-rtl-sched2" { target rv32 } } */
/* { dg-options "-O2 -mtune=arc-v-rpx-100-series -march=rv64im -mabi=lp64 -fdump-rtl-sched2" { target rv64 } } */

#define bit_extract(x,from,to) (((x)>>(from)) & (~(0xffffffff << (to))))

int
f (int x)
{
  return bit_extract (x, 2, 4) * bit_extract (x, 5, 7);
}

/* { dg-final { scan-assembler-not {\sandi\s} } } */
/* { dg-final { scan-rtl-dump-times "RISCV_FUSE_BFEXT_SRLI" 2 "sched2" } } */
