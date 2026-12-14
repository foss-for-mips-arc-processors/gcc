/* { dg-do compile } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-O3" "-Oz" "-Os" } } */
/* { dg-options "-O2 -mtune=arc-v-rhx-100-series -march=rv32im -mabi=ilp32 -fdump-rtl-sched2" { target rv32 } } */
/* { dg-options "-O2 -mtune=arc-v-rpx-100-series -march=rv64im -mabi=lp64 -fdump-rtl-sched2" { target rv64 } } */

int
fusion_shift_bitextract_srai (int x, int y, int z)
{
  int t = x << 8;
  int a = y + z;
  t = t >> 4;
  return t + a;
}

/* { dg-final { scan-rtl-dump-not "RISCV_FUSE_BFEXT" "sched2" } } */
