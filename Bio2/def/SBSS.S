# Resident Evil 2 Prototype (1996.11.06)
# Complete Decompilation (MIPS R3000A ASM -> C)
#
# Sony PlayStation (1994)
# PSX.EXE
#
# D:\Bio2\def\SBSS.S
#

# __sbss_obj is the address of .sbss, which the last word of MEM_OVL.C (Sbss_adr) holds. the linker of
# this executable does not define the symbol itself
#
# this object has no bytes. it defines the label at offset 0 of a .sbss contribution of size 0, and
# makefile.link includes it ahead of every object that has .sbss, so the label is the start of .sbss

    .section .sbss
    .globl  __sbss_obj
__sbss_obj:
