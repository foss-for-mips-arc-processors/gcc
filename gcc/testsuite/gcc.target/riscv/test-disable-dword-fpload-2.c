/* { dg-do compile { target rv32 } } */
/* { dg-options "-march=rv32gc_zfa -mabi=ilp32d -mno-rv32-dword-ld" } */

extern void foo();

double test (double x)
{
	double retval = 0.0;

	if(x < 0.0)
	 retval = 1.0;

	foo();
	return retval;
}

double test_fs0 (double x)
{
	register double r __asm__ ("fs0") = x;
	__asm__ volatile ("" : "+f" (r));
	foo();
	__asm__ volatile ("" : "+f" (r));
	return r;
}


/* { dg-final { scan-assembler "fmvp.d.x\tfs0,t0,t1" } } */
/* { dg-final { scan-assembler-not "fld" } } */
