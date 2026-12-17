/* { dg-do compile { target { rv32 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-O1" "-O3" "-O[sgz]" "-flto" } } */
/* { dg-options "-march=rv32im -mabi=ilp32 -O2 -mtune=arc-v-rhx-100-series -fdump-rtl-sched2" } */

/* The destination of the earlier instruction must not be a source of the
   later one.  An address update may still fuse when the access uses the
   original base and does not read the update result.  */

/* Load, then an update of the base.  The load result is not a source.  */
int __RTL (startwith ("sched2"))
ls_upd_load_addi (void)
{
(function "ls_upd_load_addi"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a4)
		    (mem:SI (reg:SI a5) [0 S4 A32])))
      (cinsn 4 (set (reg:SI a6)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 5 (use (reg:SI a4)))
      (cinsn 6 (use (reg:SI a6)))
      (cjump_insn 7 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 8)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* Update a different register, then load through the original base.  */
int __RTL (startwith ("sched2"))
ls_upd_addi_load (void)
{
(function "ls_upd_addi_load"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a6)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 4 (set (reg:SI a4)
		    (mem:SI (reg:SI a5) [0 S4 A32])))
      (cinsn 5 (use (reg:SI a6)))
      (cinsn 6 (use (reg:SI a4)))
      (cjump_insn 7 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 8)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* Store, then an update of the base.  */
int __RTL (startwith ("sched2"))
ls_upd_store_addi (void)
{
(function "ls_upd_store_addi"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (mem:SI (reg:SI a5) [0 S4 A32])
		    (reg:SI a4)))
      (cinsn 4 (set (reg:SI a6)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 5 (use (reg:SI a6)))
      (cjump_insn 6 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 7)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* The update writes the base used by the following load.  */
int __RTL (startwith ("sched2"))
ls_upd_dep_addi_load (void)
{
(function "ls_upd_dep_addi_load"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a5)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 4 (set (reg:SI a4)
		    (mem:SI (reg:SI a5) [0 S4 A32])))
      (cinsn 5 (use (reg:SI a5)))
      (cinsn 6 (use (reg:SI a4)))
      (cjump_insn 7 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 8)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* The update result is the value stored by the following store.  */
int __RTL (startwith ("sched2"))
ls_upd_dep_addi_st_data (void)
{
(function "ls_upd_dep_addi_st_data"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a4)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 4 (set (mem:SI (reg:SI a5) [0 S4 A32])
		    (reg:SI a4)))
      (cinsn 5 (use (reg:SI a4)))
      (cjump_insn 6 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 7)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* The update writes the base used by the following store.  */
int __RTL (startwith ("sched2"))
ls_upd_dep_addi_st_addr (void)
{
(function "ls_upd_dep_addi_st_addr"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a5)
		    (plus:SI (reg:SI a5)
				  (const_int 4))))
      (cinsn 4 (set (mem:SI (reg:SI a5) [0 S4 A32])
		    (reg:SI a4)))
      (cinsn 5 (use (reg:SI a5)))
      (cjump_insn 6 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 7)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* The add result is stored, and it is also the add's second source.  */
int __RTL (startwith ("sched2"))
ls_upd_dep_add_st_data (void)
{
(function "ls_upd_dep_add_st_data"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a4)
		    (plus:SI (reg:SI a5)
				  (reg:SI a4))))
      (cinsn 4 (set (mem:SI (reg:SI a5) [0 S4 A32])
		    (reg:SI a4)))
      (cinsn 5 (use (reg:SI a4)))
      (cjump_insn 6 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 7)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* The load result is a source of the following add.  */
int __RTL (startwith ("sched2"))
ls_upd_dep_load_add (void)
{
(function "ls_upd_dep_load_add"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (reg:SI a4)
		    (mem:SI (reg:SI a5) [0 S4 A32])))
      (cinsn 4 (set (reg:SI a6)
		    (plus:SI (reg:SI a5)
				  (reg:SI a4))))
      (cinsn 5 (use (reg:SI a4)))
      (cinsn 6 (use (reg:SI a6)))
      (cjump_insn 7 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 8)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:SI a0))
  ) ;; crtl
)
}

/* { dg-final { scan-rtl-dump {;; Function ls_upd_load_addi \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump {;; Function ls_upd_addi_load \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump {;; Function ls_upd_store_addi \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump-not {;; Function ls_upd_dep_addi_load \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump-not {;; Function ls_upd_dep_addi_st_data \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump-not {;; Function ls_upd_dep_addi_st_addr \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump-not {;; Function ls_upd_dep_add_st_data \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
/* { dg-final { scan-rtl-dump-not {;; Function ls_upd_dep_load_add \((?:(?!;; Function).)*RISCV_FUSE_LS_UPDATE} "sched2" } } */
