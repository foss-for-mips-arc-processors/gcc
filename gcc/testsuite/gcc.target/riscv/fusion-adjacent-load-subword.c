/* { dg-do compile } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-O3" "-Oz" "-Os" } } */
/* { dg-options "-O2 -mtune=arc-v-rhx-100-series -march=rv32im -mabi=ilp32 -fdump-rtl-sched2" { target rv32 } } */
/* { dg-options "-O2 -mtune=arc-v-rpx-100-series -march=rv64im -mabi=lp64 -fdump-rtl-sched2" { target rv64 } } */

int
fuse_adjacent_lbu (unsigned char *p)
{
  return p[0] + p[1];
}

int
fuse_adjacent_lh (short *p)
{
  return p[0] + p[1];
}

/* { dg-final { scan-rtl-dump-times "RISCV_FUSE_ADJACENT_LOAD" 2 "sched2" } } */
