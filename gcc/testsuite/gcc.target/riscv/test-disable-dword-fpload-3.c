/* { dg-do compile { target rv32 } } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld" } */

extern void g (void);

double
spill (double *p)
{
  double a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3], a4 = p[4], a5 = p[5],
	 a6 = p[6], a7 = p[7], a8 = p[8], a9 = p[9], a10 = p[10], a11 = p[11],
	 a12 = p[12], a13 = p[13], a14 = p[14], a15 = p[15];
  g ();
  return a0 * a1 + a2 * a3 + a4 * a5 + a6 * a7 + a8 * a9 + a10 * a11
	 + a12 * a13 + a14 * a15;
}

/* { dg-final { scan-assembler "fmvp.d.x" } } */
/* { dg-final { scan-assembler-not "fld" } } */
