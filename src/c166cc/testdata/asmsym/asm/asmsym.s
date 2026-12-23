; .swtab and label immediates of hand-written assembly (cc_asm_symbols): the table words and the base operand come
; from labels and the table name, `mov r1, #LABEL` loads a label's segment offset, [d_XXXXX] is a constant's near address,
; #LABEL may name a label of another unit of the same file (t_6E07E: a later one), and RAM words, bits and SFRs are
; written by name ([x_E46A], [tst_word] from asmsym.h, [T1], b_FD70_12); #CC15 is an SFR's address as a value,
; [MDL+1] the high byte of a named word. `jmps` / `calls` take a label of the file or a function (f_XXXXX) by name.
; `extp #NAME, #n` is the page of a named object, and in the n instructions it covers a memory operand [rN+#NAME] is
; its offset in that page, while an immediate #NAME stays the near address.
f_6E000:    ; 430069: 0x6E000
    movbz r0, rl3
    add r0, r0
    mov r0, [r0+#d_6E040]
    jmpi cc_UC, [r0]
t_6E00A:
    mov r1, #t_6E014
    reti
t_6E010:
    mov r1, #t_6E00A
t_6E014:
    reti
    mov r3, #t_6E07E
    jmps t_6E014
    calls t_6E07E
    calls f_3FC62
.swtab d_6E040
    .dw t_6E00A, t_6E010
    .dw t_6E014
.endswtab
f_6E050:    ; 430069: 0x6E050
    mov r4, [d_6E040]
    movb rl0, [r4+#d_6E041]
    mov r2, #t_6E010
    ret
f_6E060:    ; 430069: 0x6E060
    mov r0, [x_E46A]
    mov [tst_word], r0
    add r0, [T1]
    movb rl0, [i_FB96]
    mov r1, [r0+#x_E5EC]
    bset b_FD70_12
    bmov b_FD72_8, b_FD70_7
    jnb b_FDD4_0, t_6E07E
t_6E07E:
    mov r2, #CC15
    movb rl3, [MDL+1]
    extp #d_6E040, #2
    mov r4, [r4+#d_6E040]
    mov r5, #d_6E040
    mov r5, #d_6E040
    bfldh i_FDDE, #0x7A, #0x53
    bfldl i_FD70, #0x0F, #0x01
    ret
