;; DFA scheduling description of the ARC-V RHX-100 and RPX-100 cpu
;; for GNU C compiler
;; Copyright (C) 2026 Free Software Foundation, Inc.

;; This file is part of GCC.

;; GCC is free software; you can redistribute it and/or modify
;; it under the terms of the GNU General Public License as published by
;; the Free Software Foundation; either version 3, or (at your option)
;; any later version.

;; GCC is distributed in the hope that it will be useful,
;; but WITHOUT ANY WARRANTY; without even the implied warranty of
;; MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;; GNU General Public License for more details.

;; You should have received a copy of the GNU General Public License
;; along with GCC; see the file COPYING3.  If not see
;; <http://www.gnu.org/licenses/>.

(define_automaton "arcv_rhx100")

(define_cpu_unit "arcv_rhx100_ALU_A_fuse0_early"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_ALU_A_fuse1_early"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_ALU_B_fuse0_early"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_ALU_B_fuse1_early"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_MPY"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_DIV"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_DMP_fuse0"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_DMP_fuse1"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_DMP_FPU"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_FPU"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_fdivsqrt"	"arcv_rhx100")
(define_cpu_unit "arcv_rhx100_issueA_fuse0" "arcv_rhx100")
(define_cpu_unit "arcv_rhx100_issueA_fuse1" "arcv_rhx100")
(define_cpu_unit "arcv_rhx100_issueB_fuse0" "arcv_rhx100")
(define_cpu_unit "arcv_rhx100_issueB_fuse1" "arcv_rhx100")

;; Instruction reservation for arithmetic instructions (pipe A, pipe B).
(define_insn_reservation "arcv_rhx100_alu_early_arith" 1
  (and (eq_attr "tune" "arcv_rhx100,arcv_rpx100")
       (eq_attr "type" "unknown,move,const,arith,shift,slt,multi,auipc,nop,logical,\
		bitmanip,min,max,minu,maxu,clz,ctz,atomic,\
		condmove,mvpair,zicond,cpop,clmul,rotate"))
  "((arcv_rhx100_issueA_fuse0 + arcv_rhx100_ALU_A_fuse0_early) | (arcv_rhx100_issueA_fuse1 + arcv_rhx100_ALU_A_fuse1_early)) | ((arcv_rhx100_issueB_fuse0 + arcv_rhx100_ALU_B_fuse0_early) | (arcv_rhx100_issueB_fuse1 + arcv_rhx100_ALU_B_fuse1_early))")

(define_insn_reservation "arcv_rhx100_mpy32_fused" 4
  (and (eq_attr "tune" "arcv_rhx100,arcv_rpx100")
       (eq_attr "type" "imul_fused"))
  "(arcv_rhx100_issueA_fuse0 + arcv_rhx100_issueA_fuse1 + arcv_rhx100_ALU_A_fuse0_early + arcv_rhx100_ALU_A_fuse1_early + arcv_rhx100_MPY), nothing*3")

(define_insn_reservation "arcv_rhx100_jmp_insn" 1
  (and (eq_attr "tune" "arcv_rhx100,arcv_rpx100")
       (eq_attr "type" "branch,jump,call,jalr,ret,trap"))
  "arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1")

(define_insn_reservation "arcv_rhx100_div_insn" 12
  (and (eq_attr "tune" "arcv_rhx100,arcv_rpx100")
       (eq_attr "type" "idiv"))
  "arcv_rhx100_issueA_fuse0 + arcv_rhx100_DIV")

(define_insn_reservation "arcv_rhx100_mpy32_insn" 4
  (ior (and (eq_attr "tune" "arcv_rhx100")
	    (eq_attr "type" "imul"))
       (and (eq_attr "tune" "arcv_rpx100")
	    (eq_attr "type" "imul")
	    (eq_attr "mode" "SI")))
  "arcv_rhx100_issueA_fuse0 + arcv_rhx100_MPY")

(define_insn_reservation "arcv_rhx100_mpy64l_insn" 6
  (and (eq_attr "tune" "arcv_rpx100")
       (eq_attr "type" "imul")
       (eq_attr "mode" "DI")
       (eq_attr "mul_part" "low"))
  "arcv_rhx100_issueA_fuse0 + arcv_rhx100_MPY, arcv_rhx100_MPY*2")

