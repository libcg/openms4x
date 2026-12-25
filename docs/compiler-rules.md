# c166cc code-generation rules

Reference for the code-generation switches of the `c166cc` compiler in `src/c166cc/`. Each switch is an environment variable `C166CC_*` (or a name in `flags.h`): `1` turns it on, any other value turns it off. Switches are on by default unless marked **off**. `SW_VERSION` selects 430069 (default) or 430037.

Each bullet gives the rule: what the compiler emits and when. Addresses in examples are 430069 addresses.

## R1 Register allocation

- R1.1 — Word scratch order R4, R5, R2, R3, R1, R10, R11. Byte scratch order RL4, RL5, RL3, RL2, RL1.
- R1.2 — A register is "protected" while its descriptor says it holds a stored variable ('st') or a value loaded from const ROM ('rom').
- R1.3 — If every candidate is protected, the one with the oldest descriptor is reused.
- R1.4 — The target of a zero or sign extension (`movbz rX, rlY`) ignores protection.
- R1.5 — A parameter register at its last use, outside loops, is computed in place.
- R1.2b — A stored constant does not protect its register against a ROM load.
- R1.2c — A register holding a loaded (not stored) variable is protected against a constant or ROM load request. Requests for other variables do not see this.
- R1.3 — (revised) If every free scratch register is protected, the first in order is taken.
- R1.2d — A constant or a plain loaded value stored to a fixed array element (constant index, or a folded `((T *)&g)[c]`) protects its register like a scalar store; a computed value does not.
- R1.2e — A computed value stored to a volatile still protects its register.
- R1.2f — After a store through a computed index the value register is protected but is not a known constant (624BE: the next `m = 0` is `mov r15, #0`, not `mov r15, r4`).
- R1.2h — An '@vol' descriptor stops protecting after a conditional jump.
- R1.2i — A frame-local store sets an 'ld' descriptor that does not protect.
- R1.2j — An MDL read-back register is protected (alloc and widen avoid it) until it is overwritten, a label, or a call.
- R1.4c — Widen avoids the base register of the byte load just emitted if it holds a variable or a live MDL value.
- R1.5 — Frame-local value registers are held until the end of the statement or jump condition.
- R1.2j — refinement: the MDL read-back liveness also ends after the statement that follows it.
- R1.2k — A volatile read stored into a far (EXTP) object protects its register.
- R1.2l — After `cmp(b) reg, [mem]`, a loaded ('ld') left register becomes protected.
- R1.2m — A BYTE stored to XRAM (0xE000-0xE7FF) leaves no variable descriptor; a stored constant stays reusable as a constant.
- R1.2b' — R1.2b (a stored constant does not block a ROM load) is limited to words. A stored byte constant does block.
- R1.2m `MDLWORD` — MDL read-back protection applies to word allocations only; widening the MDL register itself is allowed; a byte write ends MDL liveness.
- R1.2n `CALLST` — A byte call result stored to memory does not protect rl4.
- R1.6 `liveness` (per-unit pragma, default **off**) — a staged live-range allocator. The default streaming allocator (R1.1–R1.5) is unchanged.
- R1.5b `FHOLDPTR` — Only frame pointer values are held across statements.
- R1.5c `FSHOLD` — A pointer stored or ++'d into a frame local keeps its register reserved for word allocations until it is read, a label, a call, or the register is overwritten.
- R1.2k `FRPROT` — A frame load avoids a register that holds another frame value.
- R1.2l `FOLDLDP` — A value loaded through a pointer and stored to a folded address protects its register.
- R1.2o `KEEPCONST` — A constant already cached as 'const' is stored from that register.
- R1.2p `KEEPCONST2` **off** — A word constant stored to DPP2 RAM (0x8000-0xBFFF) protects its register as usual, but the same constant is stored again from it.
- R1.2q `CONDROM` — A ROM byte loaded for a zero test (`c == 0` in a condition) avoids a register holding a loaded variable (R1.2c applied to the condition path).
- R1.3b `WFALL` — A word allocation does not go on to R10/R11 when R1-R5 are only protected (not busy); it takes the first free of R2, R3, R1, R4, R5. R1.3 (bytes: first in order) is unchanged.
- R1.4d — (in widen): an extension avoids registers protected by R5.34b if any other R1–R5 is free.
- R1.2t `CMPZPROT` — a global byte loaded only for a zero test that uses the load's flags protects its register.
- R1.5d `LASTPAR` — R1.5 (a parameter at its last use is computed in place) applies only while the parameter is still in its arrival register R12–R15, not after it was moved to a saved register (R9 etc.).
- R1.3c `NEXTFIT` — when R4 is protected and the instruction just emitted was `op [mem], rX` using the register the allocator would pick again, the word allocation moves to the next unprotected register (R5 then R2).
- R1.3c2 `C166CC_NEXTFITK` — R1.3c (NEXTFIT) applies only while rX still holds a known constant (the mask or operand the op used).
- R1.3d `LHALF` — in the WFALL case, a register protected only as the.lo/.hi half of a stored long is taken first.
- R1.5e `CHOLDPTR` — a cached home-parameter value that is not a pointer is not held.
- R1.2k2 `FRPW` — FRPROT applies per access width.
- R1.2t2 `CMPZW` — CMPZPROT also covers a word global stepped in memory two lines back (`add/sub [addr], ONES`).
- R1.2u `IDXCB` **off** — off (default '0'); switched on it breaks 6 functions.
- R1.2v `CONSTB` — a byte allocation avoids a non-RL4 byte register that holds a cached byte constant. RL4 is reused freely.
- R1.2p2 `KCBIT` — no KEEPCONST2 reuse past a bset/bclr issued since the register was stored.
- R1.2w `ANDLD` — in the right side of `&&`, a byte register holding an 'ld' variable is kept.
- R1.2q `C166CC_ALIASST` — ALIASST [425EC, 20BD8]: a global whose address is taken anywhere in the compilation unit (its bytes are read through `((uint8 *)&v)[k]`) is not tracked.
- R1.2r `C166CC_PTRLD` — a register holding a loaded pointer global (word 'ld' descriptor) is protected against other allocations.
- R1.2n' `C166CC_CALLST2` — R1.2n (a byte call result stored to memory does not protect rl4) applies only when the stored variable is also a call argument (2AC2E x3) or is read by the next statement's top-level expression.
- R1.2s `C166CC_STPROTCALL` — a call result stored as a byte to a fixed address (a constant-index array element) protects its register like a plain value (loader routine 78, 099A6: after `movb [0xF704], rl4` the next byte constant goes to RL5).
- R1.2q' `C166CC_ALIASLD` — R1.2q extended from stores to loads.
- R1.2q' `C166CC_ALIASB` — ALIASST does not apply to a byte global whose address is only taken as a plain pointer (no cast, no pragma).
- R1.2x `C166CC_BITKILL` — a BSET/BCLR on 0xFDxx drops a word 'st' descriptor of a variable in FD00-FDFF (bit-addressable RAM; a bit write may change that word).
- R1.2y `C166CC_RFKEEP` — in byte arithmetic `a - t` where t is a frame byte that a register already holds from the compare just before (`movb rl4,[r0]; cmpb rl6,rl4`), that register is kept and the copy of a takes another one (`movb rl5,rl6; subb rl5,rl4`).
- R1.2t3 `C166CC_CMPZONCE` — R1.2t (CMPZPROT) does not protect the register of a byte global that the function reads only in this one zero test (26A38's i_F6D0; 2B46E reads v_401BD again later).
- R1.2t3b `C166CC_CMPZONCEI` — R1.2t3 (CMPZONCE) applies only to a byte in internal RAM (0xF600-0xFDFF).
- `C166CC_XRNPC` — **R1.2m2 XRNPC** — narrows R1.2m (XRNP). A byte stored to XRAM leaves no descriptor only when the source is one of these: - a constant.
- `C166CC_XRNPD` — **R1.2m3 XRNPD** — a word read through a `_huge` pointer (an EXTS access) and stored to XRAM leaves no descriptor, so r2 is free again for the next huge read.
- `C166CC_XRNPSHR` — **R1.2m4 XRNPSHR** — narrows R1.2m (XRNP) the other way: under XRNPC a byte stored to XRAM also leaves no descriptor when the source is a constant shift right of a word in near memory (`x_E606 = v_40508 >> 8`, f_15948: the next byte load of the same word reuses rl4).
- `C166CC_BWRNP` — **R1.2m5 BWRNP** — a word read through a near pointer (`p->m`) and stored to a bit-addressable RAM word (0xFD00-0xFDFF) leaves no descriptor, so the next load reuses the register (`i_FDAE = p->m_40C6E; i_FDB0 = p->m_40C70` is `mov r4,[r9+#4]; mov [0xFDAE],r4; mov r4,[r9+#6]; mov [0xFDB0],r4`).
- `C166CC_HOMENH` — **R1.5f HOMENH** — a pointer parameter left in its home slot by R3.4c is not held to the end of the statement (R1.5b still holds for frame locals).
- `C166CC_HOMEPW` — **R1.2z HOMEPW** — such a home pointer's register copy (`ld`) still keeps a *word* allocation away. A byte allocation may take it, as R1.2 works per access width.
- R1.2c2 `C166CC_OPSELF` — in a compound assignment to direct memory with a constant right side, the stale register copy of v is dropped before the constant is loaded, so the constant goes to the first free register (3DA62 `mov r4,#0x40` right after `mov r4,[v]`).
- R1.2w2 `C166CC_ORLD` — R1.2w ANDLD also holds on the right side of `||`: a byte register loaded for an earlier truth test is kept, so later loads take RL5, RL3. One counter-shape exists (14324, a long chain reusing RL5; not in src).
- R1.2j2 `C166CC_DIVRB` — a quotient read back from MDL after DIV/DIVU counts as an MDL read-back, as in R1.2j (which covers MUL). The next statement's word allocation avoids that register: r3, not r4.
- R1.2q'' `C166CC_ALIASPW` — ALIASB extended to words, and ALIASLD skipped, for a global whose address is taken only as a plain pointer (crc16_table_update(&i_F642, &i_F63A, n)). Its stores and loads stay tracked.
- R1.2r2 `C166CC_PSTNP` — a value read through a pointer global (the desugared ArrayRef(Cast(ID)) with a constant subscript) and stored to a global leaves an 'ld' descriptor.
- R1.2c3 `C166CC_KCMPLD` — a byte variable loaded and compared with an immediate (`cmpb rl,#K`), followed only by conditional jumps, ZEROS stores or bset/bclr, keeps its register against the load of another byte variable in RAM 0x8000-0xBFFF (not XRAM, not far).
- R1.2c3d `C166CC_KCMPLDI` — extends R1.2c3 (KCMPLD): the compared byte variable may also be in internal RAM 0xF600-0xFDFF.
- R1.3w `C166CC_WIPST4` — a byte in rl5 widened to a word right after a word store `mov [m], r4` whose r4 now holds the stored variable is widened in place (`movbz r5, rl5`). The only other hit stores to the stack frame and reloads rl5 from memory first.
- R1.2b2 `C166CC_BSTEND`, scoped by `#pragma c166cc bstend on` — a byte variable stored straight from a call result (`calls; movb [m], rl4`) stops protecting its register after the statement (or the if/switch condition) that stored it, when the variable is not read again in the function, so the next byte load reuses rl4.
- R1.2c3b `C166CC_KCMPIR` — extends R1.2c3: the compared byte variable (RAM 0x8000-0xBFFF) also keeps its register against the load of an internal-RAM byte (0xF600-0xFDFF). Every reuse starts from an internal-RAM variable, which the rule does not cover.
- R1.2c3c `C166CC_KCMPLDX` — extends R1.2c3: the backward scan from the next load to the `cmpb rlR,#K` also passes any straight-line instruction that does not write R (no label, call, return, indirect jump, MUL/DIV, POP/SCXT): a constant into another register, a store from it, an ALU op on memory, `mov r12/r13,#`.
- R1.2c4 `C166CC_KCMPLDW` — a word variable loaded and compared with an immediate (`cmp rN,#K`), followed only by conditional jumps, keeps its register against the next load of a variable from memory when the variable is read again after the current statement (a later statement, or a branch condition after one; anything inside a for/while/do body counts as read again; a switch body does not count as a loop).
- R1.2j3 `C166CC_MDLIND` — an MDL read-back stored through a pointer register or frame (`movb? [rN(+#d)], rX`) ends its protection (1E8BC, 1E9A6, 372CA, 3C360, 5BB4A, 5BC58: 6/6).
- R1.2j4 `C166CC_MDLINDST` — generalises R1.2j3: an MDL read-back stays protected until it is overwritten, a label, a call, or a store through a pointer register or the frame (`mov(b) [rN(+#d)], x`, whatever the source); the end after the next statement (R1.2j refinement, `MDL_STMT`) no longer applies.
- R1.2e3 `C166CC_VOLDST` — `g_vol = v` (non-volatile memory source) keeps the source register protected ('ld' becomes 'st').
- R1.2e4 `C166CC_VOLRRD` — the register just stored to a volatile (R1.2e '@vol' protection) is not protected against the immediate next access of the same volatile: the re-read and the constant of `vol op= K` (417F2, 41A70 `mov r4,#0xFFF0`).
- R1.2d2 `C166CC_VOLVOL` — R1.2b for fixed array elements: a volatile read stored to a fixed array element does not protect its register (14B10 `x_E604[1] = x_E613` reloads into rl4).
- R1.2b' `C166CC_VOLSRC` — an exception to R1.2b.
- R1.2t4 `C166CC_CMPZD2` — an ext-RAM word variable loaded only for a zero test (flags of MOV) protects its register, but only up to the next conditional jump after the test's own jump (4775A reuses r4).
- R1.2t4b `C166CC_CZNOREQ` — refines R1.2t4 (CMPZD2): the ext-RAM word loaded only for a zero test keeps protecting its register past the next conditional jump when the allocation asks for no operand and no class (a shift count, not a load of a memory operand).
- R1.2e5 `C166CC_VOLWNP` — a computed word stored to an ext-RAM volatile does not protect its register against a constant (`mov r4, #0x8000` reuses r4).
- R1.2u `C166CC_WIDNP` — an unsigned byte variable widened into an ext-RAM word (`movbz rX, [b]; mov [w], rX`) protects rX only up to the next conditional jump.
- R1.2w3 `C166CC_ANDLDD` — the 2y ANDLDW, restricted to the right side of && and to the load of an ext-RAM (0x8000-0xBFFF) word for a compare. ANDLDW itself stays off.
- R1.2w4 `C166CC_ORLDW` — on the right of `||` (not `&&`), a word register holding a loaded variable that was just compared (`g_cmped`) is kept, so the next operand's word load takes a fresh register.
- R1.2e6 `C166CC_VOLWNP2` — R1.2e5 VOLWNP also applies against the load of an ext-RAM word.
- R1.2h2 `C166CC_VOLBRD` — R1.2h (an '@vol' descriptor stops protecting after a conditional jump, 5F0C8 SFR) does not apply to an ext-RAM volatile. `(tia = f) > c` keeps rl4 against `movb rl5, #2`.
- R1.2c4 `C166CC_VOLLDB` — a volatile ext-RAM byte load leaves an anonymous loaded descriptor ('@vld'), which is never found again, so every read still reloads.
- R1.2l2 `C166CC_CMPROMX` — an XRAM word compared once (<, >, <=, >=) with a ROM word does not keep its register against: an ext-RAM absolute load (0x8000-0xBFFF); an immediate (#K, req_class const).
- R1.2b2 `C166CC_EXTKROM` — a word constant stored to an ext-RAM variable protects its register against a ROM load.
- R1.2o `C166CC_VOLSTNP` — a value stored to an SFR (0xF000-0xF1FF, 0xFE00-0xFFFF), as a scalar or as an element of an SFR array, does not protect its register (ldr_pwm_t3 08AEC: `mov [0xFE40], r4` then `mov r4, [0xF902]`; ldr_pwm_pwm 08A6C after `mov [r5+#0xF030], r4`).
- R1.2p `C166CC_VOLONE` — of the registers holding values stored to volatile variables, only the latest store protects its register (ldr_pwm_capcom 089C2: after `mov [0xF92C], r5; mov [0xF92E], r4` the pointer is reloaded into R5).
- R1.2z `C166CC_SYMADDRK` — a register loaded with the address of an internal-RAM object (0xF200-0xFDFF, not an SFR) stays protected like a variable for the rest of the function: after `mov r4, #0xF9C8; mov [0xFCF6], r4` the next address goes to R5 (`mov r5, #0xF9C2`, ldr_cap_measure 09D62), while SFR addresses (`#0xFE48`, `#0xFE46`) in R4 are reused.
- R1.2aa `C166CC_PARCOPYNP` — a byte stored from a scratch copy of a parameter (`mov r4, r12; movb [0xE605], rl4`, the parameter still in R12-R15) does not keep the scratch register for the stored variable, so the next byte constant reuses it (`movb rl4, #7`; f_1503C, the first function of f_15830). The copy line must be among the last few lines, with no label, jump or call after it.
- R1.2aa2 `C166CC_REGCOPYV` — a byte register variable in R8/R9 (R3.7b) stored to a volatile in memory does not keep its scratch copy against the copy of that variable for its complement (`vol2 = ~v`, the mirror store): `mov r4, r8; movb [0x80B3], rl4; mov r4, r8; cplb rl4; movb [0x80B4], rl4; mov r5, r8; cmpb rl5, [0x80B3]`. Non-volatile mirror stores of the same shape keep R4 and take R5, as does the non-complement copy after a volatile store.

## R2 Value tracking (register descriptors)

- R2.1 — Every register has at most one descriptor: const value, variable+how ('st', 'ld', 'rom').
- R2.2 — A store replaces the register's descriptor, so the constant it held is forgotten (11614: `mov r5,#0x3FF` again).
- R2.3 — Loads are traced and reused, except volatile ones (1C9C8 reuses r4 for `v-1`).
- R2.4 — A ZEROS/ONES store drops every memory-copy descriptor.
- R2.5 — A label clears tracing only if something still jumps to it after peephole.
- R2.6 — After `op [mem], reg` the register keeps its constant (3C490 byte, 20D96 word).
- R2.7 — Constants are shared by spelling, not by value. This is an inference.
- R2.4 — (revised) A ZEROS/ONES store drops only the stored variable's own descriptors.
- R2.6b — A store whose value came from a volatile load gets an 'ld' descriptor, so it does not protect.
- R2.8 — A store through a pointer drops all memory-variable descriptors (alias assumption). This also applies to R5.26 stores.
- R2.9 — `(v = x) < c` compares the value's source register, not v's copy.
- R2.10 — FITTED, not understood: a register holding a constant is reused only within a short window of statements.
- R2.2b — For `a = b` with b already in a register, the register keeps b's descriptor, protected. A is not recorded as being in that register.
- R2.5 — A bit write invalidates cached copies of the word that contains it.
- R2.9b `ASGCOND` — `(v -= c) < k`: v is updated in its register, then copied to a scratch register for the compare.
- R2.10 `C166CC_LOGRLD` **off** — off (default '0'). Rereading a word variable in a later `&&`/`||` term breaks 6 functions. The 22264 rereads are explained by `volatile` instead.
- R2.8b `C166CC_ROMKEEP` — a store through a pointer (R2.8) keeps 'rom' descriptors, since a RAM store cannot change a ROM value.
- R2.9c `C166CC_ASGIDX` — in `(v = a[i]) <= c` with byte v, the indexed load goes to a scratch register, is copied to v, and the compare uses the scratch (`movb rl5,[r4+#a]; movb rl7,rl5; cmpb rl5,#c`).
- R2.8c `C166CC_FIXST` — a store to g[c] (global array, constant index) has a fixed address and does not drop the other memory descriptors (R2.8).
- R2.7b `C166CC_CONSTW2B` — find_cached does not reuse a word constant for a byte constant request.
- R2.6c `C166CC_ALUKX` — ALUKX [14144 x2, 59422; R4 exempt: 1E232, 40DAC, 40E7A, 40C1A, 3D918, 20F1C, 3DEB6, 46F40, 5BA3A]: a word constant used by `or/and/xor/add/sub [ext], rN` (ext = 0x8000-0xBFFF) with N != 4 keeps rN against every later word allocation until rN is overwritten or a label clears the cache.
- R2.6d `C166CC_ALUKXAGE` — such an R2.6c register is reused past the R2.10 window (5953E reuses the 0x2000 loaded, about 50 statements later).
- R2.9c `C166CC_ASGSCR` — `(v = g op k) < c`, with v a word register variable and g a memory word, builds g op k in a scratch register, copies it to v and compares the scratch (`mov r4,[g]; add r4,#k; mov r8,r4; cmp r4,#c`).

## R3 Locals and parameters

- R3.1 — Parameters arrive in R12-R15, and the return value goes in R4 (byte RL4).
- R3.2 — Locals: - Leaf functions put word locals in free R12-R15 (r12; 32C36: r15).
- R3.3 — Non-leaf functions spill single-use parameters to the user stack.
- R3.4 — Parameters used more than once in non-leaf functions are copied into R9..R6 after the locals (20B58: `mov r9, r12`).
- R3.5 — A homed parameter used in an argument expression is reloaded straight into the argument register. A zero displacement is spelled `[r0]`.
- R3.6 — Frame locals.
- R3.6b — `&local` is `mov rX, r0` for offset 0 and `mov rX, #d; add rX, r0` otherwise (63234).
- R3.7 — A long local takes a register pair (lo = the lower register) from the word-save order, pushed high to low (63234 r7:r8, 63104 r7:r8).
- R3.8 — Parameters that do not fit R12-R15 are passed on the user stack.
- R3.4b — Among promoted (multi-use) parameters, the more-used one gets the higher saved register. The prologue moves are emitted in parameter-register order.
- R3.4d `MOVEDST` — Prologue moves of promoted parameters into saved registers are emitted in destination-register order (r8 before r9), not source order.
- R3.4c `HOMEOVF` — A multi-use word parameter that finds no free R9..R6 stays in its home slot and is read and written there.
- R3.4e `HOMEB` — The same for a byte parameter (read as `movb rlX, [r0+#d]`).
- R3.7b `BYTE8` — A byte local that finds R6/R7 taken goes to R8/R9. Reads copy it to a byte scratch register, writes use a word mov, and `i++` is `mov rT,r8; addb rlT,#1; mov r8,rT`.
- R3.7f `C166CC_BYTE8CALL` (fix) — a byte register variable in R8/R9 compared with an expression containing a call is copied after the call, as R6/R7 words are under WNARROW67: `calls f_51174; mov r5, r8; cmpb rl5, rl4`. Without it the copy was made first and the call clobbered it.
- R3.7c `BYTE8R` — a byte local or parameter that overflows rl6/rl7 takes R8 before R9.
- R3.6c `C166CC_FRMEM` — a frame local at [r0] assigned from a plain scalar global not already in a register is one memory-to-memory move, `movb [r0],[m]` (the C166 MOV(B) [Rw],mem form). Refinement: byte 0 of a byte-indexed view of such a frame local, `((uint8 *)&x)[0]`, copied to or from a plain memory byte is the same memory-to-memory move, `movb [r0], [m]` / `movb [m], [r0]`.
- `C166CC_LEAFL` — **R3.7d LEAFL** — in a leaf function, a long or `_huge`-pointer local takes the first free even pair of R12..R15 (r12:r13), as word locals do (R3.2).
- `C166CC_LEAFHP` — **R3.7e LEAFHP** — under LEAFL, a `_huge`-pointer local takes the next two consecutive free registers, even or odd (r13:r14 after a word local in r12: ); a long keeps the even pair.
- R3.9 `C166CC_SCRLOC` — in a function with calls, the locals of a nested block that contains no call get scratch registers at block entry, alloc(size) in declaration order (p=r4, c=rl5, k=r2; d=r4, s=r5, k=r2).
- R3.9b `C166CC_SCRCONST` — a scratch local assigned exactly one constant and never stepped still holds that constant after its block, so R1.2v keeps the next byte allocation off it (rl3, not rl5).
- R3.9b1 `C166CC_SCRCMPDEAD` — block scratch locals (two word locals of a `{... }` block) whose only use is the `==`/`!=` compare of the block's first statement, an `if`, are released as soon as the compare is evaluated, so the arm reuses their registers: `mov r4, [lim]; mov r5, [cal]; cmp r4, r5; jmpr cc_NE; movb rl4, #0x80` (069 f_15CA8 0x15CD2/0x15D36/0x15D86/0x15DE4, 037 twin f37_159B0 0x159DA/0x15A3E/0x15A8E/0x15AEC).
- R3.9c `C166CC_SCRMM` — `*d++ = *s++` with both pointers scratch-register locals is one memory-to-memory `movb [rD],[rS+]` and then `add rD,#1`.
- R3.3c `C166CC_STEPUSE` — a step of a parameter (`n--` etc.) counts as two uses, read and write. A parameter used only as `n--` is promoted to a saved register (`mov r8,r13`), not homed.
- R3.3d `C166CC_LHOMEFB` ( fix) — a long parameter used more than once is promoted to a saved register pair; when the locals have taken every pair it stays homed on the user stack (pushed at entry, high word first, and read back from its home) instead of failing with StopIteration.
- R3.5b `C166CC_HOMEBLD` — a byte reloaded from its home slot (`movb rlX,[r0]`) avoids a byte register that still holds a byte variable loaded for an earlier compare: rl5, while rl4 holds x_E027 from the `!= 0x3B` test.
- R3.7b — (generalised, no toggle): a byte register variable in R8 or above that receives a memory or computed value goes through a byte scratch: `movb rlT,src; mov rV,rT`.
- R3.9d `C166CC_PARMM` — PARMM [62526; the R3.9c SCRMM shape of the boot copy loops 08374, 08488, 0868A, 093E2, 0A0C2, 0B07C, 0B552, 0B570]: `*d++ = *s++` with both pointers still in their parameter registers (R12-R15) is `movb [rD], [rS+]; add rD, #1`, as SCRMM is for scratch locals.

## R4 Frame

- R4.2 — (all listings, 54240) When a function has saved registers, homes or a frame, every return jumps to one shared epilogue. No 430069 function has two register-restoring epilogues.
- R4b `C166CC_BOOTSAVE` — BOOTSAVE [the serial loader module 08000-0BFFF: 081D4 r8-r9, 0826E r7-r9, 08302 r6-r9, loader routines 0A04A r7-r9 and 0AA1E r8-r9; every multi-save function there]: saved registers are pushed low to high and popped high to low.

## R5 Statements and expressions

- R5.1 — Storing 0 or -1 to direct memory uses `mov(b) [mem], ZEROS/ONES`. This does not apply when the value is already in a register as a constant.
- R5.2 — `x++` / `x--` on memory: - If the value is not in a register, the forms are `sub(b) [mem], ONES` and `add(b) [mem], ONES` (decrement unverified).
- R5.3 — `mem op= expr` becomes `op [mem], reg`.
- R5.4 — Byte operands in word arithmetic are widened with `movbz`/`movbs`.
- R5.5 — A byte constant written to a bit-addressable SFR or ESFR uses `bfldl x, #0xFF, #v`. A word constant uses `mov SFR, #imm`, or `mov SFR, ZEROS` for zero.
- R5.7 — When the result is truncated to a byte (byte store, `(uint8)` cast, byte return), `+ - & | ^` are done in byte registers (1E1B8: `subb`, `addb rl4,[mem]`).
- R5.8 — Multiplication is `mulu`/`mul rA, rB` followed by `mov rA, [MDL]`. A constant factor is loaded into the next free register first.
- R5.8b `C166CC_LMULK` — cval (the 16-bit constant folder) does not fold a product with a 32-bit cast operand (`(uint32)k1 * k2`): it kept only the low word, so `(uint16)(((uint32)100 * 0x1900) >> 16)` became 0 instead of 9. The 32-bit folder (lcval) or, with R5.8c, the run-time multiply handles it.
- R5.8c `C166CC_LMULRT` — a product with a 32-bit cast operand and two constant factors is not folded but multiplied at run time through the 16x16 path (lmul16): `mov r4,#k1; mov r2,#k2; mulu r4,r2; mov r5,[MDH]; mov r4,[MDL]`.
- R5.9 — A ternary is a false-jump to the else arm, the true arm, `jmpr cc_UC` to the join, then the else arm (1DD58, 1409E, 2FFEE, confirmed by the t2 probe). The join is not turned into `rets`.
- R5.10 — A global array indexed by a variable uses `[rI + #base]` after `shl rI,#1` for words.
- R5.11 — A byte in R8-R15 is copied with a word `mov r4, r12` before byte use.
- R5.12 — A complex right operand is evaluated before a simple left one (32C36: `v - (c << 6)`).
- R5.13 — ESFR accesses (F000-F1FF) are prefixed with `extr #1`.
- R5.14 — `bit = bit` becomes `bmov`; `bit = !bit` becomes `bmovn`.
- R5.15 — Far objects are accessed as `extp #page, #1` followed by a 14-bit offset.
- R5.16 — `mem = *p` with p in a register becomes `mov [mem], [Rp]`.
- R5.17 — `_bfld(sfr, mask, val)` becomes `bfldh` for the high byte, then `bfldl` for the low byte.
- R5.18 — A volatile read whose value is discarded becomes `mov ONES, [sfr]` (S0RBUF).
- R5.19 — `bit = <condition>` uses the bit-return jump shape (R6), then `bset target; jmpr cc_UC E; F: bclr target; E:`.
- R5.20 — `*p = mem` (or `p[0] = mem`) with p in a register copies p to a scratch first: `mov r4, rP; movb [r4], [mem]`.
- R5.21 — `&` on a byte variable is computed as a word (`movbz r4,[x]; and r4,#0x00EE`, 23FEA) unless the result is narrowed to a byte, for example by a cast, a byte return or a byte store.
- R5.22 — `x++` on a byte in memory is `subb [x], ONES`.
- R5.13b — A cast that widens a byte memory operand keeps the memory operand, so the target register is loaded later with MOVBZ/MOVBS.
- R5.20b — A store through R6-R9 with no displacement copies the pointer to a scratch register after the value is ready.
- R5.23 — `x[i] op= y` computes the address once, then loads, operates and stores back.
- R5.24 — `*d = *s` with both pointers in registers is a single `mov(b) [Rd], [Rs]` (40078). R5.24b: `*(dst) = *(q + j)` computes the source address, then the destination address, then one `mov(b) [Rd], [Rs]`.
- R5.25 — A bit used as a byte value is `movb rlN, #0; bmov rN.0, bit`.
- R5.26 — An explicit `*(p + c) = mem` (not a subscript) computes the address with `mov rS, rP; add rS, #c`, then copies memory to memory with `mov(b) [rS], [mem]`.
- R5.27 — Division and modulo: divisor to a register, then `mov MDL, dividend`, then DIV/DIVU, then the result is read from MDL or MDH.
- R5.28 — `word op= byte` widens the byte first, with MOVBZ/MOVBS from memory or in a register.
- R5.29 — Multiplying by 2^n is SHL.
- R5.30 — Multiplying by (2^a - 1) * 2^m goes into a new register: `mov t, x; shl t, #a; sub t, x; shl t, #m` (423B8 x*6, 2BA94 x*12).
- R5.31 — `((T *)&global)[c]` is a direct access at the folded address. Because it is an access through a pointer, it keeps no descriptor.
- R5.32 — `a = b = x` loads x into a scratch register, copies it to b, then a takes the scratch register.
- R5.33 — `v = *p` into a register variable loads directly into v's register.
- R5.34 — A byte extended for assignment to a word register variable is extended directly into that register.
- R5.11b — Byte arithmetic on an R8-R15 value first copies it with a word MOV into a byte-capable scratch register.
- Pointer arithmetic: `p + c` and `p += c` scale by the element size.
- R5.12b — The "complex right operand first" rule does not apply when the left operand is a constant being built in an argument register.
- R5.10c — A word register variable indexes a byte array directly, `[rV+#arr]`, without a copy (63104).
- R5.11b — A byte variable in R8-R15 is stepped and compared through a word copy in r4.
- R5.20 — (narrowed) The pointer copy before `*p = mem` / `*p = value` (R5.20, R5.20b) happens only for pointers that only ever hold a constant address.
- R5.20c — Through a parameter-register pointer, `p[0] = mem` is one `movb [r12], [mem]`.
- R5.33b — `v = p[i]...` and the leftmost load of a `v = (x op y...)` chain go straight into v's register (63050 `mov r7,[r8]`, 624BE `mov r13,[r14+#4]`).
- R5.34 — pointer - address constant subtracts the constant from R2.
- R5.3c — SFR op= constant is one register-mode ALU instruction with an immediate.
- R5.35 — `*p++` through a register pointer is a single `mov(b) Rn,[Rp+]`.
- R5.12c — `*p` through a register-variable pointer counts as simple.
- R5.13b — Peephole: `extr #1;X;extr #1;Y` becomes `extr #2;X;Y` (no extr #3/#4 occurs in 430069).
- R5.20d — const_ptrs excludes pointers to volatile data.
- R5.36 — For a constant shifted by a variable count, the count is computed first.
- R5.37 — A promoted unsigned byte `>>` uses shr.
- R5.38 — `_prior` allocates its result register before a loaded operand.
- R5.39 — `*(array+i) op= y`: y first, then `mov rB,#array`, the scaled index, `add rB,idx`, and load/op/store through [rB].
- R5.1b — `a[c] = 0` / all-ones on a named non-far array is `mov(b) [addr], ZEROS/ONES`.
- R5.3d — `a[c] op= y` on a fixed element is `op [mem], reg` (40C1A; this fixed an invalid operand).
- R5.16b — `mem = *(uint8 *)p` is `movb [mem], [Rw]`.
- R5.40 — `~` / `-` of a word memory operand stays a word operation in byte context.
- R5.2c — / R5.23b `p[c]++`, `p[c] op= y` through a pointer register with a constant displacement form the address in a scratch register first (`mov rA, rP; add rA, #c`), then load, operate and store through `[rA]`.
- R5.41 — `*g++ = x` with g a pointer in memory: `mov rA, [g]; mov rT, #size; add [g], rT`, then store through `[rA]` (`mov [rA], [mem]` for a memory source).
- R5.12d — For `v = m + expr` with v a register variable and m a word memory scalar, m is loaded straight into v first (the R5.12 complex-right-first order is not used).
- R5.11c — A byte truth test of a value in R8-R15 goes through a word copy (`mov r4, r13; cmpb rl4, #0`).
- R5.8b — A MUL/DIV word result assigned to memory is stored straight from MDL (or MDH), then read back.
- R5.27b — With a plain memory dividend the divisor is loaded first.
- R5.10d — A power-of-two scaled index into a word/long array is one SHL by the combined shift.
- R5.24c `INDCOPY` — `*p = *q` between plain near pointers is `mov[b] [Rd], [Rs]`; all variable descriptors are dropped.
- R5.23c `FRCPD` — A pointer just loaded from the frame is stepped to the element in place.
- R5.42 `FRNARROW` — `(uint8)` of a word frame object is `movb rlX, [r0+#d]`.
- R5.10e `PIDXSCALE` — `p[i]` through a word pointer scales the index (SHL), index first, then copies the pointer and adds.
- R5.10g `PVSCALE` — `pointer +/- variable` scales the variable by the element size.
- R5.12e `ARRFIRST` — `array + index` loads the array address first unless the index reads memory.
- R5.12f `ARRFR` — For R5.12e a frame or home read does not count as reading memory.
- R5.10f `CASTARR` — `((uint8 *)warray)[x]` indexes like a byte array (`[rI+#addr]`).
- R5.23d `HIBYTEPRE` — In `p->b op= (uint8)v` with v in R8..R15, v is first copied to a scratch register (word mov, R5.11) before the element address is formed.
- R5.4b `BYTEWANT` — A byte left operand of word arithmetic whose result goes to a register variable is loaded into a scratch byte register and extended straight into the variable.
- R5.43 `WIDRV` — `wordregvar = bytevar` reloads with MOVBZ and does not reuse a cached byte.
- R5.32b `ASGEXPR` — an assignment used as a value, `(p[i] = x)` or `(*p = x)`, yields the register that was stored.
- R5.12 — path fix (not a toggle): a byte left operand loaded after the right side is widened.
- R5.40b `NEGWANT` — `-(a+c)` into an argument register computes the inner sum in that register.
- R5.32c `CHAINRV` — in `g2 = g1 = regvar`, the outer store goes through a scratch copy that avoids registers holding a loaded pointer global.
- R5.34b `PTRDIFF` — pointer minus pointer with a non-power-of-two element size: SUB, then `mov rS,#size; mov MDL,rD; divu rS; mov rD,MDL`.
- R5.16c `GPDIRECT` — `mem = *gp`, where gp is a pointer in memory: gp goes to a scratch register, then `mov[b] [mem], [Rw]`.
- R5.16d `GPEXPR` — the same store for a constant-index element of a memory array whose right side reads through a computed near pointer (`a[k] = *e`, e not a plain name): e goes to a register, then `mov[b] [mem], [Rw]` (loader routine 70, 08FE0: `ldr_tx[3] = *ldr_ports[n].hi`).
- R5.16e `INCMEMEL` — `a[k]++` / `a[k]--` on a constant-index element of a memory array steps it in memory like a memory variable (`subb [0xF700], ONES`).
- R5.16f `ALUIND` — the right operand `*p` of a byte-narrowed ALU operation, p computed (not a plain name) into r0-r3, is read by the operation itself (`andb rl4, [r2]`, the C166 short indirect source form).
- R5.16g `STRUCTCPY` — a structure assignment copies through two pointer registers with a counted loop: the destination address, the source address, then the count in r2 when it is free (bytes, or words for a structure with word members): `mov r2, #n; jmpr cc_UC, T; L: movb [r4], [r5+]; add r4, #1; T: cmpd1 r2, #0; jmpr cc_NE, L`. With the switch off a structure assignment is refused.
- R5.16h `EXTRDROP` — a constant store to an extended SFR (`extr #1; mov 0xF1xx, #k`) ends what the code generator knows the registers hold, so the next value is loaded into the first free register again (loader routine 127, 0B978: `mov r4, [0xF80A]` after `mov r4, #0x7C0F`).
- R5.16h2 `C166CC_EXTRDROPB` — narrows R5.16h (EXTRDROP) to its documented evidence, an `extr #1; mov` constant store: a constant byte store to an extended SFR written as `extr #1; bfldl 0xF1xx, #0xFF, #k` does not forget what the registers hold, so a register that still holds a stored value stays protected and the next load takes the next free register.
- R5.16i `SOFCOPY` — `_sof(p)` / `_seg(p)` of a huge pointer register variable is a copy in a scratch register (`mov r5, r6; or r4, r5`), not the variable's register (loader routine 74, 09046).
- R5.16j `LCMPRV` — in a long / huge pointer compare, a register-variable pair on the right is subtracted in place (`sub r4, r6; subc r5, r7`), not copied first (loader routine 74).
- R5.16k `LWCAT` — `lo | (long)hi << 16` with two unsigned word operands is built as a pair like `_mkhp(lo, hi)`: lo into the low register, hi in a scratch register (the pair stays reserved) copied to the high one (loader routine 74, 090C0: `mov r4, [r14]; mov r2, [r12]; mov r5, r2`).
- Without a switch: CALLSAVE2 (both operands contain a call) counts only real calls, not intrinsics (`_sof`, `_rol`...); `_mkhp`'s segment is evaluated with the pair reserved, so it lands in a scratch register and is copied (113 and 121 are unchanged).
- Without a switch: in a byte-narrowed ALU operation the left operand's register is held while the right operand is computed (it was free to be reused, giving wrong code).
- R5.32d `PREDECV` — `--x` / `++x` on a byte through a pointer, used as a value, is compiled as `x -= 1` through ASGEXPR (which accepts -= / +=). Flags are not reused, so an explicit CMPB follows.
- R5.31b `MISDISP` — `((T *)((uint8 *)p + c))[k]` with p a register variable is `[Rp+#c+k*size]`.
- R5.16d `MEM0` — `mem = p->first word` is `mov [mem], [Rp]`.
- R5.23e `BASEFIRST` — `a[i*k] op= y` on a byte global array, k not a power of two: `mov rA,#a`, then the scaled index, then `add rA,rI`.
- R5.42 `POSTINCV` — `v++` on a register variable used as a value: copy to scratch, step in place, use the copy.
- R5.11b `HIBOP` — a byte register variable in R8+ `op=` y: y first, then `mov rT,rV; opb; mov rV,rT`.
- R5.23f `WBPRE` — `p->w op= byte` (memory or homed p): the byte is loaded and extended first, then the address is formed.
- R5.40b `IND2IND` — `q[i] = p[j]` through two computed element addresses (p not a plain variable): source address first, then destination address, then one `movb/mov [Rd], [Rs]`.
- R5.44 `ORPROP` — ORPROP [5D66C, 2FCE4, 2FB22, 2DA30]: in a byte `|` chain of 3+ globals, a later operand known from a constant store just before is replaced by the constant; known constants are merged into one last operand and a zero is dropped.
- R5.16e `MEM0B` — MEM0 (`mov [mem],[Rp]`) also for a byte first member.
- R5.16f `MEM0A` — `a[c] = p->first`, p a register variable: `mov [a+c*size],[Rp]`.
- R5.45 `ARRFOLD` — ARRFOLD [49AB0]: a global array plus a constant is one immediate address.
- R5.45b `C166CC_ADDRFOLD` — `&x + c` / `&x - c` on a global object at a fixed address is one immediate, c scaled by the size of x (`&CC16IC - 0x10` is `#0xF140`, ldr_cap_measure 09D62).
- R5.12g `KBYTER` — `K - byte` into an argument register: the byte is extended first, then `mov rArg,#K; sub`.
- R5.12g2 `C166CC_KSUBRF` — KSUBRF (extends R5.12g to any operand that needs a register): `K - x` built in an argument register with x not simple loads x first, then `mov rArg,#K; sub rArg,rX`.
- R5.10e `IDXDISP` — `a[i + c]` on a global byte array folds c into the displacement.
- R5.10e2 `C166CC_IDXDISPW` — `a[i + c]` / `a[i - c]` on a global word array: the index is copied and shifted, and 2c is folded into the displacement (`mov r4, r12; shl r4, #1; mov r8, [r4+#0xE210]` for `ldr_cap_ic_hi[ch - 0x1D]`, ldr_cap_measure 09D62).
- R5.12h `C166CC_CALLRF` — CALLRF [2D63C]: a right operand containing a call is evaluated first even when the left operand is not simple (and has no call).
- R5.46 `C166CC_HEXU` — HEXU (C standard): a hex constant above 0x7FFF, or a `u` suffix, is unsigned int. No existing match changed.
- R5.4c `C166CC_CALLWID` — a byte call result in `call op const` built for an argument register is extended straight into that register.
- R5.17b `BFLDADJ` **off** — default OFF.
- R5.48 `C166CC_BITOP` — BITOP (C166 Instruction Set Manual, BCMP: N = XOR, C = AND, V = OR, Z = NOR) [3051E, 59192]: `bit = a ^ b`, `a & b`, `a | b` on bit variables is BCMP followed by BMOV of PSW.0 / PSW.1 / PSW.2.
- R5.25b `C166CC_BITVC` — the byte cleared for `(uint8)bit` is allocated as a constant load, so R1.2c keeps a loaded variable's register.
- R5.47 `C166CC_BYTEOF` — `((uint8 *)&g)[k]` on a plain global is the byte memory operand g+k (so `w += BYTE(x, 1)` is MOVBZ rX, [x+1]).
- R5.49 `C166CC_CALLRV` — for `regvar = f op k` as a statement, the call result is moved into the variable's register first and the operation is done there.
- R5.17c — cpu21s (`#pragma c166cc cpu21s on`) (Infineon C167CR errata CPU.21; FIT to the FD94 module 204EA-2127A, 13 BFLDs): in a module built with the selective CPU.21 bypass, ATOMIC #1 goes before a BFLDx whose third byte b3 (BFLDL mask8, BFLDH data8) meets one of these: - b3 = 0xFy and the previous instruction writes GPR Ry.
- R5.48c `C166CC_BITOPEQ` — BITOPEQ [622E0]: `b |= c`, `b &= c` and `b ^= c` on two bit variables are single BOR / BAND / BXOR instructions.
- R5.48d — BITTGL [58504]: `b ^= 1` is `bxor b, ONES.0` (ONES.0 is a constant 1 bit; 8 sites in 430069).
- R5.50 `C166CC_SCAST` — SCAST [58504; 11 sites]: `(sint8)` of an unsigned byte variable loads the byte (`movb rl4, mem`) and then widens from the register (`movbs rX, rl4`, straight into an argument register).
- R5.32e `C166CC_ASGMEM` — ASGMEM [127DA]: `(g = x)` as a value, with g a global, is the register stored to g.
- R5.32 — (fix): `a = b = x` with b a byte register variable in R8/R9 copies into it with a word MOV (R3.7b).
- R5.32b `C166CC_CHAINREG` — `m = v = e`, m in memory and v a register variable, stores m from the register e was computed in (v gets the copy), and that register is not described as holding m: `calls f_5029A; movb rl6, rl4; movb [0x80AE], rl4` and the next argument copy takes R4 again (`mov r4, r8`; 069 f_53A3A 0x53AEE).
- `C166CC_CHAINRB` — CHAINREG for `m = v = e` with m a byte in memory and v a word register variable (R8-R15, no byte half): m is stored from the scratch register the value was computed in when it has a byte half: `movbz r4, rl5; mov r8, r4; movb [0x821F], rl4` (069 f_369DA 0x36B0E, `v_4021F = s = (uint16)(uint8)(s / 6)`, twin 037 f37_399CA 0x39AFE).
- `C166CC_CHAINARR` ( fix) — `m = a[i] = e`, m in memory and a[i] an element of an array: m is stored from the register the element was stored from (the array store path records its source register for the chain): `calls 0x0D:0x111E; mov r5, r7; shl r5, #1; mov [r5+#0xE228], r4; mov [0xE234], r4` (069 f_5640E 0x56CDE; twin 037 f37_2A082 0x2A8D8).
- `C166CC_RHSCALLMW` — in a word read-modify-write through memory whose right side is a real call (RHSCALLM), a byte call value is zero- (or sign-) extended before the operation: `calls 0x0D:0x029A; movbz r4, rl4; mov r5, #0xE284...; add r2, r4`.
- `C166CC_ARRINCIDX` — a byte element of a memory array (not paged, not a frame array) stepped with ++/-- at a variable index builds its pointer index first: `movbz r4, [0x8088]; mov r5, #0x818C; add r5, r4; movb rl4, [r5]; subb rl4, #1; movb [r5], rl4` (069 f_5640E 0x56754; twin 037 f37_2A082 0x2A34A).
- `C166CC_DIVRVW` — refines DIVFIRSTR: a dividend that is a plain word register variable (not shifted), divided into another word register variable, goes to MDL straight from its register and the quotient is read into the result variable: `mov r4, #6; mov [0xFE0E], r9; div r4; mov r6, [0xFE0E]` (069 f_5640E 0x56E14; twin 037 f37_2A082 0x2AA0E). The copy form `mov rT, rV; mov [0xFE0E], rT` only where the dividend is shifted or the quotient goes to a scratch register.
- `C166CC_CMPCALLRV` — a compare of a call that has exactly one argument, a word register variable, with a word in memory loads the word into a scratch register: `mov r12, r9; calls 0x0A:0xFFEE; mov r5, [0x067E]; cmp r4, r5`, two families.
- `C166CC_NEGRVSH` — refines NEGRV: a word in memory shifted left by a constant, negated into a word register variable, is computed and negated in the register variable: `mov r9, [0x00E4]; shl r9, #6; neg r9` (069 f_5640E 0x56F9E; twin 037 f37_2A082 0x2ABAC). The scratch-then-copy form `neg r4; mov r9, r4` only for register operands (`a = -a`, `-(0x8000 + r9)`, a byte widened from a register).
- `C166CC_CMPASGM` — `(m = v) op K` with m a word in memory and v a word register variable: m is stored from v, then v is copied into a scratch register and the scratch is compared: `mov [0xE268], r8; mov r4, r8; cmp r4, #0x0064` (069 f_5640E 0x57132; twin 037 f37_2A082 0x2AD40).
- `C166CC_WARRBASE` — a word element of a memory array indexed by a byte variable in memory (not a register variable) is stepped (`++`, `--`, `+=` and the other memory ALU operations) through a pointer built base first: `mov r4, #0xE290; movbz r5, [0x8089]; shl r5, #1; add r4, r5; mov r5, [r4]; add r5, #1; mov [r4], r5` (069 f_5640E; twin 037 f37_2A082 ).
- `C166CC_MBZASGFL` — `(v = f(...)) == 0` (or `!= 0`) where v is a word register variable and the assignment ends in `movbz rV, rl4` (f returns a byte): the zero test uses the flags set by the `movbz` instead of comparing the byte return register, `movbz r9, rl4; jmpr cc_EQ`.
- `C166CC_ROLPRIOR` - `_rol(v, _prior(v))` (or `_ror`) of one variable: the count `_prior(v)` is evaluated first, then v is copied into a scratch register and rotated, `prior r4, r8; mov r5, r8; rol r5, r4`.
- `C166CC_PTRADDRHS` - a byte store `*p = x + *p` through a pointer register variable p, where x is computed: x is computed first, then `*p` is loaded into a scratch byte register and x is added into it, `mov r4, #0x0010; add r4, r9; movb rl5, [r7]; addb rl5, rl4; movb [r7], rl5`.
- `C166CC_ZARGMEM` — a constant 0 argument that sits between an argument that is a call result and one that is a plain word variable in memory (not a frame or paged variable) is loaded from ZEROS: `mov r12, r4; mov r13, [0xFF1C]; mov r14, [0x098A]` (069 f_19102 0x1917A and 0x191D2, `clamp_u16(mul_u16_shr11_sat(...), 0, c_7098A)`; twin 037 f37_18922).
- `C166CC_MEMMMS` — a word or byte in memory set from `*p` (p a pointer register variable, or a pointer parameter homed in the frame) is one memory-to-memory move `mov [0xFDAE], [r14]`.
- `C166CC_NEGRV` — `v = -p->m` / `v = -p->a[i]` with v a word register variable (R8-R15) and a word member: the member is loaded straight into v and negated there (`mov r9, [r7+#0x10]; neg r9`) instead of a scratch load, negate and copy (069 f_34C8C `t = -p->m_40960`, twin 037 f37_37D3E).
- `C166CC_B8RCAST` — in a byte operation, a right operand in a word register variable without a byte half (R8-R15) is first copied to a scratch register that has one: `mov r5, r9; subb rl4, rl5` (069 f_34C8C 0x350DA, `p->m_40975 - (uint8)t`, twin 037 f37_37D3E).
- `C166CC_IDXFIRSTB` — a byte element of a member array `p->a[i]`, p a register pointer, whose index expression reads p itself (another member of *p, or `++p->m`) is addressed index first: the index into its register, then `mov rB, rP; add rB, #off; add rB, rI` (069 f_34C8C 0x34FA6 `p->m_40976[++p->m_40975]`, 0x350DA `p->m_40976[(uint8)(p->m_40975 - t)]`; f_5BAAC 0x5BB02, 0x5BC10 index `[r8+#0xA1]` / `[r8+#0xA3]`).
- `C166CC_LSHRTMP` — a long shifted right by 1-15 carries the high word's low bits through R4 when the pair is outside R4/R5 (`mov r4, r13; shr r12, #2; shr r13, #2; shl r4, #14; or r12, r4`, 069 f_34C8C 0x350FA, the long built in the argument registers of a call) and through R2 when the pair is R4:R5. Census of the shape (each image): R2 9 times, always with the pair R4:R5; R4 3 times, with R12:R13 or R7:R8.
- R5.48e `C166CC_BITOPN` — BITOPN [1CB2E, 27F06]: `b |= !c` (and &=, ^=) puts !c in PSW.6 with BMOVN, then `bor b, PSW.6`. This is the same negated-operand device as R5.48.
- R5.48f `C166CC_BITOPR` — BITOPR (C166CC_BITOPR): `a ^ !c` builds the negated operand with `bmovn PSW.6, c`, then `bcmp a, PSW.6`; `a ^ nzw(x)` (an R13c inline operand) evaluates the leaf, `bmovn PSW.6, PSW.3`, then `bcmp a, PSW.6`.
- R5.25c `C166CC_BITW` — BITW (C166CC_BITW): `wordregvar = (uint16)bit` is `mov rN,#0; bmov rN.0, bit`.
- R5.33c `C166CC_BSHR` — BSHR (C166CC_BSHR): `byte regvar = word >> 8` is shifted in a scratch register and copied with MOVB.
- R5.11b `C166CC_R8NARROW` — R8NARROW (C166CC_R8NARROW): a byte view of R8-R15 widened into a register goes through a word MOV to a scratch register, then MOVBZ.
- R5.25d `C166CC_BCALLV` — BCALLV (C166CC_BCALLV): `(uint16)bitfunc` is `mov r,#0; bmov r.0, PSW.6`.
- R5.35b `C166CC_TERNRV` — TERNRV (C166CC_TERNRV): `v = c ? v: x` on a word regvar is built in place (only the x arm stores); the join label is `_E` so R6.4b does not fold the jump over a jump.
- R5.11d `C166CC_CRVB` — right after `wordregvar = f` (`mov rV,r4`), the next byte use of that value reads r4, not rV.
- R5.11e `C166CC_CRVBJ` — CRVB does not reach across a jump: after `v = f; if (PSW_N) { st = v...}` the byte store reads v again (`mov r9, r4; jnb PSW.0, L; mov r4, r9; movb [0xF702], rl4`, loader routine 78 at 099A6).
- R5.34c `C166CC_PDNARROW` — `(byteptr - &g) +/- k` stored to a byte is computed in word ops: `mov t,#&g; mov d,p; sub d,t; add d,#k`.
- R5.25e `C166CC_BITB` — a bit used as a byte operand in a narrowed expression loads as `movb rl,#0; bmov r.0,bit`.
- R5.20e `C166CC_PREINCST` — `*++p = v` through an R6-R9 pointer regvar: evaluate v, `add rP,#sz`, `mov rT,rP`, `movb/mov [rT],v`.
- R5.10g `C166CC_CASTDISP` — `((uint8 *)warray)[x + c]` folds c into the displacement.
- R5.10h `C166CC_ARRCONST` — a read of g[c] (global scalar-element array, constant index) is a plain variable at g + c*size, the same as a scalar (direct `movbz r13,[m]`, load reuse across compares). Reads only.
- R5.20f `C166CC_POSTG` — `g++` / `g--` used as a value: the old value is loaded into a scratch register, then the in-memory step (`sub [m],ONES` / `add [m],ONES`, R5.x), flags unknown afterwards; the scratch is the value.
- R5.30b `C166CC_MULWANT` — x * (2^a - 1) (R5.30) whose result goes to a word register variable is built in that variable (`movbz r4,[m]; mov r9,r4; shl r9,#2; sub r9,r4`); a byte x is loaded into a scratch, not into the variable.
- R5.20g `C166CC_POSTINCST` — `*p++ = v` through a pointer register variable: the value first, then a scratch copy of the pointer, `add rP,#size`, the store through the copy (`movb rl4,#0xFF; mov r5,r9; add r9,#1; movb [r5],rl4`).
- `C166CC_PDSUBM` — **R5.34c PDSUBM** — after pointer − pointer (R5.34b) stored to memory, the register that held the subtracted address constant (`mov r2,#0x508E`) stays protected.
- `C166CC_WIDFR` — **R5.43b WIDFR** — R5.43 (a word variable assigned a byte variable reloads it with MOVBZ) does not apply to a frame or home byte.
- R5.2c `C166CC_PTRINC` — PTRINC (3D918): `p++` / `p--` on a pointer held in direct memory whose element size is > 1 is `mov rX, #size; add/sub [p], rX`
- R5.6b `C166CC_SFRZ` — SFRZ (assembler-form fix, 5E432): a word SFR/ESFR = 0 is `mov SFR, #0x0000`. The former `mov SFR, ZEROS` has no C166 encoding (MOV reg,reg is GPR-only).
- R5.18 `C166CC_SFRMV` — SFRMV [5E272 (5 stores), also 01EC2 and the many MDL/MDH stores in 430069]: a direct word global (or a global word-array element with a constant index) = a word SFR/ESFR is one `mov mem, SFR` with the SFR as the short register operand, `extr #1` first for an ESFR (ADDAT2).
- R5.24c `C166CC_INTPTR` — `*(T *)d = *(T *)s` with d and s integer (non-pointer) word register variables: each cast value is copied to a scratch register, source first, then one MOV(B) [Rd'],[Rs'].
- R5.1b `C166CC_PTRNULL` — PTRNULL [3 sites: 081F6, 08350, 08C04 outside the list]: a null constant stored to a pointer variable is `mov r4,#0; mov [m],r4`, not the R5.1 ZEROS store.
- R5.18b `C166CC_SFRMVL` — a word SFR = a direct non-SFR word global, or = another (volatile) word SFR, is one `mov SFR,[mem]`, with the destination SFR as the short register operand.
- R5.20h `C166CC_PREG` — `++g` / `--g` on a direct byte or word global used as a value: g is stepped in memory as in the statement form (`subb [g],ONES`), then the new value is loaded into a scratch register.
- R5.27c `C166CC_DIVK` — when the next statement divides by the same constant, the divisor register (`mov rK,#k`) is reused, not reloaded.
- R5.15b `C166CC_FARLST` — FARLST (C166 EXTP semantics, not): a long store to a far object puts `extp #page,#2` before its two word stores.
- R5.15c `C166CC_FARRD` — FARRD (C166 EXTP semantics; the movb/movbz choice is): a read of a far byte or word scalar (fc_/fv_/fl_, page from the name) is one `extp #page,#1` over the access.
- R5.30c `C166CC_MULK2` — MULK2 [09B7E x*36, 15864 x*5 (3 sites), 61C5E x*10 (6 sites); no 16-bit MULU by such a constant in 430069.
- R5.30d `C166CC_SHLMERGE` — SHLMERGE [61C5E x2; the only consecutive SHLs of one register in 430069 are 3 sites in the 77xxx/7Axxx data area]: a shift that scales an element index, emitted right after a shift that ends the index product, becomes one SHL by the sum (x*12 for a word member: `shl #2; sub; shl #2`).
- R5.47 `C166CC_ADDRNL` — ADDRNL [C semantics]: `&x` is never a long expression, even when x is a long (an address is a near word).
- R5.40c `C166CC_NEGCOPY` — for -v into an argument register, with v held in a protected scratch register, the value is copied first.
- R5.20i `C166CC_PREGLD` — PREGLD [627DC; the reload-and-compare protects at..55D4A]: the value reloaded by `++g` gets an 'ld' descriptor.
- R5.2d `C166CC_PREINCP` — `++`/`--` used as a value on an array or `*` element through a pointer: address in a register, load into the wanted register, add/sub #1, store back (; also 412AC `--T[j].f5`).
- R5.8c `C166CC_MULKR` — a constant multiplier already held in a free register is used again by MUL/MULU (412AC 41300; the #0x36 cluster 3707C-37768, where one loaded multiplier serves two or more MULUs).
- R5.12i `C166CC_MASKRF` — `(cast)(vol & K)` (volatile word in direct memory) against a side reading an indexed element (no call): the element side is computed first, then the volatile is read and masked; `cmp rVol, rElem` / `or rVol, rElem`.
- R5.48g `C166CC_BITCHAIN` — a nested & / | / ^ chain of bits is built with chained BCMP into PSW bits.
- R5.48h `C166CC_BITCHAIN` — BOPCOND (under BITCHAIN): `(b |= x)` or `(b &= x)` used as a condition is the assignment followed by `jmpr cc_V/cc_NV` (|=) or `cc_ULT/cc_UGE` (&=).
- R5.19b `C166CC_BITCSTMT` — in `bit = cond`, bit leaves use the statement form `jnb/jb b, F`, compare leaves use `jmpr INV[cc], F`, and the || continuation is a soft label.
- R5.9b `C166CC_TERNCV` — a ?: that is a call argument or a compare operand and whose condition is && or || builds that condition in value context (R(top=False) plus a label) and does not use fj.
- R5.9c `C166CC_TERNRELOAD` — after a compare of two non-constant operands, the true arm of a ?: reads its memory operand again; it does not reuse the compare register.
- R5.33d `C166CC_SHRBRV` — a word register variable = byte >> const is shifted in a scratch register, then copied (`movbz r4, [m]; shr r4, #1; mov r13, r4`).
- R5.12j `C166CC_BYTELF` — R5.12 (complex right first) does not apply to `byte_mem | (y << k)` or `byte_mem + (y << k)`. The byte is extended first.
- R5.12l (no flag; a correctness fix) — an operation narrowed to a byte whose right operand is a word register variable in R8-R15 (no byte form) is computed at word width; the low byte is the same.
- R5.12m `C166CC_WNARROW67` — a word register variable in R6 or R7 that is read as a byte (a byte compare, a byte store, a `(uint8)` cast that is widened again, the byte right operand of a byte operation) is first copied to a scratch register by a word move, as R5.12l does for R8-R15, and the byte half of the copy is used: `mov r4, r7; cmpb rl4, [0x8220]`, `mov r4, r6; movb [0x81C5], rl4`, `mov r4, r7; movbz r12, rl4`.
- R5.12n `C166CC_WLOAD67` — a word register variable in R6 or R7 set from an indexed byte (`w = t[i]`, an array element read through a register index) gets the byte in a scratch register first and is extended from there, instead of loading the low half of R6/R7 itself: `movbz r4, [0x8186]; movb rl5, [r4+#t]; movbz r7, rl5`, not `movb rl7, [r4+#t]; movbz r7, rl7` (the destination side of R5.12m). Not in the loader module (as R5.12m).
- R5.12o `C166CC_RFWANT` — in `v = x op y` (word + - & | ^) with v a word register variable, when the right operand is made first (a call or a computed operand on the right) and the left operand is a byte (a memory byte, or an indexed byte already in a scratch register), the left byte is extended straight into v and the operation is done there: `calls f; movbz r4, rl4; sub r4, #0x0080; movbz r6, [0x81D3]; add r6, r4`, not `movbz r5, [0x81D3]; add r5, r4; mov r6, r5`.
- R5.12p `C166CC_NEGBWANT` — `v = -x` (or `~x`) with v a word register variable and x a byte (a memory byte, a call result or a byte already in a scratch register) extends x straight into v and negates it there: `movbs r9, [0x8C01]; neg r9`, `calls f; movbz r6, rl4; neg r6`, not `movbs r4..; neg r4; mov r9, r4`.
- R5.12q `C166CC_NEGIDX` — a call argument `-a[i]` or `-p->m` (a word read through a register with a displacement) is read straight into the argument register and negated there (`mov r13,[rX+#d]; neg r13`), not through a scratch register and a copy.
- R5.12m `C166CC_SHRWIDE` — in a byte-narrowed `(w >> n) & K` (w a word, K a constant), the AND stays at word width after the shift (`shr r4, #8; and r4, #3; movb [r14], rl4`: loader routines 61 and 66, 08E5E and 08EEE).
- R5.12k `C166CC_REGLF` — a left operand made only of word register variables (~ & | ^) counts as simple against a right operand that reads memory. `c & a & (m1 & m2)` builds (m1 & m2) first.
- R5.11e `C166CC_B8RV` — in `d = s op x` (+, -), with s a byte in R8-R15 and d a byte register variable, the word copy goes straight into d (`mov r7, r8; subb rl7, [m]`).
- R5.16g `C166CC_MEMSZ` — MEMSZ (C semantics, a correctness fix): `w = *p`, with w a memory word and p a byte pointer, is not the R5.16 `mov [w], [rP]` word copy, which would read two bytes.
- R5.48i `C166CC_BITOPCMP` — BITOPCMP (C166CC_BITOPCMP): `(a op b) != c` / `== c` with a two-bit operation (^, &, |, as R5.48, a negated first operand via BMOVN PSW.6) on the left and a bit variable on the right: the R5.48 BCMP of the inner operation, then `bcmp PSW.k, c` with k the flag that holds its result (N = xor, C = and, V = or), then the R5.48b jump on N.
- R5.48j `C166CC_BASGV` — a bit assignment used as an operand.
- R5.48k `C166CC_CMPVAL` — 0/1 word operands of a word `&`, `|`, `^` that has a compare, `!bit` or bit-assignment operand: a compare is `c ? 1: 0` with immediate arms (`cmpb rl5, #1; jmpr cc_EQ, L0; mov r5, #1; jmpr cc_UC, L1; L0: mov r5, #0; L1:`), a bit is `mov rT, #0; bmov rT.0, b`, `!b` is `bmovn PSW.6, b; mov rT, #0; bmov rT.0, PSW.6` (f_1229A 0x122EA-0x12318, then `and r4, r5`; the flags of the last AND end the PSW.6 chain).
- R5.48l `C166CC_HOMEB8` — a live homed word parameter in r8-r15 (no byte form) on the right of a byte read-modify-write through a pointer is copied first, as HIBYTEPRE does for a register variable (`mov r4, r13; movb rl5, [r9]; addb rl5, rl4; movb [r9], rl5`; f_6121E 0x61230-0x61236, 037 0x56256).
- R6.12c2 `C166CC_BCALLRF` — a byte compare whose right side contains a call and whose left side is not a plain variable or constant (an indirect or computed byte) makes the call first, then reads the left into another register and compares (`calls; movb rl5, [r9+#0x00BE]; cmpb rl5, rl4`, f_3BF6A 0x3C2A0).
- R6.12c3 `C166CC_B8CALLRF` — a byte-narrowed operation (`+`, `-`, `&`, `|`, `^` computed as a byte, e.g. under a `(uint8)` cast) whose right side contains a call and whose left side does not makes the right side first, then reads the left byte, then does the operation: `calls f_5029A; movbz r4, rl4; movbz r5, [0x0B09]; sub r5, r4...; movb rl4, [0x0B09]; subb rl4, rl5` (the scale expression of the carved f_32C92, 069 0x33B9A area, and its 037 twin f37_35D66). It is the byte-operation counterpart of R6.12c2.
- R6.12c4 `C166CC_LCALLSAVE` — a 32-bit operation (`*`, `/`, `+`, `-`, `&`, `|`, `^`) whose left value sits in caller-saved registers (r1-r5, r10-r15) and whose right side contains a call pushes the left pair on the user stack before the right side (`mov [-r0], rLO; mov [-r0], rHI`) and pops it after (`mov rHI, [r0+]; mov rLO, [r0+]`), into the pair the operation needs (r4:r5 for the `rt_lmul` / divide helpers) or, when the right value is a pair in that place, into a free pair. The same save covers the low word of a long used as a word or as a truth value (`(uint16)(a + f)`, `if (a + f)`) and a long compare whose two sides both contain calls.
- R6.12c5 `C166CC_LMULSVW` — a 32-bit `*` whose left value was saved on the stack by LCALLSAVE and whose right side is a word (a word call result, zero-extended in r4) pops the saved pair into r11:r10 and multiplies it by r4 in place: `mov r11,[r0+]; mov r10,[r0+]; mulu r10,r4; mov r11,[0xFE0C]; mov r10,[0xFE0E]`, result in r11:r10.
- R10.16f `C166CC_LMDSVW` — extends R10.16e (LMDPROT): the r4/r5 protection set by an LMULSVW product ends two statements after the product, instead of at the next label or call.
- R1.2x `C166CC_LHIMARK` — after a 32-bit memory compound operation whose right side is a zero-extended word, the register holding the const-0 high word is kept as a constant marked "lhi": it stays protected against word allocations, and a later store of 0 to memory does not reuse it (stock writes ZEROS).
- R6.12c3 `C166CC_FRZMEM` — a member of a frame struct (R3.6) at an offset has no `movb [r0+#d], ZEROS` or ALU `[r0+#d]` memory form: a zero store to it (the FOLDBZ shape) goes through a register, and a compound assignment (`f.b -= x`) reads, operates and writes back through a register.
- R6.12c4 `C166CC_LZHICALL` — LZHI (R10.19) looked up the cached zero high register of a long widening before the operand was evaluated, so a word call result zero-extended into a long (`l += f(x)` after `l = g(y)`) reused a high register that the call clobbers. When the operand contains a call, the high word is loaded with 0 again.
- R6.12c5 `C166CC_BFPTR` — a bit-field reached through a pointer (`p->w.f`) was read as its whole container word. It is now read from the container and extracted (shift and mask, as for a global bit-field).
- R6.12c6 `C166CC_BTERN` — a ternary that chooses between two bits, used as a condition (`c ? !b1: !b2`), was not supported. The chosen bit is moved to PSW.6 in each arm (`bmov`, or `bmovn` for a negated bit) and the condition is `jb` / `jnb PSW.6`.
- R6.12c7 `C166CC_LCMPRVK` — a signed order compare (`<`, `<=`, `>`, `>=`) of a long local register variable with a constant copies the register pair into a scratch pair, subtracts the constant with immediates and reads the flags with one signed jump: `mov r4, r6; mov r5, r7; sub r4, #0xFFFF; subc r5, #0; jmpr cc_SLE`.
- R6.12c8 `C166CC_TERNLNZ` — a word ternary whose condition is an order compare (`<`, `<=`, `>`, `>=`) of a long loads a constant arm as an immediate (`mov r4, #0xFFFF`, `mov r4, #0`), not from ONES/ZEROS.
- R5.30e `C166CC_MULARG` — MULARG (C166CC_MULARG): a `x * (2^a - 1)` product (R5.30) that is itself a call argument is built in its parameter register when that register is free, instead of a fresh scratch register.
- R5.30f `C166CC_DIVARG` — a word quotient `x / k` (or `x % k`) that is itself a call argument is formed in its parameter register when that register is free: the dividend's load (a member read through a pointer, which does not take a target register) is retargeted to the parameter register, then the divisor, `mov MDL`, `divu`, `mov rP, MDL` (`mov r12, [r9+#0x0A]; mov r4, #100; mov [0xFE0E], r12; divu r4; mov r12, [0xFE0E]`).
- R5.30g `C166CC_ALUARG` — extends R5.30f to a word `+ - & | ^` that is a call argument, directly or under a shift (a shift already passes its target register to its left operand): the left operand's load is retargeted to the parameter register and the operation is formed there (`mov r13, [r9+#0x0002]; add r13, [0x8C22]; shr r13, #1`, not `mov r4......; mov r13, r4`). The shape formed elsewhere and then moved to a parameter register (`shr rX, #n; mov r13, rX`) occurs 0 times.
- R5.10h `C166CC_PVSCALEC` — `pointer += variable` and `pointer -= variable` scale the variable by the element size, as PVSCALE does for `+` and `-` (ldr_pwm_capcom 089C2: `mov r4, r12; shl r4, #1; add r15, r4`).
- R5.10i `C166CC_ADDRPV` — `&x +/- c + v` is pointer arithmetic on the address of x: v is scaled by the size of x, the scaled v is computed first, then the folded address goes into the result register and is added (`mov r4, r12; shl r4, #1; mov r8, #0xFF1C; add r8, r4`, ldr_cap_measure 09D62).
- R5.21n `C166CC_ELEMADDRP` — `&p[i]` with p a near pointer value, including a member array reached through a pointer (`&s->m[i]`): the scaled index first, then a copy of the base register with the index added, then the member offset (`mov r4, r12; shr r4, #4; shl r4, #1; mov r5, r13; add r5, r4; add r5, #2`, ldr_pwm_capcom 089C2).
- R5.36 `C166CC_RHSPRE` — `*p op= v` with p a near pointer variable in memory and v a computed word expression: v is computed first, then p is loaded for the read-modify-write (`mov r4, #7; shl r4, r12; mov r5, [0xF92C]; mov r2, [r5]; or r2, r4`, ldr_pwm_capcom 089C2).
- R5.36b `C166CC_RHSCALL` — `*p op= f(...)` with p a near pointer register variable and f a call or intrinsic: the call's value is computed first, then `[p]` is read, combined and written (`mov r4, #0xFFF0; rol r4, r12; mov r5, [r15]; and r5, r4; mov [r15], r5` for `*ctl &= _rol(0xFFF0, ch)`, ldr_cap_measure 09D62).
- R5.36c `C166CC_RHSCALLM` — wrong-code fix: any other read-modify-write through memory (`p->m op= e`, `a[i] op= e`, word or byte) whose right side makes a real call computes the call first, then the address and the `[m]` read (`calls f; mov r5, r7; add r5, #m; mov r2, [r5]; add r2, r4; mov [r5], r2`).
- R5.36d `C166CC_RMWWIDEN` — wrong-code fix: a word read-modify-write of a direct memory variable whose right side is a byte left in a byte register (an indexed byte load, `w |= tab[i]` with `uint8 tab[]`) widens that register before the word operation (`movb rl4, [r5+#t]; movbz r4, rl4; or [m], r4`).

## R6 Conditions and branches

- R6.1 — Bit-returning functions, written as `return cond;`: - The cond jumps to F, then the code is `bset PSW.6`, `jmpr cc_UC` E, F: `bclr PSW.6`, E.
- R6.2 — Statement context (if, loops) uses plain jump-if-false and jump-if-true forms.
- R6.3 — Bit leaves in bit-return chains (; probes f1-f5, k5, m6):
- R6.4 — Compare leaves are `cmp(b)` followed by `jmpr cc`.
- R6.ARRCMP (correction, no toggle; cond.c) — an array named on the right of `==` / `!=` is its address (C: the array decays to a pointer to its first element) and is compared as an immediate (`cmp r7, #0x8C6A` for `p == bkb_40C6A`, 069 f_5CD9E 0x5CDB4, 0x5CDDA, 0x5CE1E and its 430037 twin with `#0x8BE6`). CMPRMEM used to take it as a memory operand (`cmp r7, [0x8C6A]`, the word stored there): wrong code.
- R6.5 — Peephole passes: - `jmpr cc,L1; jmpr cc_UC,L2; L1:` becomes `jmpr !cc,L2`.
- R6.6 — Jump threading: a jump to a label whose first instruction is `jmpr cc_UC M` goes straight to M.
- R6.7 — `jmpr cc_UC` to the function exit becomes `rets` (; demo g1).
- R6.8 — switch: a compare chain in ascending case value, `jmpr cc_EQ` to each case, then `jmpr cc_UC` to default or the end. Bodies appear in source order.
- R6.9 — A single-bit mask test in bit-return context is a bit jump: `jnb rX.n` or `jnb word.n` (1CAEE, probe k6). In if/loop context it stays `and` + `jmpr`.
- R6.10 — `for (...; i < C; i++)` on a word register variable merges the increment and test into `cmpi1 i, #C-1; jmpr cc`. A for loop whose first test is known true skips the initial jump.
- R6.2b — A MOV(B) into a register variable sets the flags used by an immediately following `== 0` / `!= 0` test.
- R6.1b — An out-of-range JB/JNB becomes the inverted bit jump over `jmpa cc_UC`. See the open questions for when the compiler relaxes.
- R6.10b — `cmpi1` / `cmpd1` loops are used only for R10-R15 variables.
- R6.12 — A compare whose right side is computed evaluates the right side first. A narrower left operand is promoted, so the compare is signed.
- R6.1c — Pessimistic relaxation. A branch keeps its short form (jmpr / jb / jnb) only if its target is in reach when every other branch between it and the target is counted in its long form (jmpa, or jnb/jb over jmpa).
- R6.6c — A conditional jump to a bare `rets` goes to the function's final `rets`.
- R6.8 — (revised) Switch compare chain: cases that have code first, in ascending value, then the cases that only leave the switch, in descending value.
- R6.8b — The dispatch jump of a switch to its end is not turned into `rets`; breaks/returns inside the cases still are.
- R6.9b — `!(word_global & 2^n)` in a condition is a bit jump on a register copy (`mov r4,[g]; jnb r4.n`). A plain `(g & 2^n)` (24396) and a computed byte keep and + jmpr.
- R6.10c — cmpi1/cmpd1 are not used for an unsigned relational loop test.
- R6.12b — R6.12 (computed right side first) applies only when the left side is an indirect access with no displacement. With `p[1] == p[2] - 1` the left is loaded first.
- R6.14 — `if (c) break;` jumps straight to the loop exit (63234).
- R6.15 — Jump-table switch: >=5 cases and span <= 2*cases becomes a table: optional sub of the minimum, cmp, jmp cc_UGT to default, movbz (byte), shl #1, add #table, mov r,[r], jmpi cc_UC,[r].
- R6.16 — A byte cast of a word `>>` in a condition is tested with `cmpb rl,#0`.
- R6.12c — A word compare with a call on the right side only evaluates the right side first.
- R6.17 — `goto` / labels are supported.
- R6.6d — The inner arm of a nested ternary keeps its jump to its own join label (`_K`). That jump is not threaded to the outer join.
- R6.12d — A memory scalar on the right of a compare is used as a memory operand even when a register holds its value.
- R6.4b `EMPTYTHEN` — `if (c); else S` keeps the jump to S plus `jmpr cc_UC _E`.
- R6.6e `BITTHR` **off** — bit-knowledge jump threading: OFF by default. It fits 32056 but contradicts 24620 and causes a peephole loop.
- R6.12d `RSTRUCT` — `*p == q->f`: the member read on the right is loaded first, then `cmp left, right`.
- R6.14b `RETJ` — In a function with nothing to restore, `if (c) return;` is a conditional jump to the final RETS (no inline RETS).
- R6.2b `ANDB` — A mask test written as a byte, `(uint8)(x & m)`, is ANDB on the loaded byte (short `#n` form below 8).
- R6.12e `BYTERFIRST` — a word compare of a computed left side (no calls) against a byte memory variable: the byte is extended into a register first (MOVBZ/MOVBS), then the left side is computed into the next register, and `cmp rLeft, rByte`.
- R6.8c `SWSRC` — switch cases that have code are compared in source order, single-value labels first, then labels shared by several values.
- R6.17 `BITCALL` — a bit-function call as a condition: the call, then `jb`/`jnb PSW.6`.
- R6.9c `NMIRAM` — no R6.9b bit jump for an IRAM word (0xF000-0xFCFF); it stays AND + JMPR.
- R6.18 `BITKNOWN` — BITKNOWN [2DA30, 5D66C, 2FCE4, 2FB22, 49AB0]: inside an R13 inline bit value only, a bit set or cleared by an earlier BSET/BCLR in straight-line code is a constant term.
- R6.18b `KBFIRST` — a known bit as the first operand of an inline value becomes `mov rX,#k; jmpr cc_NE,T`.
- R6.19 `C166CC_CMPRANGE` — CMPRANGE (C semantics) [5B858]: a byte compared with a constant outside the byte's value range (0x80 for sint8) is compared in int (MOVBS/MOVBZ + word CMP).
- R6.14b — (no toggle): `if (c) goto L;` jumps straight to L.
- R6.11c `C166CC_ZBIT` — ZBIT (C166CC_ZBIT): `bit = wordregvar != 0` (`== 0`) is CMP, then BMOVN (BMOV) bit, PSW.3.
- R6.8d `C166CC_SWSHR` — when several case values share one label, the compare sequence tests the cases that carry code in ascending order.
- R6.8e `C166CC_SWSHRGRP` — narrows R6.8d (SWSHR): when several case values share one label, the cases that carry code are compared group by group, the label groups in ascending order of their lowest value and the values inside one group in source order (R6.8d sorted every value).
- R6.1d `C166CC_DPPLONG` — in pessimistic relaxation, any branch whose span contains a `mov DPPn(0xFE00..0xFE06), rN` is emitted long (jmpa).
- R6.2c `C166CC_CMPFL` — CMPFL [27006]: after a cmp, the tracked flags state is cleared if it referred to the compared register (so a later test re-emits its cmpb).
- R6.2d `C166CC_STFL` — after `subb/addb rlN,#k; movb [m],rlN` the flags are not reused for a following zero test (the explicit `cmpb rl4,#0` appears).
- R6.12f `C166CC_CASTCMP` — a word register variable compared through a cast that changes its signedness is copied to a scratch register first (`mov r4,r9; cmp r4,#0x7F; jmpr cc_SLE`).
- R6.1d2 `C166CC_DPPNOP` — R6.1d (DPPLONG, branches across a DPP write are long) applies only when the write is followed by `nop` (`_nop`).
- R6.10d `C166CC_PRECMPD` — PRECMPD (C166 CMPD1/CMPI1: compare, then step; not): `--v op C` / `++v op C` (signed relational) on an R10-R15 word variable is `cmpd1 v,#C+1` / `cmpi1 v,#C-1` and a jump on op, the same mapping as R6.10. The same for a step of 2 written `(v -= 2) op C` / `(v += 2) op C`: `cmpd2 v,#C+2` / `cmpi2 v,#C-2` (; a step of 1 written `v -= 1` maps to cmpd1/cmpi1 too).
- R6.1f `C166CC_NOPLONG` — NOPLONG: a branch whose span contains the `nop` of a `_nop` intrinsic is long (jmpa, or the inverted bit jump over jmpa), whatever its estimated distance. The filler `nop` of an EXTP/EXTS range does not count.
- R6.10d' `C166CC_PRECMPDLO` — R6.10d (PRECMPD) applies to a signed word register variable in any register, not only R10-R15: loader routines 104 (`(len -= 2) >= 0` is `cmpd2 r8,#2`) and 106 (`--n >= 0` is `cmpd1 r7,#1`).
- R5.20f `C166CC_CPTRONE` — CPTRONE: a pointer that is given two different constant addresses does not hold one constant, so it is not an R5.20 constant pointer (no copy before `*p = v`). Loader routine 98: `can = CAN1; if (...) can = CAN2; can->csr = 0x41` is `mov [r9], r4`.
- R1.2x `C166CC_STPROT` — a byte computed from register variables, parameters and constants only (no memory read, no call) and stored to a fixed address protects its register, as a stored constant or memory value does.
- R5.16l `C166CC_MEMSETI` — `memset(d, c, n)` with a constant count is inline, the R5.16g STRUCTCPY loop with a byte value: the destination, the value (a byte register), then the count in r2 when free: `mov r2, #n; jmpr cc_UC, T; L: movb [rD], rlV; add rD, #1; T: cmpd1 r2, #0; jmpr cc_NE, L` (loader routine 98's ldr_can_ram_test, 0A156).
- R6.12j `C166CC_PCMPR2` — in a do-while test, a computed pointer on the right of a compare is formed in R2 when R2 is free (`mov r2, [0xF900]; add r2, #0x0100; cmp r8, r2`, ldr_can_ram_test 0A156).
- R5.21m `C166CC_MEMBIDX` — `x.m[i]` with a byte array member m, x a struct member reached through a pointer and i not constant: the register holds &x + i and the offset of m inside x is the displacement (`mov r5, r9; add r5, #0x20; add r5, r7; movb [r5+#7], rl4`, loader routine 99 at 0A2CE).
- R6.12k `C166CC_CPLRF` — a byte compare of a plain load (an indexed or dereferenced byte) with a complemented or negated table read evaluates the right side first and compares `cmpb rlLeft, rlRight` (ldr_can_obj_check, 0A3A2: the pattern is read and complemented, then the received byte is loaded).
- R1.5e `C166CC_NOLASTPAR2` — NOLASTPAR also covers a store to an element of a memory array at a constant index (a fixed address): a parameter at its last use in the value is copied to a scratch register first (`mov r4, r13; shl r4, #4; or r4, r12; movb [0xF703], rl4`, ldr_can_report 0A4AA).
- R3.4e `C166CC_PMOVFL` — the last prologue move of a word parameter into its saved register sets the flags, so an immediate test of that parameter needs no compare (`mov r6, r13; mov r7, r12; jmpr cc_EQ`, ldr_ssc_test 0A554).
- R6.1g `C166CC_PINCARG` — `*p++` as a word call argument is read straight into its argument register (`mov r12, [r8+]`, ldr_ssc_write 0A646).
- R3.4f `C166CC_DPINCUSE` — for promotion order, `*p++` as a call argument counts p once more (the access and the step): ldr_ssc_write keeps its buffer pointer in R8 and the address in R7, as ldr_ssc_read does.
- R5.35c `C166CC_TERNCALLRV` — `v = f(..) ? k1: k2` with two constant arms builds the value in a scratch register (R4) with immediates, then copies it to v (routine 102 in 430037, 0A3D4: `mov r4, #1 / mov r4, #0; mov r7, r4`).
- R6.12l `C166CC_MOVIFL` — a constant moved into a register variable sets the flags of that register, so a following test of the variable has no compare (`mov r7, #1; jmpr cc_EQ`, routine 102 in 430037).
- R6.12m `C166CC_PDCMP` — a byte or word compare whose right side is `*x`, x a near pointer read from a table element or a structure member (no call), loads the pointer into R2 or R3 (the first of the two that is free and is not the left operand's register) and compares through it: `mov r3, [r2+#tab]; cmpb rl5, [r3]` (C166 CMP(B) Rn, [Rwi] takes only R0-R3).
- R6.12n `C166CC_PDCMPL` — in a PDCMP compare (R6.12m) whose left operand is plain, needing no scratch register to address it (a frame variable, or a member read through a register pointer variable; a global on the left has no evidence and keeps R6.12m's order), the pointer is loaded first, then the left operand, then `cmp(b) rL, [rP]` (`mov r2, [r6+#0x0006]; movb rl4, [r7+#0x0164]; cmpb rl4, [r2]`). A left operand that needs the scratch registers (a table element, a call result) is still evaluated first, as in R6.12m.
- R6.12o `C166CC_PDALU` — R6.12m's operand form for a word `+ - & | ^` whose right side is `*x`, x a near pointer read from a table entry or a member (not a register variable), when the left side has been evaluated first: the pointer is loaded into R2 or R3 and the operation reads through it (`mov r3, [r5+#0x4B1E]; add r2, [r3]`, not `mov r4, [...]; mov r3, [r4]; add r2, r3`).
- R6.12p `C166CC_RETGTC` — corrects the register descriptor state for the redirected-target rules (R5.30f DIVARG, R5.30g ALUARG, and the R2/R3 retarget of R6.12m-o): when the last emitted load is rewritten to a different destination, the register it was first generated into is no longer written, so it keeps what it held before.
- R6.12m `C166CC_PREDECZ` — `--v == 0` / `--v != 0` with v a word register variable is `sub rV, #1` and a jump on the Z flag (ldr_wire_xfer 09AB6).
- R6.10e `C166CC_POSTCMPD` — the truth test of `v--` on a word register variable outside R6-R9 is `cmpd1 v,#0` with a jump on NE/EQ.
- R6.10f `C166CC_POSTCMPR` — `v-- op C` / `v++ op C` (signed relational) on a word register variable is `cmpd1 v,#C` / `cmpi1 v,#C`, then a jump on op: CMPD1/CMPI1 compare the old value, then step it.
- R6.11d `C166CC_ZBITM` — R6.11c ZBIT also applies to a direct word global: `bit = (g != 0)` is `mov r4,[g]`, then `bmovn bit,PSW.3`.
- R6.12g `C166CC_HUGERFIRST` — in `*p == p[k]`, with p a _huge pointer register variable and k a nonzero constant, the indexed side is read first (address pair r4/r5, EXTS, value into r2), then `*p` (EXTS on p's own pair), and the compare is `cmp *p, p[k]`.
- R6.12h `C166CC_FARCMP` — FARCMP [01502, 63400; the only far compares in 430069]: a far word on the right of a compare is `extp #p,#1; cmp r,[a]`.
- R6.12i `C166CC_CASTREG` — CASTREG; cmpb rl,rlT` in 430069]: a byte cast of a word memory variable on the right of a byte compare is loaded into a byte register.
- R6.12d' `C166CC_ALURMEM` — ALURMEM [21 memory-operand vs 2 register sites in 430069]: a variable just stored ('st') on the right of + - & | ^ is used as a memory operand.
- R6.1e `C166CC_UCLIM` — UCLIM (correction of R6.1c): a forward unconditional JMPR stays short only for E <= 242 (conditional JMPR keeps E <= 248).
- R6.1e2 `C166CC_UCLIM2` — UCLIM2 (correction of R6.1e): the forward unconditional JMPR limit is E <= 244, not 242. There is no case at 246, so 244..247 all fit and 244 is the highest proven.
- R6.1g `C166CC_BITLIM2` — BITLIM2 (correction of the R6.1c bit-jump limit): a forward JB/JNB keeps its short form up to E = 242, not 240. Backward bit jumps keep 240.
- R6.1h `C166CC_BITNEXT` — in the all-long estimate (R6.1c) a JB/JNB whose target is the next instruction (only labels between) counts 6 bytes (the inverted bit jump over a jmpr), not 8.
- R6.12h' `C166CC_TERNRF` — in a compare whose right side is a ?:, the ternary is computed first, then the left side, then `cmp rL, rR`.
- R6.12d2 `C166CC_CMPRST` — an exception to R6.12d. If the right side of a word compare is an ext-RAM word just stored from a register, with only straight-line code since that store, the compare uses the register.
- R6.12d2' `C166CC_CMPRST` — it applies only when the stored register was loaded straight from memory just before (a copy a = b). 21460 (a computed store) keeps `cmp r8, [0x8C5E]`.
- R6.12f `C166CC_BLRFIRST` — A byte register variable compared as a word against a computed right side computes the right side first, then extends the byte into a scratch register and compares (`movbz`).
- R6.12f2 `C166CC_MBRFIRST` — MBRFIRST [069 f_5E538 0x5E578; 069; 069; 069 0x2C7E0, 0x2C8BC]: the memory counterpart of R6.12f. A byte memory variable compared, as a word, with a computed right side (an operator, not a constant, no call) computes the right side first, then extends the byte into another register and compares it with the right side, signed (both promote to int): `movbz r5, [0x0A80]; shr r5, #1; add r5, #1; movbz r2, [0x8152]; cmp r2, r5; jmpr cc_SGE`.

## R7 Calls

- R7.1 — `calls seg:off` is used for every function in segments 9-F. - Arguments go in R12, R13, R14 (byte memory arguments as `movbz rN, [mem]`). - R1-R5 and R10-R15 are clobbered, and all descriptors are dropped after the call.
- R7.2 — Argument expressions are built directly in their argument register.
- R7.4 — Near (same-segment) helpers, named `n_XXXXX`, end in `ret` and are called with `calla cc_UC, addr`.
- R7.5 — Some hand-written helpers return their flag in a bit variable rather than in PSW.6.
- R7.3 — A byte result is tested with an explicit `cmpb rl4, #c`.
- R7.6 — Arguments that contain a call are evaluated first, last one first, and their registers are held. The others follow in order.
- R7.7 — With more than one call-containing argument, every one except the last evaluated is pushed (a long as lo then hi) and popped into its register (high word first) after the last call-containing argument is in place.
- R7.7b `C166CC_POPLATE` — the pops of R7.7 come after the call-free arguments are in place, not right after the last call-containing argument.
- R7.7c `C166CC_ARGSPILLW` — a byte value pushed under R7.7 for a word (or unprototyped) parameter is widened before the push, as an argument built in its register already is.
- R7.8 — A call result used as an argument is moved straight into its parameter register. A byte result under a widening cast is extended there (`movbz rW, rl4`).
- R7.2b — A word element argument (`p[k]`, `*p`) loads straight into its parameter register. R7.2c: the same holds for the leftmost element of `elem op const`.
- R7.9 `BYTEPAR` — An explicitly byte-cast byte argument `(uint8)v` is loaded as a byte, then extended. The uncast form stays `movbz rP, [mem]`. The cast is a source-shape choice.
- R7.8b `ARGWID` — A byte already in a register is extended straight into the argument register.
- R7.10 `CALLSAVE` — a compare whose two sides both call (no frame, no homes): the left value is pushed with `mov [-r0], rL` across the right side's call, then popped into a fresh scratch register for the CMP.
- R7.10b `C166CC_CALLSAVE2` — an arithmetic operator (+ - * & | ^) whose two sides both call: the left value is pushed across the right side's call and popped into a fresh scratch register, which takes the result (same shape as R7.10 for compares).
- R7.10b2 `C166CC_CS2RVT` — extends R7.10b: when the operation is the value of a register variable in R6-R15, the right side is computed into that register and the popped left value is added into it (`movbz r9,[0x81D3]; add r9,r4; mov r4,[r0+]; add r9,r4`).
- R7.10c `C166CC_CALLSAVEH` — correctness fix for R7.10/R7.10b in a function with a frame or homed parameters: these were left out, and the compare or operation then lost its left value to the right side's call (`calls f; calls g; cmp r4, r4`, wrong code). With a frame or homes the left value is now pushed the same way, and the frame and home offsets are shifted by 2 while it is on the stack (as for pushed call arguments), so a home read between push and pop uses `[r0+#d+2]`.
- R7.4b `C166CC_NCALLI` — NCALLI (design; 08040, 08302): `((void (*)(void))w)` with w a 16-bit integer value is `mov rX,w; calli cc_UC,[rX]`.
- R7.4d `C166CC_NCALLP` — the same for a near data pointer (`void *i_F800`, reusing the r4 of the truth test) and for a near array's address (`x_E000`: `mov r4,#0xE000; calli cc_UC,[r4]`).
- R7.10 `C166CC_ISRCALL` — ISRCALL (design; 08180): a function named in `#pragma c166cc isrcall <name>...` is an interrupt function.
- R7.4c `C166CC_CALLRB` — a near call from a function in 08000-09FFF to a lower n_ address less than 0xC0 bytes below the caller's start is `callr`.
- R7.2d `C166CC_ARGLD3` — R7.2b/c argument direct loads also cover `p->field`, and walk through `x >> const`: `mov r13,[r8+#4]; shr r13,#1`.
- R7.2d2 `C166CC_ARGLD3V` — extends R7.2d: the walk to the loaded argument also passes `<<` and `>>` with a variable count, so an indexed word shifted by a variable is loaded straight into the argument register (`mov r13,[r4+#0xE0EA]...; shr r13,r4`).
- R7.2e `C166CC_SHRBARG` — a call argument `byte >> const` is built in a scratch register and then moved; 430069 has no in-place movbz/shr argument (195 movbz/shl ones are built in place).
- R7.2f `C166CC_SHRBARGN` — SHRBARG does not apply to the arguments of a call through a near code address (NCALLI/NCALLA): `byte >> const` is built in the argument register (`movbz r12, [0xF604]; shr r12, #7; mov r4, #0xE1C0; calli cc_UC, [r4]`, loader routine 78).
- R7.9b `C166CC_BYTEPAR2` — R7.9 for the leftmost operand of `(uint8)v op const...` as an argument: the byte is loaded as a byte (MOVB rlT), then extended into the argument register, with the cast type's signedness.
- R7.4e `C166CC_NCALLA` — NCALLI with arguments also takes a near data pointer or a near array cast to a function (code built in RAM, such as the pin access code svc_make_sfr_access writes into a structure member): the arguments are loaded first, then the address goes to a register they do not use (`mov r12, #1; mov r4, #0xF90C; calli cc_UC, [r4]`, loader routine 32 at 088C8).

## R8 Constants

- R8.1 — Immediate spelling picks the encoding. #0-7 (byte/ALU) and #0-15 (mov) use the short form; larger byte values use #0xNN.
- R8.2 — A word 0 or -1 needed in a register for an indirect store or a ternary arm is read from memory: `mov rX, [ZEROS/ONES]`.
- R8.2b `C166CC_TERNB01` — a byte ternary with two constant arms loads both as immediates: `movb rl4, #1; jmpr cc_UC; movb rl4, #0; cmpb rl4, #0` (069 f_3F716 0x3F7E4, the `|| (uint8)(f > c ? 1: 0)` test; 069 f_5C4E4 0x5C6C8 and its 037 twin 0x4322A, a compare of two bytes). Words keep R8.2.
- R8.2c `C166CC_TERNBW` ( fix) — a byte ternary wanted in a word-only register (R8-R15, a call argument of a word parameter) widens each arm straight into that register: `movbz r13, [m]` / `movbz r13, rl4` (069 f_52E70 0x52EC4 and 0x52EE8, the same two sites in 037 f37_5283C).
- R8.2c1 `C166CC_TERNBWJ` — a byte ternary wanted in a word parameter register (R8.2c) whose arms are both byte arithmetic does not widen in each arm: the arms meet in one byte register and the argument is widened once after the join (`addb rl4, #0x80` / `jmpr cc_UC` / `addb rl4, #0x80` / `movbz r13, rl4`).
- R8.2e `C166CC_INDWIDEN` — a byte value stored through a word pointer (`p->w = (uint8)x`, `*p = b`) is widened first, as a store to a word variable is (assign_mem): in place, `movbz r4, rl4` (069 f_5AF3C 0x5B162 `shr r4,#4; movbz r4,rl4; mov [r9+#0x0126],r4`, 037 f37_41B12 0x41DEE).
- R8.2c `C166CC_TRAPI` — intrinsic `_trap(n)` (n a constant 0..0x7F, a statement) emits the software interrupt `trap #n`.
- R8.3 — Storing 0 or -1 through `[Rw]` with no displacement is `mov [Rw], [ZEROS/ONES]`.
- R8.3b — A 0 or -1 stored through `pointer + constant displacement` is loaded as an immediate. A computed index uses ZEROS/ONES.
- R8.5 — Address constants that the linker relocates use long-form immediates (`#0x%04X`) even when they are small.
- R8.2b — a word variable assigned both 0 and all-ones (a flag) takes those constants from ZEROS/ONES (38A9E; consistent with the ternary form in 4948C).
- R8.3c — A 0 stored through a computed index is `mov r4, #0`; only -1 uses ONES.
- R8.3d — A folded `((T *)&g)[c] = 0` takes an immediate.
- R8.5b — DESIGN CHOICE: `l_<HEX>` names a linker-defined absolute symbol whose value is HEX.
- R8.3e — ZEROS/ONES as the source of `[Rw]` stores only when Rw is R12-R15.
- R8.3f `FRZST` — `*q = 0` through a frame pointer loads the constant first.
- R8.3g `FOLDBZ` — A folded `((uint8 *)&g)[c] = 0` is a ZEROS store.
- R8.5c `FARK` — FARK (long.c): a long constant whose high word is 0x10-0xFF writes its low word as `#0x%04X`.
- R8.3h `ZOBIDX` — a word DPP2 (0x8000-0xBFFF) global array indexed by a byte, `= 0`: ZEROS form, no protection. XRAM x_E654 keeps `mov #0`.
- R8.5d `FARK2` — FARK2 (long.c): a long constant argument whose high word is 0x01-0x0F writes both words `#0x%04X`. Restricted to argument pairs (the broad form broke 63234/63050/63104).
- R8.2c `C166CC_RETZO` — a word function whose return statements include both 0 and -1 (a flag result) loads them with `mov r4, [ZEROS/ONES]`. Functions returning 0/1 or a -1 saturation value use immediates.
- R8.2d `C166CC_ZOB` — ZOB [41010, 3E316]: a byte variable assigned only the constants 0 and 0xFF (a byte flag) takes them with `movb rlX, [ZEROS/ONES]`.
- R8.3i `C166CC_CPZO` — a 0 or -1 stored through `p->m`, where p is a pointer local assigned only `&global` values, goes through `mov r4, [ZEROS/ONES]` and leaves no register protection, like a computed index.
- `C166CC_ZOWONLY` — **R8.2e ZOWONLY** — the R8.2b flag test is narrowed. A word variable counts as a 0/−1 flag only if it is assigned no other constant. The index `k = 0, 3, 6, 0xFFFF` takes immediates.
- `C166CC_ZOSAVED` — **R8.2f ZOSAVED** — a word flag in a saved register R6–R9 takes 0 as `mov rN, #0`. Only −1 comes from ONES, as in R8.3c.

## R9 Hand-written assembly

Functions that cannot be written in C are hand-written assembly, extracted locally by `make extract`:

- `src/ms43/asm/`: math and saturation helpers (`0x50002-0x51C5C`), run-time helpers (`rtlib_*.s`, `rtlib37.s`), interrupt handlers (`isr_bank_*.s`, one file per register bank), `crc16_far`, `cal_pages_to_ram`, `scale_centered_u8`, `immo_code_next`, `pwm_set_period_duty`.
- `src/ms43/boot/asm/*.asm`: boot assembly, in the linker's object language (see [src/ms43/boot/README.md](../src/ms43/boot/README.md)).

In the assembly files, code addresses inside a unit are written as labels, never as numbers, so each version gets its own addresses:

- `.swtab d_XXXXX` / `.dw LABEL, ...` / `.endswtab`: a jump table of labels of the unit. `d_XXXXX` is the table's 430069 address (mapped for 430037). The linker places it like a compiled switch table (`jumptables NAME`).
- `#LABEL`: the label's offset in its 64 KB segment, used by `jmpi cc_UC, [rN]`. The label may be in another unit of the same file.
- `calls NAME` / `jmps NAME`: a label of the file or a function by name (`f_XXXXX`), mapped for 430037.
- `extp #NAME, #n` (or `extpr`): the 16 KB page of a named object. In the next n instructions, `[NAME]` or `[rN+#NAME]` is the object's offset in that page; an immediate `#NAME` stays the near address.
- `[d_XXXXX]`, `[rN+#d_XXXXX]`, `#d_XXXXX`: the near address of a flash constant, mapped for 430037. The linker relocates it.
- RAM words use the names from the C units: address names (`[x_E46A]`, `[i_FB96]`, `[v_40876]`) or source names bound by a `/* 430069: 0x... */` comment. Bits are written `b_FD70_12`.
- The bit-word operand of `bfldl` / `bfldh` uses its RAM word name (`bfldh i_FDDE, #0x7A, #0x53`). Only bit-addressable RAM (`0xFD00-0xFDFF`) is allowed there.
- SFR/ESFR memory operands use names (`[T1]`, `[CC0]`). Short ESFR operands under EXTR stay numeric, with the name in a comment.
- An SFR address used as a value is written `#T1`, `#CC15`.
- A byte of a named word uses a constant offset: `[MDL+1]`, `[x_E46A+1]`.

A code address outside the unit stays numeric under `#if SW_VERSION`, with a comment giving the reason.

## R10 32-bit long

- Pairs are (R4,R5), (R10,R11), (R2,R3). The low word is in the lower register. Long return is R4:R5. A long argument takes two consecutive argument registers.
- Load/store is word by word, low word first. An immediate store uses ZEROS/ONES per word.
- `+ - & | ^` use ADD/ADDC, SUB/SUBC, AND, OR, XOR. Negate is `neg lo; addc hi, #0; neg hi`.
- A compare against a register variable is `cmp hi`, a strict jump, `cmp lo` unsigned. A compare against a scratch operand is `sub/subc`, then one condition code.
- `x >> 16` on memory loads the high word. A long used as a word uses its low word.
- Widening: unsigned is `mov hi, #0`. Signed (`mov hi, lo; ashr hi, #15`) is unverified.
- R10.10 — `*(long *)p = v`: the value is evaluated first.
- A constant pair already in registers is reused.
- R10.8 — A call through a far code pointer loads the pointer into R4:R5 and calls `0x0B:0xFBAE` (push r5, push r4, rets).
- R10.11 — A long constant without a ZEROS/ONES word is loaded as a pair and both words stored; a frame long is always stored from a pair (63234, 63104).
- R10.12 — Long register variable op= x: x as a pair (a word is zero-extended into a fresh pair), then add/addc etc.
- R10.15 — A long read through a near pointer is `mov lo, [rP+#d]; mov hi, [rP+#d+2]`. Storing it to a memory long protects both registers.
- R10.16 — `(long)a * b` with 16-bit a, b is one MUL/MULU; the product is in MDH:MDL.
- R10.16b — The high word of a 16x16 product is used straight from MDH.
- R10.16c — A 16x16 product stored to a memory long: low word straight from MDL, then the MDL read-back (into r4; R10.16f for other pairs), then the high word.
- R10.16e `C166CC_LMDPROT` — after the R10.16c store of a long product, the MDL read-back R4 and the high word R5 stay protected against word allocations up to a label or a call; a byte allocation may take them (as for MDLWORD).
- R10.16f `C166CC_MDLRB` — the R10.16c MDL read-back goes to the low register of the product pair, whichever it is (R10.16c had it for R4 only).
- R10.16g `C166CC_LPRODRUN` — a run of long product statements (`m1 = (uint32)b1 * k; m2 = (uint32)b2 * k;`, each stored from MDL, the next one starting at once): (1) a long call result stored from R4:R5 just before the first product keeps R4:R5 described, so the product is built in R2:R3 with the factor in R1.
- R10.17 — long / word: divisor to a register, MDH/MDL loaded from the dividend words (high first), DIVL/DIVLU, quotient from MDL (remainder from MDH).
- R10.18 — A long +,-,&,|,^ used as a 16-bit value loads both pairs but applies only the low-word instruction.
- R10.17 `LTRUNC` — an uncast word = (long expression) >> n is evaluated as a pair. For an unsigned mul16 >> 16 the MDL load is dropped (`mov rL,rH; mov rH,[MDH]`), and the low-word store leaves an 'st' descriptor.
- R10.8b — (not a toggle): a call through a computed far code pointer (`a[i].fn`) goes through the R10.8 helper call like a global fc_ pointer.
- R10.8c `LIDXMV` — LIDXMV (long.c): for that call, an index already in R4/R5 is moved to R10 before the pair is loaded into R4/R5. Why R10 rather than R2 is not explained; only the one case is known.
- R10.18 `LDIV` — LDIV (long.c): unsigned long / long: dividend R4/R5, divisor R10/R11, `calls 0x0B:0xFC48` (the 430069 runtime helper). In lmul16, want=10 builds the product in R10.
- R10.19 `LZHI` — LZHI (long.c): a constant-index global array element loads straight into the wanted pair's low register; a cleared high word is cached as const 0 and reused.
- R10.20 `LPCOPY` — LPCOPY (long.c): a long parameter still in R12/R13 that is stored to memory goes through `mov r4,r12; mov r5,r13`.
- R10.8b — (not a toggle, extended): call calls a computed function pointer when the callee is not an ID; has_calls handles that too.
- R10.21 `ZXLATE` — an unsigned word computed by an indexed read (non-constant subscript) or by an operator, then widened to long, is evaluated first into its own scratch register R.
- R10.22 `LCMPZ` — a long register variable compared unsigned against a constant whose high word is 0: `cmp hi,#0; jmpr cc_NE` (hi < 0 cannot happen, hi > 0 is hi != 0), then `cmp lo,#c; jmpr cc_xx`.
- R10.22b `C166CC_LCMPZSK` — LCMPZ's high-word `jmpr cc_NE` goes to the low compare's jump for `>` / `>=` as well (`cmp hi, #0; jmpr cc_NE, skip; cmp lo, #c; skip: jmpr cc_UGT, target`), as already for `<` / `<=`.
- R10.23 `LTRCP` — the low word of a long register variable used as a 16-bit value with no wanted register (a store to memory) is copied to a scratch register first (`mov r4,r7; mov [m],r4`).
- R10.16d `LMULARG` — `(uint32)f(...) * k` built into an argument pair moves the call result to the argument register first and multiplies there (`mov r12,r4; mov r4,#k; mulu r12,r4; mov r13,MDH; mov r12,MDL`).
- R10.24 `LSHRN` — LSHRN (long.c, `LSHRN`): long >> n for 1 <= n <= 15: `mov r2,hi; shr lo,#n; ashr/shr hi,#n; shl r2,#16-n; or lo,r2`. Right shifts only.
- R10.25 `LRVX` — LRVX (long.c, `LRVX`): `(long)regvar + byteglobal`: the byte is sign-/zero-extended into a pair first (R4/R5), then the register variable into the next pair (R10/R11), and the add goes into the regvar's pair.
- `C166CC_LINCM` — **R10.26 LINCM** — `++` on a global long in memory emits `sub [m],ONES; subc [m+2],ONES`.
- `C166CC_LSTPROT` — **R10.27 LSTPROT** — replaces the interim HUGEST.
- `C166CC_LASGV` — **R10.28 LASGV** — a long `=` used as an expression (in a chain, or an assignment in a condition) evaluates to lpair(rhs), stores lo then hi, and yields the pair.
- R10.15b `C166CC_FARLRD` — a long read through a far pointer whose page is in a register. `*p` is `extp rP,#2; mov hi,[r+#2]; mov lo,[r]`. Indexed `p[k]` is `extp rP,#3`, low word, high word, then `nop`.
- R10.29 `C166CC_LDEST` — when a long register variable (or _huge pointer) is assigned g +/- constant, with g a memory long or far pointer, it is loaded and adjusted in its own pair: `extp #0,#2; mov r8,[g]; mov r9,[g+2]; add r8,#24; addc r9,#0`.
- R10.30 `C166CC_LZOR` — LZOR [; 430069 has no `sub lo,#0; subc hi,#0` zero test]: a long ==/!= 0 test copies the low word into a scratch register and ORs in the high word (`mov rT,lo; or rT,hi; jmpr`).
- R10.18b `C166CC_LTRUNCM` — a long difference whose right operand is a direct near-memory long, used as 16 bits, is computed as the full sub/subc on memory (LTRUNC_OP skipped).
- R10.21b `C166CC_SXLATE` — SXLATE [21A02, 21B90, 21BA2, 21DD8, 21F68, 5CF48, 5CF56, 21A0E, 21B82]: the signed analogue of ZXLATE.
- R10.31 `C166CC_LCPIND` — `p->l += / -= y` on a long element through a pointer: rhs as a long pair first (cast to uint32 if narrower), then the address in scratch (`mov rA,rP; add rA,#d`), the element into r10:r11, add/addc (sub/subc), store low word first.
- R10.21e `C166CC_LWSIGN` — a word operand of a long expression written as a word-to-word cast that changes the sign keeps that cast when it is widened: `(sint32)a + (sint16)(u - 0x8000)` sign-extends the second term (`mov r3, r2; ashr r3, #15`) and `(uint16)(s - 5)` zero-extends.
- R10.21f `C166CC_LREGSH` — `v >>= k` / `v <<= k` on a long register variable shifted only the low word.
- R10.21g `C166CC_LCSH` — a long compound shift (`x >>= k`, `x <<= k`) through a pointer or an array shifted only the low word, and on a long in memory it did not compile ("unsupported compound assignment").
- R10.21c `C166CC_LARGIND` — LARGIND (long.c): a word read through a pointer (`*p`, `p[k]`, `p->w`), widened to a long call argument, is loaded straight into the argument's low register.
- R10.29 `C166CC_LMULH` — / R10.18b LMULH (long.c): long `*` and signed long `/` put the left operand in r4/r5 and the right in r10/r11, skipping `mov r11` when r11 already holds the same constant.
- R10.32 `C166CC_LCMPR` — LCMPR (R6.12b for longs) [4A3F4: 4A4DA, 4A57A, 4A594 right side first; 4A632, 4A650 left side first; word rule R6.12b 62B90, 3DD3C]: a long compare whose left side is an indirect read with no displacement (`*p`, `p[0]`) and whose right side is computed (a binary operator or `~`) evaluates the right side first (R4:R5), then the left side (R10:R11), then `sub/subc left, right`.
- R10.LCMPCALL `C166CC_LCMPCALL` — a 32-bit compare whose right side contains a call (and whose left side does not) evaluates the right side first; the result stays in r4/r5, the left side is loaded into the next free pair, then `sub lo, r4; subc hi, r5` and the jump.
- R10.33 `C166CC_PMRF` — PMRF [069 f_46E16; 069 f_34C8C 0x3585E]: a long or _huge pointer compare whose right side is a member read through a pointer variable (`p->f`, lowered to `((T *)p)[k]`, or `*p`), whose left side is not a memory read (a register variable, a cast or an operator) and where neither side calls, loads the right side first (R4:R5), then the left (a register variable is copied into the next pair, a computed left is built there), then `sub/subc left, right`: `mov r4, [r9]; mov r5, [r9+#2]; mov r10, r12; mov r11, r13; sub r10, r4; subc r11, r5` and `mov r4, [r7]; mov r5, [r7+#2]; mov r10, [0xE2A6]; mov r11, #0; sub r10, r4; subc r11, r5`.

## R11 Far and huge pointers

- A far pointer is a 32-bit value. Dereferencing it is `extp rPage, #1` then the access.
- A near array converted to far is `mov lo, #addr; mov hi, #0x0000`.
- Far objects with a fixed address (names fv_/fc_) use `extp #page, #1`.
- R11.4 — `_huge` pointers (our spelling: `huge_<type> *`) are 24-bit linear pairs. A dereference is `exts rHi, #1` then the access through rLo; no page conversion (63050, 63104).
- R11.4b — A huge register pointer ++ is `add lo, #step; addc hi, #0` (63104).
- R11.4c — A huge pointer relation copies the pointer pair to fresh registers, loads the other side as a pair, then `sub/subc` and an unsigned jump (63104).
- `C166CC_HUGEMEM` — **R11.4d HUGEMEM** — extends R11.4c (63104).
- `C166CC_HUGEADR` — **R11.4f HUGEADR** (long.c, R8.5 address-cast branch) — `(huge T *)&g` is loaded as the relocatable linear address of g.
- `C166CC_HUGEDISP` — **R11.4g HUGEDISP** (expr.c far_addr + long.c binop) — `p[n]` / `*(p + n)` through a `_huge` pointer forms the 24-bit sum first (copy the pair, `add #2n` / `addc #0`, EXTS on the sum).
- R11.5 `C166CC_NEARFAR` — a near DPP0-2 address (addr < 0xC000) cast to a far pointer and stored to a far pointer variable: offset half `mov rQ,#addr; mov rR,rQ; and rR,#0x3FFF; mov [v],rR`, then the page half with fresh registers `mov rQ',#addr; mov rR',rQ'; shr rR',#14; shl rR',#1; mov rR',[rR'+#0xFE00] (the DPPn register); mov [v+2],rR'`.
- R11.6 `C166CC_FARIDX` — FARIDX [5844A x2, 6126A, boot 007D6/00848/01264/0127C/01294/012CA]: an indexed access to a fixed-address far array (fc_/fv_/fl_) is `extp #page, #2` over the access and a `nop`.
- R11.3b `C166CC_INTFAR` — a 16-bit non-address value cast to a far pointer is split into page and offset: `mov q0,r; mov q1,q0; shr q1,#14; and q0,#0x3FFF`.
- R11.4h `C166CC_HUGEPAIR` — for p[j] after p[k], with p a huge pointer global, the pair is kept as #hlo/#hhi 'st' descriptors and stepped in place. Widen avoids the pair.
- R11.4i `C166CC_FARHUGE` — a cast from a `_far` pointer (page:offset) to a `_huge` pointer (24-bit linear) converts the pair: copy it to a fresh pair, `shl hi', #14; or lo', hi'` for the linear low word and `shr hi', #2` for the high word, then move it to the wanted pair.
- R11.6b `C166CC_FARWD` — FARWD [49DE8, 49E7E (compiled, outside the list), 4A3F4 x10]: a _far word or byte access through a register pointer with a displacement (`[rOff+#d]`) is `extp rPage, #2` over the access plus a NOP, the same form as R11.6 FARIDX.
- R11.2b `C166CC_FARVIEW` — FARVIEW (C semantics, design): a cast between _far pointer types keeps the page:offset pair, so `((const far_uint32 *)p)[k]` with p a far register variable addresses through p's own pair (no copy to R4/R5).
- R11.3c `C166CC_FARDEST` — a _far pointer register variable assigned a cast computed linear long (`p = (const far_uint16 *)(base + (i << 10))`) builds the sum in its own pair (R8:R9) and does the page/offset split (R11.3) there, as R10.29 LDEST does for long register variables.

## R12 Structures

- R12 — Structs (my own design, `src/c166cc/struct.c`): structs are turned into pointer and array forms before code generation.
- R12.4 `SACONST` — SACONST (struct.c): `a[c].f` with a constant index on a global struct array is a plain variable at addr + c*sizeof + off.
- R12.4a (correction, no toggle) — the object an indexed member path stands for (SACONST `a[c].f`, the `a[i].f` element array, MEMDECAY, BSTRIDE) is named by the whole member path below the element, so `a[0].x.b.hi` and `a[0].y.b.hi` (x, y of one union type) are two objects; they used to share the first one's address.
- R12.4b `C166CC_MEMCIDX` — MEMCIDX (struct.c, C166CC_MEMCIDX): `s.arr[c]`, an array member of a global structure with a constant index, is a plain variable at s + off + c * sizeof(element), like R12.4.
- R12.5 `BSTRIDE` — BSTRIDE (struct.c): `a[i].f` on a global struct array whose size is not a multiple of the member size (a far code pointer at +18 in a 22-byte record) is indexed in bytes: `mov rT,#size; mulu rT,rI; mov rT,[MDL]`, then `[rT+#a+off]`.
- R12.5b `BSTRIDE2` — a word member of a structure array whose size in words is odd and not 2^a-1 (22 bytes) is indexed in bytes: `i * 22` by MULU (index first, constant second), then `[Ri+#a+off]`.
- R12.6 `C166CC_BITFLD` — bit-fields are allowed in structures, packed LSB-first into 16-bit units.
- R12.6b `C166CC_BFWRITE` — BFWRITE (struct.c, `C166CC_BFWRITE`): a store to a bit-field of a global structure is `c &= ~(m << pos); c |= (v & m) << pos` on the container word (two statements).
- R12.6c `C166CC_BFBIT` — `g.f = b`, f a one-bit field of a global structure and b a bit variable, is one read-modify-write of the container: the bit is formed first, shifted to the field, then the container is read into the next register, the field cleared, the bit or-ed in and the container stored (`mov r4, #0; bmov r4.0, b; and r4, #1; shl r4, #pos; mov r5, [c]; and r5, #~(1<<pos); or r5, r4; mov [c], r5`).
- R12.6d `C166CC_BFBIT2` — a BFBIT write that directly follows another BFBIT write (no instruction or label between) reads its container into the next free register after the one that still holds the previous write's result: R2 instead of R5 (`... mov [c], r5; mov r4, #0; bmov r4.0, b2; and r4, #1; shl r4, #p2; mov r2, [c]; and r2, #~m2; or r2, r4; mov [c], r2`).
- R12.6e `C166CC_BFZERO` — `g.f = 0`, f a bit-field of a global structure, is only the clear of the field: `mov rT, #~(m << pos); and [c], rT`. The `c |= 0` half of R12.6b is a no-op and is not emitted, and the mask is loaded for each write (not taken from a register that still holds it).
- R12.7 `C166CC_MEMDECAY` — MEMDECAY (C semantics: an array member decays to its address): `a[i].d`, an array member of a structure-array element used as a value, is its address, the member column a.d + i*sizeof.
- R12.8 `C166CC_IDXBMEM` — an array element whose index is a byte variable in memory (`p->a[i_FB6B]`, a member array of a struct reached through a pointer) widens the index into a register first (`movbz r5, [0xFB6B]; add r4, r5`, as stock f_34C8C 0x35A40 / 0x35A58 / 0x35A64).
- R12.4 — `union` declares a type whose members all start at offset 0; its size is that of the largest member. Bit-field members are not supported in a union.

## R13 Inline functions

- R13 — `inline` functions with a single return are expanded at their uses.
- R13d `R13M` — An inline bit function `(x & mask) != 0` uses AND, then `bmovn PSW.6, PSW.3`.
- R13e `INLCOND` — An inline bit function `x != 0` used directly as a condition builds PSW.6 (Z-flag form) and tests it with JB/JNB PSW.6.
- R13f `C166CC_NOTINL` — NOTINL [; 17 sites in 430069, 3 more, 52DBC, 564A4, which lie outside the 639-function list (inside 52088, 52D08 and 5640E; 52088 and 52D08 match since, 5640E is not attempted)]: `b = !f(x)`, with f an R13c inline `x != 0`, builds the Z-flag value in PSW.6 (`bmovn PSW.6, PSW.3`) and copies it with BMOVN.
- R13g `C166CC_INLCOND2` — INLCOND2 (C166CC_INLCOND2): an R13c inline `x != 0` used as an operand of && / || inside another inline bit function puts its Z-flag value in PSW.6 (`bmovn PSW.6, PSW.3`), then `jnb PSW.6, F` (edge form, even as the last operand of the R13 value).
- R13g `C166CC_BITDISC` — a bit expression statement (value discarded, a volatile bit read): a bare bit is `bmov PSW.6, bit`; `a || b;` / `a && b;` jump over the right side on the left condition.
- R13h `C166CC_INLCALL` ( fix) — a function whose only calls are inline functions keeps its register parameters in their argument registers: an inline is expanded in place and clobbers nothing.
- R13i `C166CC_LSTMEM` — a long stored into a long member at offset 0 of a frame struct or union (`union { uint32 l; struct { uint16 ofs, seg; } w; } u; u.l = K;`) is written to its frame words (`mov [r0], r4; mov [r0+#0x0002], r5`).
- R13k `C166CC_LHUGE` — a long stored through a `_huge` pointer (`huge_uint32 *p; *p = v;`) is `exts r13, #2; mov [r12], r14; mov [r12+#0x0002], r15`: one EXTS covers both word stores.
- R13j `C166CC_LOCARR` — a local array (`uint16 b[4];` in a function) is a frame variable (its bytes, rounded up to a word, in the `sub r0, #n` frame) and a variable index adds the frame pointer (`shl r5, #1; add r5, r0; mov [r5], r4`).

## R14 Intrinsics

- R14 — Intrinsics `_atomic(n)` -> `atomic #n` and `_nop` -> `nop`.
- `C166CC_NOPKILL` — **R14b NOPKILL** — `_nop` clears the register-content cache.
- R14c — `_srvwdt` (c166cc intrinsic chain): emits `srvwdt`. Documented TASKING intrinsic.
- R14d — `_pof(p)` / `_pag(p)` (documented TASKING intrinsics; not, no toggle): the pointer value goes to its own register Q, is copied to the result register R and converted there (manual: `MOV R13,R4; AND R13,#03FFFh`).
- R14d' `C166CC_POFRV` — with a register-variable result, Q is the first free of R2, R3, R1, R4, R5 (the R1.3b order) rather than R4 (5EB5E `mov r2,r15; mov r9,r2; and r9,#0x3FFF`).
- R14e — `_srst` (documented intrinsic; C166 SRST software reset; not, no toggle, like R14c `_srvwdt`): 61192.
- R14f — `_rol(x, n)` / `_ror(x, n)` (documented TASKING C166 intrinsics: 16-bit rotate): x is evaluated into the result register (the register variable it is assigned to, when it can), then `rol`/`ror` by the constant or a register count. Loader routine 112 swaps big-endian request words with `_ror(w, 8)`.
- R14g — `_mkhp(sof, seg)` (documented TASKING intrinsic: a `_huge` pointer from a segment offset and a segment number): assigned to a pointer register variable, the offset is built in its low register as a word assignment to a register variable, the segment is evaluated in a scratch register and copied to the high one (`mov r13, [r15+]; ror r13, #8; movbz r4, [0xF603]; mov r14, r4`, 0A9D4). `_sof(p)` / `_seg(p)` (documented intrinsics) of a `_huge` pointer register variable read its low / high register.

## R15 Interrupt functions

- R15.1 `C166CC_ISRFRAME` — ISRFRAME (design from 430069; 7 boot ISRs 08020/08040/08074/080C8/080D4/080DE/080E8 end in BFLDH PSW + RETI): `#pragma c166cc isr <bank>|nobank|off`, `isrdpp on`, `isrmd on`.
- R15.2 `isrpsw` on|off (per-unit pragma, default **on**) — the boot ISRs restore the interrupt level in PSW on exit (`bfldh PSW, #0xF0, #0xF0` before `reti`, R15.1).

## Other generator fixes

- A byte memory operand of a word compare is extended into a register first.
- Long-array indexing scales by 4.
- Struct self and forward references are allowed (placeholders in the struct parser).
- The peephole stops with an error after 5000 iterations.
- `++` / `--` of a long register variable carries into the high word (`addc` / `subc`).
- A function that returns a long from more than one place releases the return pair after each return.
- A computed element address used for a long read is marked as a temporary (`Op.tmpaddr`), so it may be stepped in place.
- `C166CC_BYTEWID` — correctness fix: a byte value loaded into the low half of a word register variable's own register is extended in place (`movbz`/`movbs`).
- `C166CC_TERNFREE` — the arm registers of a `?:` built into a register variable are released.
- `C166CC_VOLPTRQ` — `T *volatile p` makes the pointer object itself volatile, so each use reads it from memory (`ldr_area.pwm.ctl`, read again by ldr_hook after the reply).

## Boot sector code generation

The boot sector (`src/ms43/boot`, `0x00000-0x0FFFF`) uses a different code-generation mode from the program. `src/ms43/boot/boot.h` turns that mode on for every boot unit with per-unit pragmas (`#pragma c166cc NAME on`). Program units do not set them, unless noted. Each option and rule has a `C166CC_*` switch, on by default.

Per-unit options (boot units only):

- `iramld` (with `C166CC_IRAMLD`) — a loaded internal-RAM variable keeps its register against the load of another internal-RAM variable; a variable read only for one zero test is not held.
- `nozob` — the zero/ones constant registers (ZOB, the `movb rl7,[0xFF1E]` set-up) are not used.
- `nofark2` — the far-constant pair rule FARK2 (R10) is off.
- `srstlong` (with `C166CC_SRSTLONG`) — at `_srst`, the last unresolved forward conditional branch is long (`jmpa`).
- `hugeld` (with `C166CC_HUGELD`) — a byte read through `exts` uses a register other than the previous such read.
- `nouclim` — branch relaxation (R6) uses the common limit for forward `jmpr cc_UC` too (the program's UCLIM limit is off).
- `icall <addr>` — a call through a far function pointer uses the helper at `<addr>` (the boot sector's own, at 0x03040) instead of the program's.
- `lhomereg` (with `C166CC_LHOMEREG`) — a long parameter homed in its two registers is read from them while both are unchanged (as R3.5 does for words).
- `cachepref` (`C166CC_CACHEPREF`) — a word temporary passes over a register that still holds a known value (a variable or a constant) while an empty one is free.
- `bytekeep` (`C166CC_BYTEKEEP`) — a byte temporary passes over a register that still holds a non-volatile byte variable loaded from memory (RAM, or a constant in ROM) while an empty one is free: `movb rl4, [0x802D]; mov r9, r4; movb rl5, [0x8043]; cplb rl5; cmpb rl5, [0x802D]`, the switch selector `mov r5, r9` after `a = i_FB58`, and `movb rl5, [0x8030]...; movb rl3, [0x802E]` after `a = c_712F9`.
- `copykeep` (`C166CC_COPYKEEP`) — models stock keeping byte scratch registers live across a run of byte copies into a frame local and the switch that follows it.
- `zerokeep` (`C166CC_ZEROKEEP`) — a byte constant 0 is taken from a scratch register that an earlier `mov rX, #0` or `movb rlX, #0` in the same basic block set to 0 and that no later instruction wrote, even when the register's cache entry no longer says so.
- `nofark` — the far-constant rule FARK (an immediate with a page above 0x0F loaded by halves) is off.
- `leqlo` (with `C166CC_LEQLO`) — a register-pair long compared for equality or inequality tests its low word first.
- `lcmpne` (`C166CC_LCMPNE`) — an unsigned order compare of a long with a constant compares the high words, tests the low words only when the high words are equal, and one conditional jump reads the flags of whichever compare ran last.
- `lstdirect` (`C166CC_LSTDIRECT`) — a long stored through a register pointer variable is written through it, high word first.
- `lcallst` (`C166CC_LCALLST`) — a long call result stored to a memory variable stays known in its registers, which keep it against other temporaries, and a later read of the variable as a pair copies it from them (`mov [0xE7CE], r4; mov [0xE7D0], r5...; mov r12, r4; mov r13, r5`, loader_block_117 0ACE0).
- `hadrk` (`C166CC_HADRK`) — a huge pointer register variable set to a constant address loads its segment word as a 16-bit immediate (an address, as HADRDEST does for an array).
- `hugekrf` (`C166CC_HUGEKRF`) — a word compare of a variable with a read through a constant huge pointer (`v == *(huge T *)K`) loads the address into a register pair (offset short if it fits, segment as a 16-bit immediate), reads the word through it (`exts`), keeps the pair in use while the variable is evaluated, then compares (checksum_region 0203E).

Rules found in the boot code. They apply to every unit:

- `C166CC_FNDIST` — a function declared or defined `_near` / `_far` keeps that call distance (calla / calls) and return.
- `C166CC_FARCIDX` — a constant-index element of a paged (`fl_`, far) array is read under EXTP and keeps the page.
- `C166CC_ELEMADDR` — `&arr[i]` of a near byte array with a variable index, and `(uint32)&arr[k]`, are computed as base plus index.
- `C166CC_ELEMADDRW` — extends `ELEMADDR` (`&arr[i]` of a near array) to element size > 1 (scaling `i` by `sizeof(arr[0])` first, as `ELEMADDRP` does) and targets `want` when free (`mov r4, r9; shl r4, #3; add r4, r9; shl r4, #2; mov r13, #0xF900; add r13, r4`, 069 `loader_block_79` 0x09B7C / 037 0x09A84).
- `C166CC_LDESTCALL` — a register-pair variable assigned a call result plus or minus a constant is computed in the pair.
- `C166CC_CMPZMEMB` — struct-member uses count toward the single-use test of the zero-compare rule.
- `C166CC_LCMPCLOB` — a 32-bit compare by `sub`/`subc` drops the cached values of the registers it overwrote.
- `C166CC_NEARADR` — the high word of the address of a near RAM object is a literal 0 (or the register that already holds 0).
- `C166CC_VOLREAD` — `(void)v;` of a volatile is a read into `ONES`.
- `C166CC_VOLREADB` — `(void)v;` of a volatile byte in memory is a load into a free scratch byte register (`movb rl4, [0x80B3]`, 069 f_53A3A 0x53B00, before the check of its mirror).
- `C166CC_FARALU` — a far scalar on the right of `+`/`-` of its width is an EXTP memory operand.
- `C166CC_FARCMPB` — the far-memory compare operand (FARCMP) applies to bytes too.
- `C166CC_DIVFIRSTB` — DIVFIRST extends to an unsigned byte dividend.
- `C166CC_DIVFIRSTR` — DIVFIRST also covers a dividend that is a word register variable (R6-R15) or one shifted left by a constant: the divisor (a constant, a byte in memory or a call) is evaluated first, then the dividend is copied (and shifted) into its own register: `mov r4, #6; mov r5, r8; mov MDL, r5; divu r4` and `calls...; movbz r4, rl4; mov r9, r8; shl r9, #7; mov MDL, r9; divu r4`.
- `C166CC_LCMPRF` — a 32-bit compare whose right side is an element read with a variable index or under a data page loads the right side first, then the left, then subtracts.
- `C166CC_INCCMPR` — a pre-increment or pre-decrement compared with a structure member loads the member into a register.
- `C166CC_LPROMO` — a long register parameter promoted to a saved register pair is moved there word by word.
- `C166CC_LDECM` — `--` of a long in memory adds `ONES` to both words, as LINCM's `++` subtracts them.
- `C166CC_HUGEPINC` — `*p++` of a huge pointer held in memory or the frame reads through `exts`, steps the pair in registers and stores it back.
- `C166CC_LANDLO` — a long ANDed with a mask that has no high bits is tested in its low word only.
- `C166CC_LMEMOP` — a long in near memory combined with a value (`+=`, `|=`...) takes the value in a pair and updates the two memory words with the low and the high operation.
- `C166CC_HADRDEST` — a huge pointer register variable set to a near array is loaded with the array's offset and segment directly.
- `C166CC_HUGELDC` — the HUGELD register alternation ends at a loop's backward jump.
- `C166CC_FNADDR` — a function designator used as a value (`(uint16)f`, `(uint32)f`, `p = f`) is its address, an immediate.
- `C166CC_ANDBREG` — in `_near` functions, a register variable (byte or word) masked with a constant in a test is ANDed into a temporary that is loaded with the constant first.
- `C166CC_ANDBYTE` — an operand of `&&` that tests a single bit of an internal-RAM byte variable is tested as a byte.
- `C166CC_POSTINCHB` — `v++` / `v--` of a byte variable in R8-R15 (no byte halves) copies the word and steps it as a word.
- `C166CC_DEREFRF` — a byte compare of `*p` (or `p[0]`) with `q[k]` (k a non-zero constant or a variable, p and q register pointers) reads `q[k]` first.
- `C166CC_LREGNARROW` — a byte or word register variable in a 32-bit expression is widened (a byte in R8-R15 through a byte register), not read as a register pair; it counts as not simple for operand order.
- `C166CC_HUGELDB` — a conditional jump between two `exts` byte reads ends the HUGELD register alternation.
- `C166CC_BYTE8MOV` — a byte register variable in R8-R15 set from another one is a word `mov`.
- `C166CC_SRSTALL` — with `srstlong`, every open forward conditional jump at `_srst` is long, not only the last conditional jump.
- `C166CC_LDESTREG` — the sum or difference of two long register variables assigned to a third is computed in the third variable's pair.
- `C166CC_LSHLN` — a long shifted left by a constant 1-15: by 1 the pair is added to itself (`add r4, r4; addc r5, r5`, ldr_ram_cell_a 09432).
- `C166CC_LSHLTMP` — narrows LSHLN: when the shifted pair is not R4/R5 (an argument pair R12/R13 or R14/R15), the carry goes through the first free scratch word register instead of R2 (R4, R5 when R4 is busy).
- `C166CC_CACHARG` — a word memory variable held in a scratch register (the value just stored) and built into an argument register with a constant operand is copied there first, then the op runs in the argument register (`mov [m], r4; mov r12, r4; shl r12, #5`, not op-then-copy). The op-then-copy shape appears nowhere.
- `C166CC_LTRCMP` — a word half of a long register variable (`(uint16)a`, `(uint16)(a >> 16)`) compared with a word register variable is `cmp rHalf, rVar`.
- `C166CC_LDESTIND` — a long read through a pointer or an array element, assigned to a long register variable it does not mention, is loaded straight into the variable's pair (`mov r8, [r6]; mov r9, [r6+#2]`, ldr_ram_test 093A4).
- `C166CC_LREGK` — `v += k` / `v -= k` on a long register variable is `add`/`addc` (`sub`/`subc`) with the two constant halves as immediates (`add r8, #2; addc r9, #0`, ldr_ram_test 093A4).
- `C166CC_NCALLV` — NCALLI with arguments also takes a word register variable holding a near code address (`calli cc_UC, [r7]`).
- `C166CC_SFRADDRK` — a word SFR assigned `(word)&x`, x a global object at a fixed near address, takes the address as an immediate (`mov CP, #0xFA00`, ldr_ram_test 093A4).
- `C166CC_LHUGEV` — a long register variable cast to a huge pointer and dereferenced is used as its own offset and segment pair (`exts r9, #1; mov r15, [r8]`, ldr_ram_cell_a 09432).
- `C166CC_LSTREGV` — a long or four-byte pointer register variable (under casts between four-byte types) stored through a pointer is written from its own pair (`mov [r14+#2], r12; mov [r14+#4], r13`, ldr_ram_cell_a 09432).
- `C166CC_LDESTRK` — another long or four-byte pointer register variable plus or minus a constant, assigned to a long register variable, is copied into the variable's pair and the constant is added there (`mov r8, r12; mov r9, r13; sub r8, #1; subc r9, #0`, ldr_ram_cell_a 09432).
- `C166CC_LPAIRSELF` — a long value that is to be moved to a pair and is already in that pair is not copied (no `mov r4, r4`).
- `C166CC_LPTRCPY` — the right operand of a long `+`/`-`/logical operation that is a four-byte pointer register variable cast to a long is copied to a scratch pair first (`mov r10, r12; mov r11, r13; sub r4, r10; subc r5, r11`, ldr_ram_cell_a 09432); a long register variable itself is used in place.
- `C166CC_LPTRINC` — a near long read through a scratch address register with no displacement steps the register to the high word (`mov r10, [r4+]; mov r11, [r4]`, ldr_ram_cell_a 09432). A register variable or parameter register as the address keeps the displaced form.
- `C166CC_ELEM0IMM` — a 0 or -1 stored to element 0 of an indexed pointer parameter (`p[0]`, the first member of `p->s`, p in R12-R15) is loaded as an immediate, as R8.3b does for a displaced store (`mov r4, #0; mov [r14], r4`, ldr_ram_cell_a 09432). A pointer local in a parameter register keeps the R8.3 ZEROS store.
- `C166CC_IDXDISPRV` — refines R5.10e (IDXDISP): `a[i + c]` on a global byte array with i a word register variable indexes through i's own register with a + c as the displacement (`movb rl4, [r9+#0xF602]`, loader_block_75 09160).
- `C166CC_HUGEPINCR` — `*p++` of a huge pointer register variable reads through EXTS and steps the pair (`exts r7, #1; mov r8, [r6]; add r6, #2; addc r7, #0`, ldr_crc_areas 0920C).
- `C166CC_HUGEPADD` — `p += k` / `p -= k` on a huge pointer register variable adds k times the element size to the offset word and the carry to the segment word (`add r6, #0x0008; addc r7, #0` for four words, ldr_crc_areas 0920C).
- `C166CC_HUGEPCPY` — `*d++ = *s++` with s a huge pointer register variable and d a near pointer reads the byte through EXTS and steps both (`exts r13, #1; movb rl4, [r12]; movb [r14], rl4; add r12, #1; addc r13, #0; add r14, #1`, ldr_fl_read_bytes 0B14C).
- `C166CC_HUGEPINCW` — `*p++ = v` through a huge pointer register variable stores through EXTS and steps the pair with `add`/`addc` (ldr_fl_write_words 0B126).
- `C166CC_HUGEGPINC` — wrong-code fix: `*p++ = v` through a huge byte pointer held in memory (not a register variable) evaluates v, loads the whole pointer into the first free pair (R4/R5, R10/R11, R2/R3), steps both words in memory with `sub [p], ONES; subc [p+2], ONES`, then stores through `exts hi, #1; movb [lo], v`.
- `C166CC_FRARRV` — wrong-code fix: a frame (local) array in its value context, such as `*(uint32 *)b` or a long read through the decayed array, is its frame address `r0` plus its offset (`mov r4, r0`, or `mov r4, #2; add r4, r0`).
- `C166CC_ARGWNEST` — a call nested in an argument keeps the outer argument's wanted register: after the inner call the outer argument is still built in its parameter register, so a byte result widened and shifted for it is `movbs r13, rl4; shl r13, #4` rather than built in a scratch and moved (f_441EC 0x44726, 430037 f37_4893A 0x48E70).
- `C166CC_CHAINK` — `f = v = K` with f a word frame local, v a word register variable and K an immediate loads K into a scratch, copies it to v and stores f from the scratch (`mov r4, #K; mov r9, r4; mov [r0], r4`; f_441EC 0x447F0 and 0x44904, 430037 f37_4893A 0x48F3A and 0x4904E).
- `C166CC_JSTRE` — right after a bit jump (`jb`/`jnb`), when the word register pick falls back to R1/R10/R11, the register allocated last is reused if it is below R6, free, and holds a variable it has just stored (`mov r3, [0xE33A]; mov [0xE32C], r3; bclr 0xFD42.7; jnb 0xFD1C.2..; mov r3, [0x0970]`; f_2A3EC 0x2AE42, 430037 f37_2C630 0x2D04A).
- `C166CC_TERNARG0` — a ternary passed as a whole call argument (casts aside) loads its constant arms as immediates (`mov r14, #0`, `movb rl4, #0`), not 0 from ZEROS (f_170A4; 430037 f37_16C0A). No ZEROS arm feeds a call argument in either image.
- ASMPRO (pragma syntax, no switch) — `#pragma c166cc asmpro mov [-r0], rN [; mov [-r0], rM...]` gives the functions that follow a hand-written register-save prologue; `#pragma c166cc asmpro off` ends it.
- LONGBR (pragma syntax, no switch) — statement form `#pragma c166cc longbr` or `#pragma c166cc longbr ULE` emits a `; RELAX longbr [CC]` marker; peep keeps the next matching conditional `jmpr` as `jmpa` even when the short form fits.
- SWLOOP (scoped pragma) — statement form '#pragma c166cc swloop off' starts and 'swloop on' ends a region in which liveness does not treat a switch body as a loop: gen.c builds a second last-use map with the switch-as-loop flag off, and inside the region a stored variable is released by that map.
- IDXCOPY (scoped pragma, 'C166CC_IDXCOPY' default on) — '#pragma c166cc idxcopy' before an indexed byte store [rN+#d] that follows 'sub rN, #1' and a byte load reorders to load, 'sub rN, #1', 'mov r5, rN', 'movb [r5+#d], rlX'. Checked as an inline memset first: it is not one.
- BYTEZEXT (scoped pragma, 'C166CC_BYTEZEXT' default on) — '#pragma c166cc bytezext' before a statement rewrites a 'movbz rD, [m]' (absolute memory, D < 8) that feeds 'mul r?, rD' or 'xor rD, [m2]' within the next 12 lines into 'movb rlD, [m]; movbz rD, rlD'.
- LONGBR UC/list — the four stock long branches at 069 0x34456 'jmpa cc_EQ' (e=248=lim), 0x34462 'jmpa cc_UC' (e=236, UC lim 244), 0x346A4 EQ e=248, 0x346B0 UC e=236, plus 037-only 0x3696E 'jmpa cc_UGE' (e=248; the 069 twin is long by estimate, e=252).
- CALLSTKEEP (scoped pragma, C166CC_CALLSTKEEP default on) - '#pragma c166cc callstkeep' inside a function body makes CALLST not apply for the rest of that function: a byte call result stored to memory (calls; movb [m], rl4) keeps its store descriptor, so the next byte load takes the other scratch register; 'callstkeep off' restores CALLST.
- BCMPIRAM (scoped pragma, C166CC_BCMPIRAM default on) - '#pragma c166cc bcmpiram' inside a function body makes CMPROM not mark a register as stored when a byte in it is compared with an internal-RAM memory operand (0xF600-0xFDFF), so a later reload of that byte reuses the register; 'bcmpiram off' restores CMPROM.
- BITWB (scoped pragma, `C166CC_BITWB` default on) — `#pragma c166cc bitwb` inside a function body compiles `byteregvar = bit` for a byte register variable in R6/R7 directly into that register (`movb rlN, #0; bmov rN.0, bit`) instead of materializing the bit in a scratch register and copying; `bitwb off` restores the default.
- RVSTORE (scoped pragma, `C166CC_RVSTORE` default on) — `#pragma c166cc rvstore` inside a function body copies a word register variable into a scratch register before storing it to memory (`mov r4, r7; mov [0x86C4], r4`) instead of storing the register variable directly (`mov [0x86C4], r7`); `rvstore off` restores the direct store.
- WIDPROT (scoped pragma, `C166CC_WIDPROT` default on) — `#pragma c166cc widprot` inside a function body makes byte-to-word widening (`g_widen`, e.g. `(uint16)regvar`) avoid scratch registers that currently hold a loaded word variable (`movbz r5, rl6` instead of clobbering `r4`); `widprot off` restores the default.
- CMPROMXB (scoped pragma, `C166CC_CMPROMXB` default on) — `#pragma c166cc cmpromxb` extends CMPROMX to byte variables in XRAM (`0xE000..0xF5FF`) compared with ROM (`<,>,<=,>=`), so a following ext-RAM byte load reuses `rl4` instead of taking `rl5`; `cmpromxb off` restores the default.
- PDCMPPRE (scoped pragma, `C166CC_PDCMPPRE` default on) — `#pragma c166cc pdcmppre` extends PDCMPL so a compare `++global < *arr[i].field` evaluates the near pointer `arr[i].field` into R2/R3 before emitting `sub [global], ONES; mov rN, [global]; cmp rN, [rP]`; `pdcmppre off` restores the default.
- HUGEFPC (scoped pragma, `C166CC_HUGEFPC` default on) — `#pragma c166cc hugefpc` emits a huge-pointer load through `rt_lload_far` (`calls 0x0B:0xFBB4` / 037 `0x0A:0xFFE0`), `mov DPP0, #0x001C`, and `call_far_indirect` (`calls 0x0B:0xFBAE` / 037 `0x0A:0xFFDA`) for an indirect call through a ROM `fn_t` table indexed by a byte register variable; `hugefpc off` restores the default.
- FAREXTP (scoped pragma, `C166CC_FAREXTP` default on) — `#pragma c166cc farextp` loads a widened paged byte directly into a requested argument register (`extp #p, #1; movbz r12, [a]`) and combines pre-increment + read of a paged byte (`++fv_41CEA`) under `extp #p, #2; subb [a], ONES; movb rl4, [a]`; `farextp off` restores the default.
- PRIORREG (scoped pragma, `C166CC_PRIORREG` default on) — `#pragma c166cc priorreg` emits `prior rV, rT` directly into a word register variable for `regvar = _prior(expr)` and drops the scratch register from the cache; `priorreg off` restores the default.
- NOEPI (scoped pragma, `C166CC_NOEPI` default on) — `#pragma c166cc noepi` omits the unreachable trailing epilogue (`pop` + `rets`) when a function has no return label and ends with an unconditional jump (`jmpa`/`jmpr cc_UC`); `noepi off` restores the default.
- LBRCLR (scoped pragma, next if only, `C166CC_LBRCLR` default on) — `#pragma c166cc lbrclr` clears the register cache on entering the next `if` body (matching stock's cache reset at a long-branch trampoline fall-through label); `lbrclr off` restores the default.
- `NOXRNP` (scoped pragma, `C166CC_NOXRNP` default on) — `#pragma c166cc noxrnp` / `noxrnp off`: disables the `XRNP` heuristic (dropping register descriptors on byte stores to XRAM `0xE000..0xE7FF`).
- `NOVOLB` (scoped pragma, `C166CC_NOVOLB` default on) — `#pragma c166cc novolb` / `novolb off`: does not attach a `@vol` protection descriptor on a 1-byte volatile store from a computed register (`i_FC35 = (uint8)(i_FDD2 >> 8)` in `f_609D2` / `f37_559F8`, freeing `rl4` for the next byte load).
- `SWSORT` (scoped pragma, `C166CC_SWSORT` default on) — `#pragma c166cc swsort` / `swsort off`: sorts a switch statement's case comparisons ascending (bypassing `F.SWSRC` source-order tests) while keeping case bodies in source order.
- `C166CC_CMPWREG` (`#pragma c166cc cmpwreg` / `cmpwreg off`, scoped pragma) — loads a direct memory word right operand of a word compare into a scratch register (`mov r5, [0x095C]; cmp r4, r5...; mov r2, [0x0E84]; cmp r4, r2`) instead of the memory-operand form `cmp r4, [m]`.
- `C166CC_STKARG` (C166 ABI, default on) — pushes call arguments beyond `r12..r15` right-to-left onto the user stack (`mov [-r0], rX`) before loading register arguments and pops them with `add r0, #N` after the call (069 `f_45474` calling `f_45C3A` at 0x4564E/0x456BC/0x456E8, 037 `f37_49BBE` calling `f37_4A394`).
- `C166CC_LSHR1` (default on) — 32-bit `>> 1` shifts the low word, carries bit 0 of the high word via `bmov rLo.15, rHi.0`, and shifts the high word (`shr r4, #1; bmov r4.15, r5.0; ashr r5, #1`).
- `C166CC_SWDEFJMP` (`#pragma c166cc swdefjmp` / `swdefjmp off`, scoped pragma, default on) — preserves the scoped `_V` alias prefix when threading a compare-and-branch `switch` default jump (`jmpr cc_UC, _V...`) through an `else`-skip jump to a return label (`_L...` followed by `rets`/`ret`), so the `jmpr -> rets` peephole does not collapse the default jump to `rets` (069 `f_38F34` 0x3921E `jmpa cc_UC, @l_3959E`, 037 `f37_3BB5A` 0x3BE10 `jmpa cc_UC, @l37_3C140`).
- `C166CC_INLANDTOP` (default on) — when an inlined `bit` function returning an `&&` chain is assigned to a bit (`b = fn`), `asg.c` passes `top = 1` to `g_R` (matching `s_return` in `stmt.c`), so a negated final bit emits `jnb bit, T; jmpr cc_UC, F` before `bset PSW.6; jmpr; bclr PSW.6; bmov dst, PSW.6`.
- MEMMMSI (scoped pragma, `C166CC_MEMMMSI` default on) — `#pragma c166cc memmmsi` extends MEMMMS so `global = *arr[i].field` emits the direct memory-to-memory move `mov [global], [rN]` instead of loading through a second scratch register; `memmmsi off` restores the default.
- SWSRC_EXACT (pragma syntax, no switch) — `#pragma c166cc swsrc_exact on` makes later switches compare case values in pure source order, including labels shared by several values; `off` ends it.
- `C166CC_STCMPB` — a byte store clears the source register's flags, so a following zero test emits `cmpb rlX, #0` (f_30FC8 0x3118E: `movb rl4, [0x0B43]; movb [0x81EF], rl4; cmpb rl4, #0`, 430037 f37_343D2 has no counterpart of that site). Shape hs (zero test dropped after a byte store) is empty in both images.
- `C166CC_TNESTW` — the false arm of a ternary is built in the true arm's register (f_30FC8 0x312F0..0x31300; 430037 f37_343D2 0x345DC..0x345EE).
- `C166CC_TCMPAV` — a byte ternary v == K ? C..
- `C166CC_TERNW01` — a word ternary with two constant arms after x == k / x != k loads the arms as immediates (mov r4, #1 / mov r4, #0), not 0 from ZEROS (430037 f_395A4 ST5).
- `C166CC_POSTINCPR` — `*p++ = v` through a near pointer in a parameter register stores through it and then adds the element size (ldr_fl_read_bytes 0B14C).
- `C166CC_NEARPINCM` — `*p++` of a near pointer held in memory or the frame loads the pointer (a register that holds it is reused), adds the element size, stores it back, subtracts the size and reads through the register (`add r4, #2; mov [r0+#4], r4; sub r4, #2; mov r5, [r4]`, ldr_fl_command 0ADFE).
- `C166CC_SOFMEM` — `_sof(p)` / `_seg(p)` of a huge pointer in memory or the frame is the low / high word of its slot.
- `C166CC_FRAMEMEM` — a frame slot used as a memory operand keeps its frame address (`[r0+#n]`), and `*(T *)a` of a frame array reads its slot (`mov r4, [r0]`, ldr_fl_program_bytes 0B236).
- `C166CC_MKHPLO` — while the offset of `_mkhp(off, seg)` (or a `lo | (long)hi << 16` pair) is evaluated, the pair's registers keep their known values and the high one is free as a scratch (`mov r5, [r4]; rol r5, #8; mov r4, r5`, ldr_fl_command 0ADFE).
- `C166CC_ADRPARAM` — a register parameter whose address is taken is homed: its words are pushed high word first before the saved registers, it is read from its registers while they are unchanged, `((T *)&p)[k]` reads word k of its home slot (`mov r8, [r0+#8]`), and the function keeps its locals in saved registers as a function with calls does (ldr_fl_kind 0B474, ldr_fl_erase 0B182).
- `C166CC_SOFCOPYRV` — refines SOFCOPY: the copy of a huge pointer's word that is assigned to a word register variable is made in that variable (`mov r7, r12; sub r7, #0x8000`, ldr_fl_kind 0B474).
- `C166CC_PROMOWF` — refines R3.4b: of two promoted parameters with equal use counts, the word one takes a saved register before the long or huge pointer one (ldr_fl_program 0B1F2: w in R9, a in R7:R8).
- `C166CC_EXTSMERGE` — an `exts rS, #1` emitted right after the instructions that a previous `exts rS, #k` covers, with none of them writing rS, widens that EXTS (`exts r14, #2; mov r4, [r13]; mov r5, [r13]`, ldr_fl_wait 0B2F8).
- `C166CC_HUGERFDD` — like HUGERFIRST: a word compare of a read through a huge pointer register variable (`*p`, `*(T *)p`) with another such read or with `*(T *)a` of a frame array reads the right operand first (`cmp r5, r4`, ldr_fl_wait 0B2F8, ldr_fl_program_bytes 0B236).
- `C166CC_CONTSTMT` — `continue` jumps to the loop's test (`for` with a condition or step, `while`, `do`) or to its top (`for (;;)`); `if (c) continue;` is one conditional jump to that target.
- `C166CC_EXTRBITJ` — a bit jump (`jb`/`jnb`) on an extended SFR bit (0xF100-0xF1FF) gets `extr #1` before it unless an `extr` already precedes it (ldr_pw_edge 08E34).
- `C166CC_ASGMOVFL` — when the value assigned to a word register variable in a condition (`(v = f) == 0`) arrives with a register move, the move's flags serve the test and no `cmp` follows.
- `C166CC_FOREVER` — a `for` loop without a condition enters at its body (no entry jump to the test); without a step as well it has no test label and closes with a jump back to the top.
- `C166CC_ANDACC` — a word AND of an array element (left, loaded first) with an AND chain (right) accumulates into the chain's register (`mov r5, [r4+#0x627A]; mov r4, [0xE62C]; and r4, [0xE62A]; and r4, r5`), unless the element's register is the wanted result register.
- `C166CC_FARK2RV` — FARK2 (the long form for a constant with a high word of 0x01-0x0F in an argument pair) does not apply to an integer constant assigned to a long (not pointer) register variable, even one that lives in R12:R13: its words take the short forms (`mov r12, #0; mov r13, #7`).
- `C166CC_FLNEAR` — a paged flash array (`fl_` name) in a value context (the array as a pointer) is its near address through the data page pointer that holds its page in the unit (`#pragma c166cc dpp`), with an address annotation so the linker relocates it (`mov r8, #0xBDF8` with DPP2 = 2, boot_run_blocks 08302).
- `C166CC_RAMCALL` — a call to code in RAM (segment 0, 0xE000-0xFFFF: `calls 0:0xF994`) makes every branch across it long in branch relaxation (R6), as a DPP write does: the code it calls is copied there at run time, and the boot code treats it as an unknown-size gap (checksum_region 0203E). No program function calls into RAM.
- `C166CC_LCMPCALLRF` — a long compare of a long register variable with an expression containing a call evaluates the call side first (the call clobbers the caller-saved registers), then copies the variable into a free pair and subtracts (`calls 0x00:0x3046; mov DPP0...; mov r4, r8; mov r5, r9; sub r4, r10; subc r5, r11`, checksum_region 0203E).
- `C166CC_LSWITCH` — a `switch` on a 32-bit selector (before, the selector was cut to its low word, which is wrong code): the selector is loaded into a register pair and each case, in source order, tests the high word and then the low word (`cmp hi, #h; jmpr cc_NE, next; cmp lo, #l; jmpr cc_EQ, case; next:`); the first case's high test is the flags of the high word's `mov` when it compares with 0.
- `C166CC_BLKEXTERN` — an `extern` declaration inside a function body names the external object, as in C (before, it was taken as a register local, which is wrong code: `{ extern volatile uint16 s_FE1A... s_FE1A = 0x0406; }` became `mov r14, #0x0406` and moved the function's other locals).
- `C166CC_LZTRUE` — a 32-bit memory variable used as a truth value (`if (v)`, `if (!v)`, `while (v)`, an operand of `&&`/`||`; before, only the low word was loaded and tested, which is wrong code, since C tests all 32 bits): each word is loaded and tested with the flags of its own load, high word first (`mov rH, [hi]; jmpr cc_NE, true; mov rL, [lo]; jmpr cc_NE, true`); when the branch is taken on zero, the high test jumps over the low test to a skip label and the low test is `jmpr cc_EQ`.
- `C166CC_LTRUE` — a long that is not a 32-bit memory variable, used as a truth value (`if (e)`, `if (!e)`, `while (e)`, the condition of `?:`, an operand of `&&`/`||`), tests all 32 bits: the long is evaluated into a register pair, its low word is copied to a scratch register and the high word is ORed in (`mov rT, lo; or rT, hi; jmpr cc_NE/cc_EQ`), the same test an explicit `e != 0` uses (LZOR). This covers a computed long (`a + f`, `a & f`, `a - f`, `a | f`, `a ^ f`), a long local or parameter in registers, and a long call result.
- `C166CC_REDECLCHK` — diagnostic, no code effect: a second declaration of an object whose type differs from the first (kind, size, signedness, far/huge, pointer or array base, struct name; qualifiers and an open array bound do not count) in one translation unit is an error (`conflicting declarations of v_40DAC: 'unsigned long' and 'unsigned int'`).
- `C166CC_FARK2N` — in `nofark2` units, a long constant with a high word of 0x01-0x0F is loaded word by word, except an integer constant in the first argument pair (R12:R13).
- `C166CC_FARIDXV` — a `_far` pointer indexed by a variable adds the scaled index to the offset word only (the page stays); a long read through the computed address steps the address register to the high word.
- `C166CC_HUGEMIDX` — a huge pointer read from memory plus a byte register variable loads the pointer first.
- `C166CC_LCMPKC` — in `lcmpne` units (boot sector mode; with it in every unit the program's f_63104 no longer matches), a constant cast to a pointer on the right of a long compare is subtracted as an immediate.
- `C166CC_RELAXNEAR` — branch relaxation (R6) counts the skip jump of a long compare (`cmp` high; `jmpr cc_NE, skip`; `cmp` low; `skip: jmp`) as short in its all-long estimate.
- `C166CC_FARELEM` — `(far pointer)&array[k]` with a constant k is the element's page offset and page, as immediates.
- `C166CC_CACHEPREFB` — in `cachepref` units, a byte variable read for one zero test stays known in its register (the `iramld` not-held rule applies to words only there).
- `C166CC_LWIDKEEP` — a word variable widened into a register pair whose low register still holds it (and whose high register holds the zero) is not loaded again.
- `C166CC_ASGZ` — support for `(v op= k)` as a condition: tested against zero, with v a word register variable and op a shift or a logical operation, it is the operation on v and a jump on its Z flag (before, the construct was not compiled at all).
- `C166CC_NOLASTPAR` — refines R1.5: a parameter at its last use inside the value of a store to a memory variable is not computed in place.
- `C166CC_PROMOORD` — in the boot loader module (0x08000-0x09FFF, the module BOOTSAVE R4b already marks as compiled in its own mode), promoted parameters take the saved registers in parameter order, not by use count (R3.4b): 0x08506 puts its second parameter in R7 and its third in R6 although the third has more uses. The module has no other function with two promoted parameters of different use counts.
- `C166CC_SCRLEAF` — the scratch-register locals of a nested block without calls (R3.9) apply in leaf functions too.
- Without a switch: a constant-index long element of a paged array is read under `extp #2`; a copy through a huge or far pointer is not a memory-to-memory move.

## Optional rules (off by default)

These model shapes that no matched function uses.

- R3.7e `C166CC_BYTELEAF` (scoped `#pragma c166cc byteleaf`, default on) — in a leaf function, a byte local that finds R6/R7 taken uses the next free R12-R15 as a word register (`ds2_read_fault_memory`, 069 `0x1FD16` / 037 `0x24DB8`).
- R5.12d `C166CC_B8CX` **off** — `K - b` with b an R3.7b/R3.7e byte variable evaluates b (copy and extend) first.
- R6.12f `C166CC_BLRFIRST` **off** — a byte register variable compared, as a word, with a computed right side; the right side is computed first.
- R1.2d' `C166CC_B8ST` **off** — the word copy of an R3.7b/R3.7e byte variable stored to a fixed array element protects its register.
- `C166CC_ADDRT` **off** — `etype(&x)` is a pointer, so R5.34 applies to `&a - b`.
- R1.2w' `C166CC_ANDLDW` **off** — a word register loaded for a CMP earlier in the same `&&`/`||` chain (`andr`) is kept. `&&` is covered by ANDLDD, `||` by ORLDW.
- R1.2e2 `C166CC_VOLCALL` **off** — a call result stored to a volatile does not protect its register.
- R1.2e3 `C166CC_VOLCALLW` — a word call result stored to a volatile word in RAM 0x8000-0xBFFF or XRAM 0xE000-0xE7FF leaves no '@vol' descriptor, so the next value reuses r4.

- R5.7b `C166CC_CTRB80` — an unsigned byte in memory that is the left operand of a word `- 0x80` is loaded with `movb rlX,[m]; movbz rX,rlX` in place, not `movbz rX,[m]`. None loads with a direct `movbz rX,[m]`.

## Older switches

These are in `flags.h` and are on by default unless marked **off**. They have no separate rule-id paragraph.

- `RVLEFT` — a wanted register-variable target may take the left operand in place.
- `INCPTR` — `++` / `--` of an array or dereference can update the pointer in memory.
- `ARGLD` / `ARGLD2` — a call argument that is a dereference or a folded arithmetic address is loaded in the argument path.
- `GPINC` — post-increment of a global pointer is emitted as a memory increment.
- `PROMO_USES` — promoted byte uses, and multi-move shuffles, follow the promotion register rule.
- `CPDISP` — a near indirect operand with a displacement can be used in a compare.
- `KEEPDESC` — storing an identifier keeps the source register descriptor.
- `CMPRMEM` — a compare may use a right-hand memory operand directly.
- `XRNP` — a byte immediate stored to XRAM (0xE000-0xE7FF) can go to memory without a register; `XRNPW` **off** extends that to words (the word form is not used).
- `KNOTHR` — the peephole does not thread an unconditional `jmpr` through a following label in the suppressed case.
- `R12B` / `R12B_W` — a ROM-class allocation may use R12 as a byte (and, with `R12B_W`, as a word).
- `MDST` / `MDDESC` — a word store can come from MD; the descriptor is set when `MDDESC` is on.
- `IDXFOLD` — a power-of-two index multiply is folded to a shift.
- `DIVFIRST` — `/` and `%` of an identifier evaluate the dividend first.
- `IRNP` **off** — unused immediate-to-SFR store shape; leave off.
- `ONE_EXIT` — a function with saved registers, homed parameters or a frame uses a single epilogue.
- `CMPROM` — a compare against a ROM memory operand loads it if the left register is free.
- `MDL_STMT` / `MDL_PROT` — MDL read-back liveness ends after the next statement; the allocator protects the live MDL register.
- `AZO` — a zero immediate stored to memory can use `ONES`/`ZEROS`.
- `CPLW` — a word one's-complement uses the word form.
- `CALLWANT` — a call result can land in a wanted parameter register (R12-R15).
- `MERGE_EXTR` — the peephole merges adjacent `extp`/`exts` prefixes.
- `SIMPLE_DEREF` — `*p` of an identifier is a direct near operand.
- `FHOLD` — frame values may be held in registers across statements (narrowed by `FHOLDPTR`).
- `FRST` — a frame object is stored as a stack operand.
- `R14C` — an indirect operand that just used R14 can reuse it.
- `SHCNT` — a shift of a constant count may keep the count in place.
- `USHR` — a `>>` of an unsigned byte is a logical shift.
- `R83_NARROW` — a narrow indirect store through R0-R11 uses the short form.
- `VOL_BR` — a volatile descriptor stops protecting after a branch (with R1.2h).
- `LMUL` / `LTRUNC_OP` — 32-bit multiply, and skipping a long compute when only 16 bits are used.
- `CONST_AGE` — a cached constant is dropped after this many statements (default 8).
- `C166CC_ANN` — emit linker annotations (`ANN` records) on `c166cc --units`; the text and bytes are unchanged.
- `V37_LOOSE` **off** — unused switch; leave off.

## Pragmas and address forms

- `#pragma c166cc dpp <n> <page>` sets the module's DPP page for near addresses from that point on (the boot module uses DPP0=0, DPP2=2).
- `#pragma c166cc swtab <addr>...` names the jump-table bases of the next function; `swtab off` clears the list. Option pragmas apply to every later function in the file.
- `#pragma c166cc isr <bank>|nobank|off`, `isrdpp on`, `isrmd on` — ISR prologue/epilogue (R15.1).
- `#pragma c166cc isrcall <name>...` — calls that an ISR may make (ISRCALL).
- `#pragma c166cc rthelper <addr>` (`C166CC_RTHELPER`) — the function at `<addr>` (named `n_`/`f_` by its address) is a run-time helper outside the C convention (the boot sector's read_far_long, 0x03046): a call passes its one 4-byte argument in R5:R4, takes its 4-byte result from R11:R10, and reloads DPP0 with the unit's DPP0 page after the call.
- `#pragma c166cc run <addr>|off` — code that is copied to RAM and run there (RUNADDR). The functions after one `run` pragma form one RAM image: the first runs at `addr` and each later one at `addr` plus its load-address distance from the first (they are laid out in file order).
- Initialised data (CDATA). A file-scope definition with an initialiser and an address comment (`const T name[N] = { /* 430069: 0x... */`; the comment may open the initialiser list) is a data object.
- Program-area tables. The same definition form (`const uint16 t[256] = { /* 430069: 0x6DEFE */`) in a `src/ms43/*.c` file is a data object `pc_<HEX>` (HEX = its 430069 address).
- `C166CC_CDFIXSC` — in initialised data, `&x + c` / `&x - c` with x at a fixed (RAM, SFR) address scales c by the size of x, as for a placed object (`&CC29IC_F184 - 0x1D` is `.dw 0xF14A`, ldr_cap_ic_hi 09F5E).
- `C166CC_CDDP` — in initialised data, a link-script layout symbol (`__name`, declared `extern const uint8 __mon0_start[];`, defined by a `symbol` statement) is an address the linker relocates, and an address in a 4-byte integer member (not a pointer) is written `.dp @sym` (its 24-bit physical address as a 32-bit word), as the ROM-check range tables of the trailer hold them (`romchk_mon_ranges` 0x6FDBE: `00 00 0D 00 f8 3b 0D 00...`). A layout symbol cannot be used in code.
- `fl_<HEX>` is a far object at the raw low-flash physical address HEX (no 0x80000 mirror), for tables in page 0x1E.
- `far_uint32` in `src/ms43/ms43.h` is the far 32-bit type used with those objects.

## Source conventions

C shapes chosen so the compiled bytes match stock. They live in `src/ms43/` and are not compiler rules.

- An object's C type is fixed per translation unit. About 60 objects are declared at two types in different modules (type puns that fit the bytes). Files that disagree cannot be merged until one declaration is chosen.
- Views (`src/ms43/views.h`): one address may have two declared names when the code reads it at two widths or signednesses (for example a byte view beside a word). A view keeps its address symbol.
- Names and addresses: a named function or global carries its 430069 address in a comment on the definition or primary declaration (`void maf_diag(void) /* 430069: 0x3B518 */`; `; 430069: 0x…` on an asm label). `430037:` is used for an object that exists only in 430037.
- Translation-unit boundaries: two functions that call the same routine through different prototypes (argument widths) cannot share a file, because the compiler binds one prototype per file. They are kept as named sibling modules.
- When one name is declared twice with different qualifiers, the later declaration is the one the compiler uses.
- Pointer declarators in a grouped `extern` each carry their own `*` (`extern const far_uint16 *x_E50E, *x_E55E`); a single `*` would make the second name a plain word.
- Style (no byte effect): 4-space indent, K&R braces for statements, function braces on their own line, one simple statement per line.

- LSXSCR (`C166CC_LSXSCR` default on, f_3C5BA) — a byte widened to a word (here `(sint32)(sint16)byte`, the movbz form) and passed as a 32-bit argument in R13:R12 or R15:R14 is widened into a scratch register first, then copied into the argument pair: stock 069 0x3CAB8 / 0x3CB7C `movbz r4, [0x8415]; mov r5, r4; ashr r5, #15; mov r12, r4; mov r13, r5` (037 twin 0x3EAB6 / 0x3EB60). Without it the compiler widens straight into r12.
- WIDARG8 (`C166CC_WIDARG8` default on, f_3C5BA) — in g_widen, a byte held in a saved register R8-R15 (which has no byte half) that is zero-extended for an argument register is first copied to a scratch register, and `movbz` goes straight into the argument register: 037 `mov r4, r9; movbz r13, rl4` for `(uint16)(uint8)mapv << 7`.
- KCMPALL (scoped pragma, `C166CC_KCMPALL` default on) — `#pragma c166cc kcmpall` inside a function makes KCMPLDW apply without its 4-line lookback window: a word that was loaded and compared with an immediate keeps its register against a later load.
- RELOADPREF (scoped pragma, `C166CC_RELOADPREF` default on) — `#pragma c166cc reloadpref` inside a function: a word reloaded from memory right after a store to the same address prefers the free scratch register that last held that address (lastv tracking).
- IFRELOAD (scoped pragma, next if only, `C166CC_IFRELOAD` default on) — `#pragma c166cc ifreload` before an if whose last condition term compares two plain variables with <, >, <= or >= makes the body forget the cached left operand, so it is reloaded.
- KCMPANY (scoped pragma, `C166CC_KCMPANY` default on) — `#pragma c166cc kcmpany` inside a function: a word variable loaded and compared with an immediate (`cmp rN, #`) keeps its register against later loads until a label, with no 4-line window.

- FRPACKB (scoped pragma `#pragma c166cc frpackb on` / `off`, `C166CC_FRPACKB` default on) — packs adjacent 1-byte `auto` frame locals at 1-byte alignment (aligning >=2-byte locals and rounding total frame size to even), emits `movb [m], [r0]` for a plain non-volatile byte assigned from a byte frame local at `[r0]`, handles byte frame compound assignment (`b -= x`) as RHS-first load/op/store, and keeps `"st"` descriptor on byte frame stores.
- WRBCMP (scoped pragma `#pragma c166cc wrbcmp on` / `off`, `C166CC_WRBCMP` default on) — in a byte compare `(uint8)w > b` where `w` is a word register (`r8`/`r9`) and `b` is a byte frame local, evaluates `b` first and then copies `w` before `cmpb`. Scoped pragma because an unscoped form changed `f_2B27C` and `f_2B666`.
- FRCMPRF (`C166CC_FRCMPRF` default on) — extends `cmp_order` `computed = 1` to word comparisons whose left operand is a frame word local (`ramp`) and whose right operand is a non-constant binary expression with no call (`ramp < ((uint16)a << 8)`), evaluating the right side first (`shl r4, #8; mov r5, [r0+#2]; cmp r5, r4`).

- FARADD (`C166CC_FARADD` default on) — pointer arithmetic (`+` / `-`) on a `_far` (non-`_huge`) pointer with a 16-bit offset (hi word `#0`) emits only the low-word `add`/`sub` and omits `addc`/`subc r_hi, #0`, matching C166 `_far` page:offset semantics where arithmetic stays within the 16 KB page.
- FARHUGER (`C166CC_FARHUGER` default on) — extends `FARHUGE` when casting a `_far` pointer register variable `p` to `_huge` with a disjoint `want` register pair (e.g. call argument `r12:r13`), converting directly into `want` (`mov r12, r8; mov r13, r9; shl r13, #14; or r12, r13; mov r13, r9; shr r13, #2`) instead of converting in a fresh pair `r4:r5` and copying.
- FRWORD (scoped pragma `#pragma c166cc frword on` / `off`, `C166CC_FRWORD` default on) — keeps the register-cache descriptor on stores to 16-bit `auto` frame locals (including address-taken word frame locals, overriding `FRST` and `ALIASST` for `size == 2`).
- LMULADD (`C166CC_LMULADD` default on) — in a 32-bit addition `(uint32)a * k + b` targeting an argument register pair (`r12:r13` or `r14:r15`) where `a` is a memory word, `k` is a 16-bit multiplier, and `b` is a simple long operand, evaluates `b` into a scratch pair (`r4:r5`) first and loads `a` directly into `want` (`r12`/`r14`) for `mulu`, reading `MDH`/`MDL` into `want+1:want` and adding `b` (`mov r4, [m]; mov r5, #0; mov r12, [m2]; mov r2, #k; mulu r12, r2; mov r13, [0xFE0C]; mov r12, [0xFE0E]; add r12, r4; addc r13, r5`).
- SWTABTHR (`C166CC_SWTABTHR` default on) — threads `; SWTAB` jump-table entries in `peep.c` through an unconditional `jmpr cc_UC, dst` at their target label, matching the existing jump-threading pass for branch instructions.
- LCHAIN (`C166CC_LCHAIN` default on) — chained assignment through a 32-bit indirect lvalue (`a = (p->l = (b = expr))`) in `long.c`: `g_lexpr` evaluates the RHS into a register pair, stores both words through the indirect address, and returns the pair so the outer word assignment reuses the low register without reloading.
- LSXCACHE (`C166CC_LSXCACHE` default on) — extends `SXLATE` in `long.c` (`lexpr_widen`) when widening a signed 16-bit variable (`NK_ID`) cached in `r4` into `r14:r15` while `r4:r5` are free: sign-extends `r4` into `r5` first (`mov r5, r4; ashr r5, #15; mov r14, r4; mov r15, r5`) instead of widening directly in `r14:r15`.
- CALLSAVER (`C166CC_CALLSAVER` default on) — extends `CALLSAVE` in `cond.c` (`cmp_order`) when comparing two calls `f(...) op g(...)` where the right-hand call has nested call arguments and the left-hand call does not: evaluates the right-hand call first, pushes its result, evaluates the left-hand call into `r4`, pops the right-hand result into `r5`, and emits `cmp r4, r5`.
- LVOLLO ( / volatile correctness, `C166CC_LVOLLO` default on) — in `long.c` (`g_ltrunc`), truncating a `volatile` 32-bit memory variable to 16 bits still reads both words (`mov rT, [addr+2]; mov rT, [addr]`) instead of eliding the high-word read.
- LZERO (scoped pragma `#pragma c166cc lzero`, `C166CC_LZERO` default on) — in `long.c` (`g_lpair`), when loading `0L` into a pair whose low register already holds constant `0` in cache, omits the redundant `mov rLo, #0` and emits only `mov rHi, #0`.
- ZXCALL (`C166CC_ZXCALL` default on) — in `long.c` (`lexpr_widen`), extends `ZXLATE` to a `uint16` function call zero-extended to `uint32` as the first 32-bit call argument (`want == 12`): widens in `r4:r5` (`mov r5, #0`) before copying `r4:r5` to `r12:r13`.
- MDHPROT (`C166CC_MDHPROT` default on) — extends `LMDPROT` in `asg.c` (`assign_global`) to 16-bit stores directly from `MDH` (`mov [addr], MDH` after `mulu r4, r2; mov r5, [0xFE0C]; mov r4, [0xFE0E]`): marks `r4:r5` as protected against word allocations until the next label or call, matching the existing `MDL` long-product protection.
- LSHRPTR (scoped pragma `#pragma c166cc lshrptr`, `C166CC_LSHRPTR` default on) — in `asg.c` (`LCSH`), lowers an unsigned 32-bit memory compound right shift (`x_u32 >>= k`, `1 <= k <= 31`) to `mov r10, #k; mov r4, #addr; calls rt_lshr_ptr` (`0x0B:0xFB78`).
- LTRUNCR (`C166CC_LTRUNCR` default on) — extends `LTRUNC` in `asg.c` (`assign_value`) to 16-bit register variables assigned a 32-bit right shift (`r = (u32 >> 16)`): evaluates with `g->ltrunc = 1`, copies `x.lo` into `v->reg`, and records `x.lo` as caching `v->name`.
- CHAINRBW (`C166CC_CHAINRBW` default on) — extends `CHAINRB` in `asg.c` (`assign_reg` / `assign_value`) for chained stores `m = w = e` through a word register variable `w` in R8-R15 to near RAM: (a) when `m` is a byte and `e` is a constant (`v_40060 = n = 0xFF`), loads the constant into a word scratch, copies to `w`, and stores `m` from its low byte (`mov r4, #0x00FF; mov r8, r4; movb [0x8060], rl4`); (b) when `m` is a byte and `e` is a widened byte call (`v_4005F = c = (uint16)tab_map_u8(...)`), widens in `r4` (`movbz r4, rl4; mov r9, r4; movb [0x805F], rl4`) instead of targeting `w` directly.
- FRARGNC (`C166CC_FRARGNC` default on) — in `expr.c` (`g_expr`, frame-variable load), when a frame variable is loaded directly into a call-argument register (`r >= 12`), does not record a cache descriptor or hold on that argument register, so a subsequent argument referencing the same frame variable reloads it into a scratch register (`mov r12, [r0+#8]; mov r4, [r0+#8]; mov r13, [r4+#0x20]`).
- B8KSUBRF (`C166CC_B8KSUBRF` default on) — in `expr.c` (`expr_binary`), for a byte-narrowed subtraction `K - x` where `K` is a constant and `x` is non-simple without calls, evaluates `x` first, then loads `#K` into a scratch byte register and emits `subb rlA, rlB` (`shr r5, #2; movb rl4, #0xFF; subb rl4, rl5`).
- LVOLLOB ( / volatile correctness, `C166CC_LVOLLOB` default on) — in `expr.c` (`g_expr`, before `g_ltrunc`), truncating a `volatile` 32-bit memory variable to 8 bits still reads both halves with byte moves (`movb rlT, [addr+2]; movb rlT, [addr]`) instead of word moves (`LVOLLO`) or eliding the high-half read.
- BITFALSE (one-family relaxation rule, `C166CC_BITFALSE` default on) — in `peep.c` (`cc_relax`), the false jump of a `PSW.6` bit-boolean materialization (`jmpr cc_UC, L_F; bset PSW.6; jmpr cc_UC, L_E; L_F: bclr PSW.6`) counts as 2 bytes (short) rather than 4 bytes (long) in the all-long branch relaxation estimate.

- SXIND (`C166CC_SXIND` default on) — in `long.c` (`lexpr_widen`), extends `SXLATE` to a signed 16-bit word read through a pointer (`p->w`, `*p`, `p[k]`, or cast to `sint16`) widened to `sint32`: loads into the scratch pair (`r4:r5`), sign-extends there (`mov r5, r4; ashr r5, #15`), and copies to the destination pair (`r12:r13`).
- ZXIND (scoped pragma `#pragma c166cc zxind`, `C166CC_ZXIND` default on) — in `long.c` (`lexpr_widen`), extends `ZXLATE` to an unsigned 16-bit word read through a pointer (`p->w`, `*p`, `p[k]`) widened to `uint32` for an argument pair (`r12:r13` or `r14:r15`): loads into the scratch pair (`r4:r5`), zero-extends there (`mov r5, #0`), and copies to the argument pair (`mov r14, r4; mov r15, r5`).
- BFWPTR (`C166CC_BFWPTR` default on) — in `struct.c` / `expr.c`, lowers a 1-bit bit-field write through a pointer (`p->m.b = 1` / `0`): `= 1` emits `mov r4, [rP]; bfldl/bfldh r4, #mask, #mask; mov [rP], r4` via `_bfwp1`, and `= 0` lowers to `&= ~mask` (`mov r4, [rP]; and r4, #~mask; mov [rP], r4`).
- PIDXBASE (`C166CC_PIDXBASE` default on) — in `expr.c` (`PIDXSCALE`), when indexing a 16-bit array member reached through a pointer (`p->arr[i]`) by a byte register variable `i`, computes the base pointer first (`mov r4, rP; add r4, #off`), then widens and scales the index (`movbz r5, rlI; shl r5, #1; add r4, r5`).
- ADDIND (`C166CC_ADDIND` default on) — in `asg.c` (`compound`), for an indirect 16-bit `+=` whose right-hand side is a 16-bit array member reached through a pointer indexed by a byte register variable (`p->sum += p->arr[i]`), computes the RHS element address into `r2` first (base before index), then the LHS address, and emits `mov r5, [r4]; add r5, [r2]; mov [r4], r5`.
- LTRARG (`C166CC_LTRARG` default on) — in `expr.c` (`expr_cast`), when casting a 4-byte long register variable identifier to a 16-bit word in a call-argument expression (`want >= 0 && param_reg(want)`), passes `want` through to `g_ltrunc` so `LTRCP` does not copy the low word through a scratch register first (`mov r14, r8; shr r14, #1` instead of `mov r4, r8; shr r4, #1; mov r14, r4`).
- PSTOREMEM (`C166CC_PSTOREMEM` default on) — in `asg.c` (`assign_ind`), for `*p = x` where `p` is a near pointer in memory and `x` is a plain (non-volatile, uncached) byte in memory, loads `p` into a scratch register and emits an indirect memory-to-memory move (`mov r4, [0xF912]; movb [r4], [0xFBF4]`) instead of loading `x` into a scratch byte register first.

- CHAINBK (`C166CC_CHAINBK` default on) — in `asg.c` (`assign_value`), for `m = v = K` where `m` is a non-frame byte in memory, `v` is a byte register variable, and `K` is an immediate, loads `K` into a byte scratch register, copies it to `v`, and stores `m` from the scratch (`movb rl4, #0; movb rl6, rl4; movb [0x8006], rl4`) instead of loading `K` straight into `v` and storing `m` from `v`.
- BYTE8SR (`C166CC_BYTE8SR` default on) — in `cond.c`, when comparing a byte register variable held in `r8..r11` on the left against a non-identifier, non-constant, call-free byte operand (such as a struct-pointer member `p->field`) on the right, evaluates the right-hand operand first into `rl4` and then copies the `r8..r11` variable into `r5` (`movb rl4, [r9+#0x00AD]; mov r5, r8; cmpb rl5, rl4`) instead of copying `r8..r11` into `r4` first.
- LIRAMK (`C166CC_LIRAMK` default on) — in `long.c` (`g_lstore`), storing a 32-bit immediate with low word 0 and non-trivial high word (`hi != 0 && hi != 0xFFFF`) into an IRAM (`0xF600..0xFDFF`) `uint32` loads both words into a register pair (`mov r4, #0; mov r5, #7; mov [0xF8DE], r4; mov [0xF8E0], r5`) instead of writing `ZEROS` to the low word.
- LSHR16Z (scoped pragma `#pragma c166cc lshr16z`, `C166CC_LSHR16Z` default on) — in `long.c`, lowers the zeroed high word of an unsigned 32-bit `>> 16` to `mov rH, [0xFF1C]` (ZEROS) instead of `mov rH, #0`. `calls; mov r4, r5; mov r5, #0` occurs 0 times in either image.
- BMASKRF (`C166CC_BMASKRF` default on) — in `cond.c`, when a word compare compares two masked unsigned memory bytes (`(b1 & K1) op (b2 & K2)`), the right operand is evaluated first into `r4`, then the left operand into `r5`, and compared `cmp r5, r4`.

- FARIDXR (`C166CC_FARIDXR` default on) — in `expr.c` (`FARIDXV`), when indexing a byte `_far` pointer (`bsz == 1`) by a 16-bit register variable identifier, evaluates the pointer base first into a register pair and adds the index register directly (`add r4, r9; extp r5, #1; movb rl3, [r4]`) instead of copying the index to a scratch register first.
- FARPINC (`C166CC_FARPINC` default on) — in `expr.c`, lowers `*p++` on a homed/frame `_far` pointer by loading the pair, stepping the offset in a scratch register and storing it back to the frame slot, then reading through `extp rH, #1` (`mov r4, [r0+#6]; mov r5, [r0+#8]; mov r2, r4; add r2, #1; mov [r0+#6], r2; extp r5, #1; movb rl2, [r4]`).

- RFWANTP (scoped pragma `#pragma c166cc rfwantp`, `C166CC_RFWANTP` default on) — in `expr.c` (`right_first`), passes a free parameter target register `want` (`r12..r15`) into the left operand of a 16-bit right-first binary operation (`movbz r12, [0xFBDC]; shl r12, #4; add r12, r4`) instead of building it in `r5` and moving to `r12`.

- NOLASTPARP (`C166CC_NOLASTPARP` default on, f_5FDEA) — mirrors `NOLASTPAR` / `NOLASTPAR2` for a pointer-dereference store (`*b = v - 0x6393`): sets `store_mem_rhs` so a parameter at its last use on the RHS is copied to a scratch register (`mov r4, r14; sub r4, #0x6393; mov [r13], r4`) instead of mutating `r14` in place.
- SFRMVESFR (scoped pragma, `C166CC_SFRMVESFR` default on, f_5F71E) — `#pragma c166cc sfrmvesfr` inside a function extends `sfr_nearfar` (`C166CC_SFRMVL`) to allow a volatile ESFR source (`0xF000..0xF1DF`) to be loaded directly into a standard word SFR via `mov SFR, [ESFR]` (`mov CC26, [0xF050]`).
- PRIORWANT (`C166CC_PRIORWANT` default on, f_46D88) — in `expr.c` (`expr_prior`), when `_prior(x)` is evaluated for a parameter register target (`want` in `r12..r15`), emits `prior r12, r4` directly into `want` instead of allocating a scratch register and copying.
- PARSTIRAM (`C166CC_PARSTIRAM` default on, f_5F6EC) — in `asg.c`, a byte store of a parameter (`r12..r15`, optionally cast) to internal RAM (`0xF600..0xFE00`) leaves `"ld"` in the register cache so a following constant load takes `r5` (`mov r4, r12; movb [0xFBEE], rl4; movb rl5, #1; movb [0xFBED], rl5`).
- SUBCMPIND (`C166CC_SUBCMPIND` default on, f_141CC) — in `cond.c` (`cmp_order`), `(uint8)(a - *p) == *p` / `!= *p` for a byte global `a` and near pointer global `p` hoists `p` into `r2` and emits `mov r2, [p]; movb rl4, [a]; subb rl4, [r2]; cmpb rl4, [r2]`.

- BITCALLASG (`C166CC_BITCALLASG` default on, f37_3FA8C) — in `asg.c` (`bit_value`), assigning a non-inlined `bit`-returning function call to a `bit` variable (`b = f(...)`) emits the call followed by `bmov dst, PSW.6` (mirroring `BITCALL` for conditions).
- BWJMPRLIM (`C166CC_BWJMPRLIM` default on, f_5A376 / f37_40F60) — in `peep.c` (`cc_relax`), a backward `jmpr` keeps its short form up to relaxation estimate `E = 250` (rather than `248`), matching the C166 `jmpr` signed displacement range `-256..+254` where backward reaches 2 bytes farther than forward.
- PTRADDSUB (`C166CC_PTRADDSUB` default on, `fmon_list_remove`) — in `expr.c` (`g_addr_operand`), an address expression `(p + i) - c` where `p` is a byte pointer, `i` is a non-constant index, and `c > 0` computes `p + i` via `g_addr_operand` (widening `i` first, then copying `p` and adding `i`) and subtracts `c` in place (`movbz r4, rl4; mov r2, r12; add r2, r4; sub r2, #1`).
- LCONSTW (scoped pragma `#pragma c166cc lconstw`, `C166CC_LCONSTW` default on, `f_5EED2`) — in `expr.c` (`take_lconstw`), `(uint16)K32` or `(uint16)(K32 >> 16)` loads the 32-bit constant into a register pair (preferring an uncached pair from `{r4:r5, r10:r11}`, else `r4:r5`) and copies the selected word into a fresh scratch register (`mov r10, #ofs; mov r11, #page; mov r5, r10`).
- NCALLT4 ( / wrong-code fix, `C166CC_NCALLT4` default on, `loader_block_115` / `loader_block_122`) — in `expr.c` (indirect near call argument lowering), extends `NCALLV`'s 4-byte argument register-pair rule to table-indexed near function-pointer calls (`((fn)ops[kind])(a...)`), passing a 4-byte argument in `r12:r13` instead of dropping the high word.
- LBINOPR (`C166CC_LBINOPR` default on, `ldr_115_addr` / `ldr_122_addr`) — in `asg.c` (`binop_into`), when a 4-byte register variable undergoes a compound ALU assignment (`&=`, `|=`, `^=`, `+=`, `-=`) with another 4-byte register variable identifier on the RHS, emits the pair op directly from the RHS register pair (`and r14, r12; and r15, r13`) instead of copying it into a scratch pair first.
- HUGERFDDB (`C166CC_HUGERFDDB` default on, `ldr_122_prog_am`) — in `cond.c`, extends `HUGERFDD` to byte compares (`size == 1`) of two reads through huge pointer register variables (`*d != *d`), evaluating the RHS first (`exts r8, #2; movb rl4, [r7]; movb rl5, [r7]; cmpb rl5, rl4`).
- POSTCMPEQ (`C166CC_POSTCMPEQ` default on, `ldr_122_prog_ifx`) — in `cond.c`, extends `POSTCMPR` (`v++` / `v--` on a signed word register variable compared with a constant -> `cmpi1`/`cmpd1`) to `==` and `!=` (`i++ != 0x3F` -> `cmpi1 r9, #0x003F; jmpr cc_NE`).
- MKHPKST (`C166CC_MKHPKST` default on, `ldr_122_prog_ifx`) — in `asg.c`, when storing a word RHS already in `r4` through `*(huge_uint16 *)_mkhp(K, seg)` where `K > 15` is a 16-bit constant and `seg` is a word register variable, loads `K` into `r5`, moves `r4 -> r10`, moves `r5 -> r4` and `seg -> r5`, and stores `[r4], r10` under `exts r5, #1`.
- SCRLONG (`C166CC_SCRLONG` default on, `boot_prog_marker_state`) — in `gen.c` and `stmt.c` (`s_compound`), extends block-scoped scratch locals (`SCRLOC`) to 4-byte (`uint32`) variables in a call-free inner block, allocating them in a scratch register pair (`r4:r5`) via `g_lalloc`.
- LMULDIV (`C166CC_LMULDIV` default on, `loader_block_23`) — in `long.c` (`g_ltrunc`) and `asg.c` (skipping `MDST` for `divlu r10`), `(uint16)((uint32)a * K_mul / K_div)` emits inline `mulu` + `divlu r10` (`mov r4, #K_div...; mov r10, r4; mov r2, #K_mul; mulu r5, r2; mov r5, [0xFE0C]; mov r4, [0xFE0E]; mov [0xFE0C], r5; mov [0xFE0E], r4; divlu r10; mov r10, [0xFE0E]`).
- MEMSETLEAF (`C166CC_MEMSETLEAF` default on, `loader_block_36`) — in `gen.c` and `stmt.c` (`memset_inline`), an inline constant-count `memset` (`MEMSETI`) does not mark the enclosing function as having calls (`g->has_calls`), and its count register falls back to `g_alloc` (`r1`) when `r2` is cached.
- TERN0CALL (`C166CC_TERN0CALL` default on, `ldr_36_isr`) — in `expr.c`, a 16-bit ternary whose true arm is a constant and whose false arm is a function call (`cond ? 0: f(...)`) loads the constant as an immediate (`mov r4, #0`) rather than from `ZEROS` (`[0xFF1C]`).
- `#pragma c166cc wload67` (scoped pragma under `C166CC_WLOAD67`, `ldr_36_isr`) — in `stmt.c` and `expr.c` (`wload67_rhs`), extends `WLOAD67` inside a scoped block to indirect byte struct/pointer reads (`p->field` / `*p`) assigned to `r6`/`r7`, loading into scratch `rl4` before `movbz r6/r7, rl4`. Scoped pragma only.

## Open items

Every program-area function is either compiled C or hand-written assembly in `src/ms43/asm/`. The boot sector's remaining assembly is in `src/ms43/boot/asm/`; [src/ms43/boot/README.md](../src/ms43/boot/README.md) lists it. A few long-multiply and constant-propagation shapes are not modelled yet; the functions that need them are hand-written assembly.
