/* { dg-do compile { target rv32 } } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld" { target { rv32 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-Os" "-O1" "-Og" "-g" "-Oz" "-flto" } } */

extern void foo();

double test (double x)
{
	double retval = 0.0;

	if(x < 0.0)
	 retval = 1.0;

	foo();
	return retval;
}


/* { dg-final { scan-assembler-times "lw" 2 } } */
/* { dg-final { scan-assembler-times "fmvp.d.x" 1 } } */
/* { dg-final { scan-assembler-not "fld" } } */
