/* { dg-do compile } */
/* { dg-require-effective-target rv32 } */
/* { dg-skip-if "" { *-*-* } { "-flto" "-O0" "-O1" "-Oz" "-Os" "-Og" } } */
/* { dg-options "-mtune=arc-v-rmx-500-series -marc-v-rmx-500-series-advanced-fusion -march=rv32im -mabi=ilp32 -fdump-rtl-sched2" } */

void g (void);

int
f_alu (int a, int b, int c, int d)
{
  return (a * b + c) ^ d;
}

void
f_br (int a, int b, int c, int d)
{
  if (a * b + c < d)
    g ();
}

int
f_ld (int a, int b, int c)
{
  return *(int *) (a * b + c);
}

void
f_st_addr (int a, int b, int c)
{
  *(int *) (a * b + c) = 0;
}

void
f_st_data (int *p, int a, int b, int c)
{
  *p = a * b + c;
}

int
f_mul (int a, int b, int c, int d)
{
  return (a * b + c) * d;
}

int
f_div (int a, int b, int c, int d)
{
  return (a * b + c) / d;
}

/* { dg-final { scan-rtl-dump "(?s);; Function f_alu .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+3-->\[^\n\]*a0=a0\\^a3" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_br .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+3-->\[^\n\]*pc=.\\(a0<a3\\)" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_ld .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+5-->\[^\n\]*a0=\\\[a0\\\]" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_st_addr .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+5-->\[^\n\]*\\\[a0\\\]=0" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_st_data .*?;;\\s+0-->\[^\n\]*a1=a1\\*a2\[^\n\]*\n;;\\s+0-->\[^\n\]*a1=a1\\+a3\[^\n\]*\n.*?;;\\s+1-->\[^\n\]*\\\[a0\\\]=a1" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_mul .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+9-->\[^\n\]*a0=a0\\*a3" "sched2" } } */
/* { dg-final { scan-rtl-dump "(?s);; Function f_div .*?;;\\s+0-->\[^\n\]*a0=a0\\*a1\[^\n\]*\n;;\\s+0-->\[^\n\]*a0=a0\\+a2\[^\n\]*\n.*?;;\\s+9-->\[^\n\]*a0=a0/a3" "sched2" } } */