;; The 1 cycle reservation of the multiplier is only correct for the bonded mul case.
;; Mul high part is usually generated together with the low part.
;; Otherwise, this is 3 cycles too optimistic about multiplier reservation.
(define_insn_reservation "arcv_rhx100_mpy64h_insn" 7
  (and (eq_attr "tune" "arcv_rpx100")
       (eq_attr "type" "imul")
       (eq_attr "mode" "DI")
       (eq_attr "mul_part" "high"))
  "arcv_rhx100_issueA_fuse0 + arcv_rhx100_MPY")

(define_insn_reservation "arcv_rhx100_load_insn" 3
  (ior (and (eq_attr "tune" "arcv_rhx100")
	    (eq_attr "type" "load"))
       (and (eq_attr "tune" "arcv_rpx100")
	    (eq_attr "type" "load,fpload")))
  "(arcv_rhx100_issueB_fuse0 + arcv_rhx100_DMP_fuse0) | (arcv_rhx100_issueB_fuse1 + arcv_rhx100_DMP_fuse1)")

(define_insn_reservation "arcv_rhx100_store_insn" 1
  (ior (and (eq_attr "tune" "arcv_rhx100")
	    (eq_attr "type" "store"))
       (and (eq_attr "tune" "arcv_rpx100")
	    (eq_attr "type" "store,fpstore")))
  "(arcv_rhx100_issueB_fuse0 + arcv_rhx100_DMP_fuse0) | (arcv_rhx100_issueB_fuse1 + arcv_rhx100_DMP_fuse1)")

(define_insn_reservation "arcv_rhx100_fpload_insn" 1
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "fpload"))
  "arcv_rhx100_issueB_fuse0 + arcv_rhx100_issueB_fuse1 + arcv_rhx100_DMP_FPU")

(define_insn_reservation "arcv_rhx100_fpstore_insn" 1
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "fpstore"))
  "arcv_rhx100_issueB_fuse0 + arcv_rhx100_issueB_fuse1 + arcv_rhx100_DMP_FPU")

(define_insn_reservation "arcv_rhx100_fmove" 2
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "mtc,fmove"))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fcvt" 3
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "fcvt,fcvt_i2f"))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fmv_x" 5
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "mfc"))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fcmp" 5
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "fcmp"))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fcvt_f2i" 6
  (and (eq_attr "tune" "arcv_rhx100")
       (eq_attr "type" "fcvt_f2i"))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fmul_dp" 5
  (and (eq_attr "tune" "arcv_rhx100")
       (and (eq_attr "type" "fadd,fmul,fmadd")
	    (eq_attr "mode" "DF")))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fmul" 4
  (and (eq_attr "tune" "arcv_rhx100")
       (and (eq_attr "type" "fadd,fmul,fmadd")
	    (not (eq_attr "mode" "DF"))))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU")

