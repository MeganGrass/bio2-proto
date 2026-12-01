# Resident Evil 2 Prototype (1996.11.06)
# Complete Decompilation (MIPS R3000A ASM -> C)
#
# Sony PlayStation (1994)
# PSX.EXE
#
# D:\Bio2\prog\ASM.S
#

# the code is in .rdata

# Desld is a streamed LZ-style decompressor. Desld_init starts a stream. Desld_proc decodes the
# 0x400-byte window at the start of the scratchpad and returns 0 when it needs the next window, or
# 0xFFFF at the end marker. memcpy16 is also here
#
# the output goes straight to RAM and doubles as the dictionary: a back-reference copies bytes
# already written, up to 2048 back. a window can end in the middle of a token or of a literal run,
# so Desld_proc stores which step comes next and resumes there on the next call

# Desld state block, at a fixed RAM address (the 64 bytes just below BG_TIM_BUF, the output
# buffer MAIN.C uses). its words, in order:
#   dst         output cursor
#   (1 word)    not used here
#   src         input cursor (also holds the match source across a refill, state 12)
#   (1 word)    cleared by Desld_init, not read here
#   state       byte offset into Desld_resume_tbl
#   pending     control byte (state 4) or literal bytes still to copy (state 8)
#   end         end of the input window
#   copy_base   address of Desld_copy
#   (8 words)   s0 - s7 of the caller
    .equ    DESLD_ST,0x801A57C0
# the input window is the scratchpad
    .equ    SCRATCH_HI,0x1F80
    .equ    DESLD_WINDOW,0x400

    .set    noreorder
    .set    noat

    .rdata

# Desld_init(dst a0). starts a stream: the input begins 6 bytes into the first window
    .globl  Desld_init
Desld_init:
    li      $8,DESLD_ST
    sw      $4,0x0($8)              # dst
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    addiu   $10,$9,0x6
    sw      $10,0x8($8)             # src
    addiu   $10,$9,DESLD_WINDOW
    sw      $10,0x18($8)            # end
    lui     $10,Desld_copy>>16
    ori     $10,$10,Desld_copy&0xffff
    sw      $10,0x1c($8)            # copy_base
    sw      $0,0x10($8)             # state = start
    jr      $31
    sw      $0,0xc($8)

# int Desld_proc(void). decodes the current 0x400-byte window. returns 0 when it needs the
# next one and 0xFFFF at the end marker. includes the resume table and the token decoder
#
# registers: t0 DESLD_ST, t1 input cursor, t2 input end, t3 output cursor, s3 Desld_copy,
# s4 control byte or count, s5 copy source, s1 0xFFFFFF00, s2 copy block size (32), s6 the
# return address. t4 - t7 and s0 are scratch. the jal calls inside change ra, so the exits first
# call Desld_restore, which puts the return address in t7, and then "jr t7"
#
# tokens (control byte c, followed by its other bytes):
#   bit 4 clear   back-reference. off = ((c & 0xE0) << 3) | next byte (0 - 2047), source =
#                 dst + off - 2048, so 2048 - off bytes back (1 - 2048). length =
#                 (c & 0xF) + 3 (3 - 17); when the low nibble is 15 one more byte, after the
#                 offset byte, is added to it (18 - 273). a length above the distance
#                 repeats the last bytes
#   bit 4 set     literal run: that many input bytes follow, copied as they are. the length is
#                 16 - (c & 0xF) (1 - 15); when that is 16 (low nibble 0) the next byte is
#                 added to it (16 - 271). bits 5 - 7 are not used
#   c == 0xFF     end of stream (in place of the 1-byte run that c would otherwise be)
    .globl  Desld_proc
