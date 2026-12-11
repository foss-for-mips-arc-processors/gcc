/* { dg-do compile } */
/* { dg-require-effective-target rv64 } */
/* { dg-skip-if "" { *-*-* } { "-g" "-flto" "-O0" "-O1" "-Oz" "-Os" } } */
/* { dg-options "-mtune=arc-v-rpx-100-series -march=rv64im_zbs -mabi=lp64 -fdump-rtl-sched1" } */

__int128 __RTL (startwith ("sched1"))
high_word (void)
{
(function "high_word"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (subreg:DI (reg:TI <0>) 8)
                    (truncate:DI
                      (lshiftrt:TI
                        (mult:TI (sign_extend:TI (reg:DI a0))
                                 (sign_extend:TI (reg:DI a1)))
                        (const_int 64)))))
      (cinsn 4 (set (subreg:DI (reg:TI <0>) 0)
                    (mult:DI (reg:DI a0)
                             (reg:DI a1))))
      (cinsn 5 (set (reg:DI a0)
                    (subreg:DI (reg:TI <0>) 0)))
      (cinsn 6 (set (reg:DI a1)
                    (subreg:DI (reg:TI <0>) 8)))
      (cinsn 7 (use (reg/i:TI a0)))
      (cjump_insn 8 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 9)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:TI a0))
  ) ;; crtl
) ;; function "high_word"
}

__int128 __RTL (startwith ("sched1"))
low_word (void)
{
(function "low_word"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (subreg:DI (reg:TI <0>) 0)
                    (truncate:DI
                      (lshiftrt:TI
                        (mult:TI (zero_extend:TI (reg:DI a0))
                                 (zero_extend:TI (reg:DI a1)))
                        (const_int 64)))))
      (cinsn 4 (set (subreg:DI (reg:TI <0>) 8)
                    (mult:DI (reg:DI a0)
                             (reg:DI a1))))
      (cinsn 5 (set (reg:DI a0)
                    (subreg:DI (reg:TI <0>) 0)))
      (cinsn 6 (set (reg:DI a1)
                    (subreg:DI (reg:TI <0>) 8)))
      (cinsn 7 (use (reg/i:TI a0)))
      (cjump_insn 8 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 9)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:TI a0))
  ) ;; crtl
) ;; function "low_word"
}

__int128 __RTL (startwith ("sched1"))
other_word (void)
{
(function "other_word"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (subreg:DI (reg:TI <0>) 0)
                    (reg:DI a0)))
      (cinsn 4 (set (subreg:DI (reg:TI <0>) 8)
                    (truncate:DI
                      (lshiftrt:TI
                        (mult:TI (sign_extend:TI (subreg:DI (reg:TI <0>) 0))
                                 (sign_extend:TI (reg:DI a2)))
                        (const_int 64)))))
      (cinsn 5 (set (reg:DI <1>)
                    (mult:DI (subreg:DI (reg:TI <0>) 0)
                             (reg:DI a2))))
      (cinsn 6 (set (subreg:DI (reg:TI <0>) 0)
                    (reg:DI <1>)))
      (cinsn 7 (set (reg:DI a0)
                    (subreg:DI (reg:TI <0>) 0)))
      (cinsn 8 (set (reg:DI a1)
                    (subreg:DI (reg:TI <0>) 8)))
      (cinsn 9 (use (reg/i:TI a0)))
      (cjump_insn 10 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 11)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:TI a0))
  ) ;; crtl
) ;; function "other_word"
}

__int128 __RTL (startwith ("sched1"))
same_word (void)
{
(function "same_word"
  (insn-chain
    (block 2
      (edge-from entry (flags "FALLTHRU"))
      (cnote 1 [bb 2] NOTE_INSN_BASIC_BLOCK)
      (cnote 2 NOTE_INSN_FUNCTION_BEG)
      (cinsn 3 (set (subreg:DI (reg:TI <0>) 0)
                    (reg:DI a0)))
      (cinsn 4 (set (subreg:DI (reg:TI <0>) 0)
                    (truncate:DI
                      (lshiftrt:TI
                        (mult:TI (sign_extend:TI (subreg:DI (reg:TI <0>) 0))
                                 (sign_extend:TI (reg:DI a2)))
                        (const_int 64)))))
      (cinsn 5 (set (subreg:DI (reg:TI <0>) 8)
                    (mult:DI (subreg:DI (reg:TI <0>) 0)
                             (reg:DI a2))))
      (cinsn 6 (set (reg:DI a0)
                    (subreg:DI (reg:TI <0>) 0)))
      (cinsn 7 (set (reg:DI a1)
                    (subreg:DI (reg:TI <0>) 8)))
      (cinsn 8 (use (reg/i:TI a0)))
      (cjump_insn 9 (simple_return))
      (edge-to exit)
    ) ;; block 2
    (cbarrier 10)
  ) ;; insn-chain
  (crtl
    (return_rtx (reg/i:TI a0))
  ) ;; crtl
) ;; function "same_word"
}

/* { dg-final { scan-rtl-dump "(?n);; Function high_word .*\\n(?:(?!;; Function ).*\\n)*?.*RISCV_FUSE_BONDED_MUL" "sched1" } } */
/* { dg-final { scan-rtl-dump "(?n);; Function low_word .*\\n(?:(?!;; Function ).*\\n)*?.*RISCV_FUSE_BONDED_MUL" "sched1" } } */
/* { dg-final { scan-rtl-dump "(?n);; Function other_word .*\\n(?:(?!;; Function ).*\\n)*?.*RISCV_FUSE_BONDED_MUL" "sched1" } } */
/* { dg-final { scan-rtl-dump-not "(?n);; Function same_word .*\\n(?:(?!;; Function ).*\\n)*?.*RISCV_FUSE_BONDED_MUL" "sched1" } } */
