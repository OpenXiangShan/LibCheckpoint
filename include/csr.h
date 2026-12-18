/***************************************************************************************
* Copyright (c) 2020-2022 Institute of Computing Technology, Chinese Academy of Sciences
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#ifndef __CSR_H__
#define __CSR_H__

//no mhartid here

#define CSRS(f) \
  f(frm        , 0x002) \
  f(menvcfg    , 0x30a) \
  f(mstateen0  , 0x30c) f(mstateen1  , 0x30d) f(mstateen2  , 0x30e) f(mstateen3  , 0x30f) \
  f(mstatus    , 0x300) f(medeleg    , 0x302) f(mideleg    , 0x303) \
  f(mie        , 0x304) f(mtvec      , 0x305) f(mcounteren , 0x306) \
  f(mscratch   , 0x340) f(mepc       , 0x341) f(mcause     , 0x342) \
  f(mtval      , 0x343) f(mip        , 0x344) \
  f(pmpcfg0    , 0x3a0) f(pmpcfg2    , 0x3a2) \
  f(pmpaddr0   , 0x3b0) f(pmpaddr1   , 0x3b1) f(pmpaddr2   , 0x3b2) f(pmpaddr3   , 0x3b3) \
  f(pmpaddr4   , 0x3b4) f(pmpaddr5   , 0x3b5) f(pmpaddr6   , 0x3b6) f(pmpaddr7   , 0x3b7) \
  f(pmpaddr8   , 0x3b8) f(pmpaddr9   , 0x3b9) f(pmpaddr10  , 0x3ba) f(pmpaddr11  , 0x3bb) \
  f(pmpaddr12  , 0x3bc) f(pmpaddr13  , 0x3bd) f(pmpaddr14  , 0x3be) f(pmpaddr15  , 0x3bf) \
  f(stvec      , 0x105) f(scounteren , 0x106) \
  f(sscratch   , 0x140) f(sepc       , 0x141) f(scause     , 0x142) \
  f(stval      , 0x143) \
  f(senvcfg    , 0x10a) \
  f(sstateen0  , 0x10c) f(sstateen1  , 0x10d) f(sstateen2  , 0x10e) f(sstateen3  , 0x10f) \
  f(satp       , 0x180)

#define HCSRS(f) \
  f(hstatus    , 0x600) f(hedeleg    , 0x602) f(hideleg    , 0x603) \
  f(hie        , 0x604) f(hcounteren , 0x606) f(hgeie      , 0x607) \
  f(htval      , 0x643) f(hip        , 0x644) f(hvip       , 0x645) \
  f(htinst     , 0x64A) f(henvcfg    , 0x60A) \
  f(hstateen0  , 0x60c) f(hstateen1  , 0x60d) f(hstateen2  , 0x60e) f(hstateen3  , 0x60f) \
  f(hgatp      , 0x680) f(htimedelta , 0x605) \
  f(vsstatus   , 0x200) f(vsie       , 0x204) f(vstvec     , 0x205) \
  f(vsscratch  , 0x240) f(vsepc      , 0x241) f(vscause    , 0x242) \
  f(vstval     , 0x243) f(vsip       , 0x244) f(vsatp      , 0x280) \
  f(mtval2     , 0x34b) f(mtinst     , 0x34A)

#define VL_ID (0xc20)
#define VTYPE_ID (0xc21)
#define VLENB_ID (0xc22)

#define CSRS_RESTORE(name, addr) \
  li t2, addr; \
  slli t2, t2, 3; \
  add t2, t0, t2; \
  ld t1, (t2); \
  .if addr == CSR_MSTATUS; \
    andi t1, t1, ~MSTATUS_MIE; \
  .endif; \
  csrw addr, t1; \


#define STORE_MSTATUS_STATE(state, reg) \
  csrr reg, CSR_MSTATUS; \

#define RESTORE_MSTATUS_STATE(state, reg) \
  csrw CSR_MSTATUS, reg; \

#ifdef CONFIG_CLINT_MMIO
#define CLINT_MMIO              CONFIG_CLINT_MMIO
#else
#define CLINT_MMIO              0x38000000
#endif
#define CLINT_MTIMECMP          0x4000
#define CLINT_MTIME             0xBFF8

#endif