Desld_proc:
    li      $8,DESLD_ST
    lw      $11,0x0($8)             # dst
    sw      $16,0x20($8)
    sw      $17,0x24($8)
    sw      $18,0x28($8)
    sw      $19,0x2c($8)
    sw      $20,0x30($8)
    sw      $21,0x34($8)
    sw      $22,0x38($8)
    sw      $23,0x3c($8)
    lw      $19,0x1c($8)            # copy_base
    addu    $22,$0,$31              # s6 = return address
    addiu   $18,$0,0x20
    lw      $10,0x18($8)            # end
    lw      $12,0x10($8)            # state
    lui     $13,Desld_resume_tbl>>16
    ori     $13,$13,Desld_resume_tbl&0xffff
    addu    $13,$12,$13
    lw      $12,0x0($13)
    nop
    jr      $12
    addiu   $17,$0,-256             # s1 = 0xFFFFFF00

# indexed by state
Desld_resume_tbl:
    .word   Desld_st_start          # 0
    .word   Desld_st_short_tail     # 4:  the offset byte is in the new window
    .word   Desld_st_lit_tail       # 8:  part of a literal run is left
    .word   Desld_st_match_len      # 12: the extra match length byte is in the new window
    .word   Desld_st_long_len       # 16: the extra literal length byte is in the new window

Desld_st_start:
    lw      $9,0x8($8)              # src
    lw      $11,0x0($8)             # dst
Desld_token:
    lbu     $20,0x0($9)
    addiu   $9,$9,0x1
    andi    $13,$20,0x10
    bne     $13,$0,Desld_not_match
    nop
    bne     $9,$10,Desld_offset
    nop
    # the window ends between the control byte and the offset byte
    sw      $20,0x14($8)            # pending = control byte
    jal     Desld_restore_s1
    addiu   $13,$0,0x4
    sw      $13,0x10($8)            # state = short tail
    sw      $11,0x0($8)
    jr      $15
    addiu   $2,$0,0x0
Desld_not_match:
    addiu   $12,$0,0xff
    bne     $20,$12,Desld_literal
    nop
    # end of stream: return 0xFFFF
    ori     $1,$0,0xffff
    add     $2,$0,$1                # v0 = 0xFFFF
    jal     Desld_restore
    lw      $17,0x24($8)            # s1 too, restored on the way into the call
    # a second "add $2,$0,0xffff" is written out as its two instructions: only the ori, which
    # follows the jr, runs, and v0 already holds the value
    jr      $15
    ori     $1,$0,0xffff
    add     $2,$0,$1                # never reached

Desld_st_match_len:
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    lw      $21,0x8($8)             # the saved match source
    lw      $11,0x0($8)
    j       Desld_match_extra
    addiu   $20,$0,0xf

Desld_st_short_tail:
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    lw      $11,0x0($8)
    lw      $20,0x14($8)            # control byte
Desld_offset:
    lbu     $13,0x0($9)             # low 8 bits of off
    andi    $12,$20,0xe0            # bits 5-7 of c: the top 3 bits of off
    or      $12,$12,$17             # set every bit above them
    sll     $12,$12,0x3
    or      $13,$12,$13             # off - 2048, sign-extended
    addu    $21,$11,$13             # match source
    andi    $20,$20,0xf
    sltiu   $15,$20,0xf             # 0 when an extra length byte follows
    bne     $0,$15,Desld_match_copy
    addiu   $9,$9,0x1               # past the offset byte, on both paths
    bne     $9,$10,Desld_match_extra
    nop
    sw      $21,0x8($8)             # keep the match source in src
    jal     Desld_restore_s1
    addiu   $13,$0,0xc
    sw      $13,0x10($8)            # state = match length
    sw      $11,0x0($8)
    jr      $15
    addiu   $2,$0,0x0
Desld_match_extra:
    lbu     $13,0x0($9)
    addiu   $9,$9,0x1
    addu    $20,$13,$20
Desld_match_copy:
    jal     Desld_copy_run
    addiu   $20,$20,0x3             # shortest match
    bne     $9,$10,Desld_token
    nop
    # the window ends between two tokens
    sw      $0,0x10($8)             # state = start
    sw      $11,0x0($8)
    jal     Desld_restore_s1
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    sw      $9,0x8($8)              # src = start of the window
    jr      $15
    addiu   $2,$0,0x0

Desld_st_long_len:
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    addiu   $21,$9,0x1              # overwritten before it is used
    lw      $11,0x0($8)
    j       Desld_lit_extra
    addiu   $20,$0,0x10