(define_insn_reservation "arcv_rhx100_fdiv_dp" 26
  (and (eq_attr "tune" "arcv_rhx100")
       (and (eq_attr "type" "fdiv,fsqrt")
	    (eq_attr "mode" "DF")))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU + arcv_rhx100_fdivsqrt, arcv_rhx100_fdivsqrt*6")

(define_insn_reservation "arcv_rhx100_fdiv" 14
  (and (eq_attr "tune" "arcv_rhx100")
       (and (eq_attr "type" "fdiv,fsqrt")
	    (not (eq_attr "mode" "DF"))))
  "(arcv_rhx100_issueA_fuse0 | arcv_rhx100_issueA_fuse1) + arcv_rhx100_FPU + arcv_rhx100_fdivsqrt, arcv_rhx100_fdivsqrt*6")

;; RPX-100 (soft) floating points
(define_insn_reservation "arcv_rpx100_xfer" 3
  (and (eq_attr "tune" "arcv_rpx100")
       (eq_attr "type" "mfc,mtc,fcvt,fcvt_i2f,fcvt_f2i,fmove,fcmp"))
  "(arcv_rhx100_ALU_A_fuse0_early | arcv_rhx100_ALU_B_fuse0_early)")

(define_insn_reservation "arcv_rpx100_fmul" 5
  (and (eq_attr "tune" "arcv_rpx100")
       (eq_attr "type" "fadd,fmul,fmadd"))
  "(arcv_rhx100_ALU_A_fuse0_early | arcv_rhx100_ALU_B_fuse0_early)")

(define_insn_reservation "arcv_rpx100_fdiv" 20
  (and (eq_attr "tune" "arcv_rpx100")
       (eq_attr "type" "fdiv,fsqrt"))
  "arcv_rhx100_fdivsqrt*7")

(define_insn_reservation "arcv_rhx100_unknown" 5
  (and (eq_attr "tune" "arcv_rhx100,arcv_rpx100")
       (eq_attr "type" "vfwalu,vfwcvtftoi,vrol,vmidx,vext,vaeskf1,vfredo,
                        vector,sfb_alu,vlds,viminmax,vfcmp,vimov,vsmul,vnclip,
                        vldm,vsetvl_pre,vwsll,vfmerge,vmffs,vclmul,vmpop,wrfrm,
                        vsha2ms,vidiv,vfncvtitof,vaesef,vldr,vlsegdox,vfwmul,
                        vfmul,vfredu,crypto,vmalu,vimul,vghsh,vialu,viwmul,
                        vfcvtftoi,vaalu,vislide1up,vfcvtitof,vfwcvtftof,vgather,
                        vaesz,vbrev,vshift,vsha2ch,vssegtux,vssegtox,vcompress,
                        vcpop,vstux,vfncvtftof,vfrecp,vssegts,sf_vfnrclip,
                        vstox,vstr,vlsegdff,vired,vimovvx,vislide1down,vclz,
                        vfwredu,rdvl,vlde,vaesem,vsm3me,vmiota,vldux,vlsegde,
                        vssegte,vfwmaccbf16,vfwredo,vctz,vsm4k,vsshift,vsts,
                        vmsfs,vfmovvf,vfslide1down,viwred,vslidedown,vfncvtftoi,
                        vsm3c,vnshift,vfalu,vfsqrt,wrvxrm,vfmuladd,vmov,vsetvl,
                        vfclass,vsha2cl,vicmp,vldff,vfdiv,vste,vaeskf2,
                        vfncvtbf16,vandn,vbrev8,vgmul,vaesdm,vlsegdux,vfsgnj,
                        vfmov,rdfrm,vlsegds,vclmulh,vimuladd,viwalu,vfwmuladd,
                        vimerge,vror,rdvlenb,vfwcvtitof,vaesdf,viwmuladd,vrev8,
                        vsm4r,vsalu,vfminmax,vicalu,vslideup,vldox,vstm,
                        vfwcvtbf16,vfmovfv,vfslide1up,vimovxv,sf_vc,sf_vqmacc,
                        sf_vc_se"))
  "(arcv_rhx100_issueA_fuse0 + arcv_rhx100_issueA_fuse1) | (arcv_rhx100_issueB_fuse0 + arcv_rhx100_issueB_fuse1)")

;; Bypasses
(define_bypass 1 "arcv_rhx100_alu_early_arith" "arcv_rhx100_store_insn" "riscv_store_data_bypass_p")

(define_bypass 1 "arcv_rhx100_load_insn" "arcv_rhx100_store_insn" "riscv_store_data_bypass_p")
(define_bypass 1 "arcv_rhx100_load_insn" "arcv_rhx100_alu_early_arith")
(define_bypass 1 "arcv_rhx100_load_insn" "arcv_rhx100_mpy*_insn")
(define_bypass 2 "arcv_rhx100_load_insn" "arcv_rhx100_load_insn")
(define_bypass 1 "arcv_rhx100_load_insn" "arcv_rhx100_div_insn")

(define_bypass 3 "arcv_rhx100_mpy32*_insn" "arcv_rhx100_mpy*_insn")
(define_bypass 3 "arcv_rhx100_mpy32*_insn" "arcv_rhx100_div_insn")
(define_bypass 1 "arcv_rhx100_mpy*_insn" "arcv_rhx100_store_insn" "riscv_store_data_bypass_p")
(define_bypass 7 "arcv_rhx100_mpy32*_insn" "arcv_rhx100_store_insn")
(define_bypass 7 "arcv_rhx100_mpy32*_insn" "arcv_rhx100_load_insn")

(define_bypass 9 "arcv_rhx100_mpy64l_insn" "arcv_rhx100_load_insn")
(define_bypass 9 "arcv_rhx100_mpy64l_insn" "arcv_rhx100_store_insn")
(define_bypass 10 "arcv_rhx100_mpy64h_insn" "arcv_rhx100_load_insn")
(define_bypass 10 "arcv_rhx100_mpy64h_insn" "arcv_rhx100_store_insn")

(define_bypass 3 "arcv_rhx100_fmul"    "arcv_rhx100_fmul*")
(define_bypass 4 "arcv_rhx100_fmul_dp" "arcv_rhx100_fmul*")
(define_bypass 2 "arcv_rhx100_fmul*"  "arcv_rhx100_fmul*" "arcv_fmadd_acc_bypass_p")
