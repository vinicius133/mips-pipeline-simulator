.text
.globl main

main:
    ADD $t0, $t1, $t2
    SUB $t3, $t0, $t4
    ADD $t5, $t3, $t6
    SUB $t7, $t3, $t8
    LW  $s0, 8($s1)
    SW  $s0, 12($s1)
    BEQ $zero, $zero, FIM
    ADD $a0, $a1, $a2
    SUB $a3, $a0, $a1
FIM: ADD $v0, $v1, $t0