Desld_st_lit_tail:
    lw      $11,0x0($8)
    lw      $20,0x14($8)            # bytes left
    lui     $9,SCRATCH_HI
    j       Desld_lit_copy
    ori     $9,$9,0x0

Desld_literal:
    # (((c | 0xFFE0) ^ 0xFFFF) + 1) = 32 - (c & 0x1F) = 16 - (c & 0xF), bit 4 being set
    ori     $20,$20,0xffe0
    xori    $20,$20,0xffff
    addiu   $20,$20,0x1
    addiu   $12,$20,-0x10
    bne     $12,$0,Desld_lit_run
    nop
    bne     $9,$10,Desld_lit_extra
    nop
    jal     Desld_restore_s1
    sw      $11,0x0($8)
    addiu   $11,$0,0x10             # dst is saved: t3 is free to hold the state
    sw      $11,0x10($8)            # state = long length
    jr      $15
    addiu   $2,$0,0x0
Desld_lit_extra:
    lbu     $13,0x0($9)
    addiu   $9,$9,0x1
    addu    $20,$20,$13
Desld_lit_run:
    addu    $12,$20,$9              # input position after the run
    subu    $13,$12,$10
    blez    $13,Desld_lit_copy      # the whole run is in this window
    subu    $12,$12,$10             # bytes that are in the next window
    sw      $12,0x14($8)            # pending = bytes left
    subu    $20,$10,$9              # bytes that are in this one
    beq     $10,$9,Desld_lit_split
    add     $21,$9,$0
    jal     Desld_copy_run
    nop
Desld_lit_split:
    jal     Desld_restore_s1
    addiu   $12,$0,0x8
    sw      $12,0x10($8)            # state = literal tail
    sw      $11,0x0($8)
    jr      $15
    addiu   $2,$0,0x0
Desld_lit_copy:
    jal     Desld_copy_run
    add     $21,$9,$0
    addu    $9,$9,$20
    beq     $9,$10,Desld_lit_window_end
    sw      $0,0x10($8)             # state = start, on both paths
    j       Desld_token
    nop
    sw      $0,0x10($8)             # never reached
Desld_lit_window_end:
    sw      $11,0x0($8)
    jal     Desld_restore_s1
    lui     $9,SCRATCH_HI
    ori     $9,$9,0x0
    sw      $9,0x8($8)              # src = start of the window
    jr      $15
    addiu   $2,$0,0x0

# restores s1 and falls through into Desld_restore. called with jal by Desld_proc
    .globl  Desld_restore_s1
Desld_restore_s1:
    lw      $17,0x24($8)

# sets t7 to Desld_proc's return address (s6), then restores s0 and s2 - s7. Desld_proc
# returns to its caller with "jr t7"
    .globl  Desld_restore
Desld_restore:
    addu    $15,$0,$22
    lw      $16,0x20($8)
    lw      $18,0x28($8)
    lw      $19,0x2c($8)
    lw      $20,0x30($8)
    lw      $21,0x34($8)
    lw      $22,0x38($8)
    jr      $31
    lw      $23,0x3c($8)

# copies s4 bytes from s5 to t3 and advances both; s4 itself is kept. each pass copies
# t4 = min(s0, 32) bytes by jumping into Desld_copy past the first t6 = 32 - t4 byte
# copies (12 code bytes each), with s5 and t3 moved back by t6 so that the offsets in the
# remaining ones reach the right bytes: an unrolled loop entered part way (as in Duff's device).
# the copy is forward, byte by byte, so a source that overlaps the destination repeats it
    .globl  Desld_copy_run
Desld_copy_run:
    addu    $16,$20,$0
Desld_copy_pass:
    addu    $12,$16,$0
    subu    $14,$12,$18
    bltz    $14,Desld_copy_enter
    subu    $14,$18,$12             # runs with the branch: t6 = 32 - t4, replaced below if s0 >= 32
    addiu   $14,$0,0x0
    addiu   $12,$18,0x0
Desld_copy_enter:
    sll     $15,$14,0x3
    sll     $13,$14,0x2
    addu    $15,$15,$13             # t6 * 12
    addu    $15,$19,$15
    subu    $21,$21,$14
    jr      $15
    subu    $11,$11,$14

# 32 byte copies, entered at a computed offset
    .globl  Desld_copy
Desld_copy:
    lbu     $13,0x0($21)
    nop
    sb      $13,0x0($11)
    lbu     $13,0x1($21)
    nop
    sb      $13,0x1($11)
    lbu     $13,0x2($21)
    nop
    sb      $13,0x2($11)
    lbu     $13,0x3($21)
    nop
    sb      $13,0x3($11)
    lbu     $13,0x4($21)
    nop
    sb      $13,0x4($11)
    lbu     $13,0x5($21)
    nop
    sb      $13,0x5($11)
    lbu     $13,0x6($21)
    nop
    sb      $13,0x6($11)
    lbu     $13,0x7($21)
    nop
    sb      $13,0x7($11)
    lbu     $13,0x8($21)
    nop
    sb      $13,0x8($11)
    lbu     $13,0x9($21)
    nop
    sb      $13,0x9($11)
    lbu     $13,0xa($21)
    nop
    sb      $13,0xa($11)
    lbu     $13,0xb($21)
    nop
    sb      $13,0xb($11)
    lbu     $13,0xc($21)
    nop
    sb      $13,0xc($11)
    lbu     $13,0xd($21)
    nop
    sb      $13,0xd($11)
    lbu     $13,0xe($21)
    nop
    sb      $13,0xe($11)
    lbu     $13,0xf($21)
    nop
    sb      $13,0xf($11)
    lbu     $13,0x10($21)
    nop
    sb      $13,0x10($11)
    lbu     $13,0x11($21)
    nop
    sb      $13,0x11($11)
    lbu     $13,0x12($21)
    nop
    sb      $13,0x12($11)
    lbu     $13,0x13($21)
    nop
    sb      $13,0x13($11)
    lbu     $13,0x14($21)
    nop
    sb      $13,0x14($11)
    lbu     $13,0x15($21)
    nop
    sb      $13,0x15($11)
    lbu     $13,0x16($21)
    nop
    sb      $13,0x16($11)
    lbu     $13,0x17($21)
    nop
    sb      $13,0x17($11)
    lbu     $13,0x18($21)
    nop
    sb      $13,0x18($11)
    lbu     $13,0x19($21)
    nop
    sb      $13,0x19($11)
    lbu     $13,0x1a($21)
    nop
    sb      $13,0x1a($11)
    lbu     $13,0x1b($21)
    nop
    sb      $13,0x1b($11)
    lbu     $13,0x1c($21)
    nop
    sb      $13,0x1c($11)
    lbu     $13,0x1d($21)
    nop
    sb      $13,0x1d($11)
    lbu     $13,0x1e($21)
    nop
    sb      $13,0x1e($11)
    lbu     $13,0x1f($21)
    nop
    sb      $13,0x1f($11)
    # s5 and t3 were t6 short during the copies: both end t4 past where the pass began
    addu    $21,$21,$14
    addu    $21,$21,$12
    addu    $11,$11,$12
    subu    $16,$16,$12
    bne     $16,$0,Desld_copy_pass
    addu    $11,$11,$14
    jr      $31
    nop

# memcpy16(dst a0, src a1, size a2 in bytes). copies four words per pass until the source
# pointer reaches src + size. the test follows the copy: at least 16 bytes are copied
    .globl  memcpy16
memcpy16:
    addu    $6,$5,$6                # end of the source
memcpy16_loop:
    lw      $8,0x0($5)
    lw      $9,0x4($5)
    lw      $10,0x8($5)
    lw      $11,0xc($5)
    sw      $8,0x0($4)
    addiu   $5,$5,0x10
    sw      $9,0x4($4)
    sw      $10,0x8($4)
    sw      $11,0xc($4)
    sltu    $2,$5,$6
    bne     $2,$0,memcpy16_loop
    addiu   $4,$4,0x10
    jr      $31
    nop
