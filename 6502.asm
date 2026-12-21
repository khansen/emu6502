IDEAL
p386n
MODEL flat,C

Ar                      EQU     cl                      ; CL = Accumulator
Xr                      EQU     ch                      ; CH = X register
Yr                      EQU     dl                      ; DL = Y register
Sr                      EQU     dh                      ; DH = Stack pointer

NMI_VECTOR              EQU     0FFFAh
RESET_VECTOR            EQU     0FFFCh
BRK_VECTOR              EQU     0FFFEh
IRQ_VECTOR              EQU     0FFFEh

PPU_CNT_0               EQU     02000h
PPU_CNT_1               EQU     02001h
PPU_STAT                EQU     02002h
SPRITE_MEM_ADDR         EQU     02003h
SPRITE_IO_REG           EQU     02004h
BG_SCROLL_REG           EQU     02005h
PPU_ADDR                EQU     02006h
PPU_IO_REG              EQU     02007h

STACK_6502              EQU     00100h
CARTRIDGE_RAM           EQU     06000h
LOWER_BANK              EQU     08000h
UPPER_BANK              EQU     0C000h

DATASEG

EXTRN   ScanLine:dword
EXTRN   Mirroring:byte
EXTRN   HScroll:byte
EXTRN   VScroll:byte
EXTRN   PRGpointer:dword
EXTRN   CHRpointer:dword
EXTRN   PC:dword
EXTRN   CPUmemory:byte
EXTRN   PPUmemory:byte
EXTRN   SpriteRAM:byte
EXTRN   A:byte
EXTRN   X:byte
EXTRN   Y:byte
EXTRN   S:byte
EXTRN   VRAMaddr:dword
EXTRN   SCROLLflag:byte
EXTRN   VADDRflag:byte
EXTRN   VREADinvalid:byte

align   4

Opcodes         dd BRK
                dd ORA_INDIRECT_X
                dd unused
                dd unused
                dd unused
                dd ORA_ZERO
                dd ASL_ZERO
                dd unused
                dd PHP
                dd ORA_IMMEDIATE
                dd ASL_A
                dd unused
                dd unused
                dd ORA_ABSOLUTE
                dd ASL_ABSOLUTE
                dd unused
                dd BPL                          ; 10h
                dd ORA_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd ORA_ZERO_X
                dd ASL_ZERO_X
                dd unused
                dd CL_C
                dd ORA_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd ORA_ABSOLUTE_X
                dd ASL_ABSOLUTE_X
                dd unused
                dd JSR                          ; 20h
                dd AND_INDIRECT_X
                dd unused
                dd unused
                dd BIT_ZERO
                dd AND_ZERO
                dd ROL_ZERO
                dd unused
                dd PLP
                dd AND_IMMEDIATE
                dd ROL_A
                dd unused
                dd BIT_ABSOLUTE
                dd AND_ABSOLUTE
                dd ROL_ABSOLUTE
                dd unused
                dd BMI                          ; 30h
                dd AND_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd AND_ZERO_X
                dd ROL_ZERO_X
                dd unused
                dd SEC
                dd AND_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd AND_ABSOLUTE_X
                dd ROL_ABSOLUTE_X
                dd unused
                dd RTI                         ; 40h
                dd EOR_INDIRECT_X
                dd unused
                dd unused
                dd unused
                dd EOR_ZERO
                dd LSR_ZERO
                dd unused
                dd PHA
                dd EOR_IMMEDIATE
                dd LSR_A
                dd unused
                dd JMP_ABSOLUTE
                dd EOR_ABSOLUTE
                dd LSR_ABSOLUTE
                dd unused
                dd BVC                          ; 50h
                dd EOR_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd EOR_ZERO_X
                dd LSR_ZERO_X
                dd unused
                dd CL_I
                dd EOR_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd EOR_ABSOLUTE_X
                dd LSR_ABSOLUTE_X
                dd unused
                dd RTS                          ; 60h
                dd ADC_INDIRECT_X
                dd unused
                dd unused
                dd unused
                dd ADC_ZERO
                dd ROR_ZERO
                dd unused
                dd PLA
                dd ADC_IMMEDIATE
                dd ROR_A
                dd unused
                dd JMP_INDIRECT
                dd ADC_ABSOLUTE
                dd ROR_ABSOLUTE
                dd unused
                dd BVS                          ; 70h
                dd ADC_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd ADC_ZERO_X
                dd ROR_ZERO_X
                dd unused
                dd SEI
                dd ADC_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd ADC_ABSOLUTE_X
                dd ROR_ABSOLUTE_X
                dd unused
                dd unused                       ; 80h
                dd STA_INDIRECT_X
                dd unused
                dd unused
                dd STY_ZERO
                dd STA_ZERO
                dd STX_ZERO
                dd unused
                dd DEY
                dd unused
                dd TXA
                dd unused
                dd STY_ABSOLUTE
                dd STA_ABSOLUTE
                dd STX_ABSOLUTE
                dd unused
                dd BCC                          ; 90h
                dd STA_INDIRECT_Y
                dd unused
                dd unused
                dd STY_ZERO_X
                dd STA_ZERO_X
                dd STX_ZERO_Y
                dd unused
                dd TYA
                dd STA_ABSOLUTE_Y
                dd TXS
                dd unused
                dd unused
                dd STA_ABSOLUTE_X
                dd unused
                dd unused
                dd LDY_IMMEDIATE                ; A0h
                dd LDA_INDIRECT_X
                dd LDX_IMMEDIATE
                dd unused
                dd LDY_ZERO
                dd LDA_ZERO
                dd LDX_ZERO
                dd unused
                dd TAY
                dd LDA_IMMEDIATE
                dd TAX
                dd unused
                dd LDY_ABSOLUTE
                dd LDA_ABSOLUTE
                dd LDX_ABSOLUTE
                dd unused
                dd BCS                          ; B0h
                dd LDA_INDIRECT_Y
                dd unused
                dd unused
                dd LDY_ZERO_X
                dd LDA_ZERO_X
                dd LDX_ZERO_Y
                dd unused
                dd CL_V
                dd LDA_ABSOLUTE_Y
                dd TSX
                dd unused
                dd LDY_ABSOLUTE_X
                dd LDA_ABSOLUTE_X
                dd LDX_ABSOLUTE_Y
                dd unused
                dd CPY_IMMEDIATE                ; C0h
                dd CMP_INDIRECT_X
                dd unused
                dd unused
                dd CPY_ZERO
                dd CMP_ZERO
                dd DEC_ZERO
                dd unused
                dd INY
                dd CMP_IMMEDIATE
                dd DEX
                dd unused
                dd CPY_ABSOLUTE
                dd CMP_ABSOLUTE
                dd DEC_ABSOLUTE
                dd unused
                dd BNE                          ; D0h
                dd CMP_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd CMP_ZERO_X
                dd DEC_ZERO_X
                dd unused
                dd CL_D
                dd CMP_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd CMP_ABSOLUTE_X
                dd DEC_ABSOLUTE_X
                dd unused
                dd CPX_IMMEDIATE                ; E0h
                dd SBC_INDIRECT_X
                dd unused
                dd unused
                dd CPX_ZERO
                dd SBC_ZERO
                dd INC_ZERO
                dd unused
                dd INX
                dd SBC_IMMEDIATE
                dd NOP_
                dd unused
                dd CPX_ABSOLUTE
                dd SBC_ABSOLUTE
                dd INC_ABSOLUTE
                dd unused
                dd BEQ                          ; F0h
                dd SBC_INDIRECT_Y
                dd unused
                dd unused
                dd unused
                dd SBC_ZERO_X
                dd INC_ZERO_X
                dd unused
                dd SED
                dd SBC_ABSOLUTE_Y
                dd unused
                dd unused
                dd unused
                dd SBC_ABSOLUTE_X
                dd INC_ABSOLUTE_X
                dd unused

OpCycles        db 7, 6, 2, 2, 2, 3, 5, 2, 3, 2, 2, 2, 2, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
                db 6, 6, 2, 2, 3, 3, 5, 2, 4, 2, 2, 2, 4, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
                db 6, 6, 2, 2, 2, 3, 5, 2, 3, 2, 2, 2, 3, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
                db 6, 6, 2, 2, 2, 3, 5, 2, 4, 2, 2, 2, 5, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
                db 2, 6, 2, 2, 3, 3, 3, 2, 2, 2, 2, 2, 4, 4, 4, 2
                db 2, 6, 2, 2, 4, 4, 4, 2, 2, 5, 2, 2, 2, 5, 2, 2
                db 2, 6, 2, 2, 3, 3, 3, 2, 2, 2, 2, 2, 4, 4, 4, 2
                db 2, 5, 2, 2, 4, 4, 4, 2, 2, 4, 2, 2, 4, 4, 4, 2
                db 2, 6, 2, 2, 3, 3, 5, 2, 2, 2, 2, 2, 4, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
                db 2, 6, 2, 2, 3, 3, 5, 2, 2, 2, 2, 2, 4, 4, 6, 2
                db 2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2

STRUC flags6502
Negative        db 0
Overflow        db 0
Brkflag         db 0
Decimal         db 0
Interrupt       db 0
Zero            db 1
Carry           db 0
ENDS

Flags           flags6502 <>

CODESEG

PUBLIC  Exec6502
PUBLIC  DoNMI6502

MACRO   getc
cmp     ah,[Flags.Carry]
ENDM

PROC    MakeByteFlag

mov     [Flags.Overflow],0
mov     [Flags.Zero],1

mov     [Flags.Negative],al
test    al,01000000b
jz      short @@not_overflow
mov     [Flags.Overflow],1
@@not_overflow:
test    al,00000010b
jz      short @@not_zero
mov     [Flags.Zero],0
@@not_zero:
and     al,00000001b
mov     [Flags.Carry],al
ret
ENDP    MakeByteFlag

PROC    MakeFlagByte
mov     al,00100000b
or      al,[Flags.Carry]
cmp     [Flags.Zero],0
jnz     short @@not_zero
or      al,00000010b
@@not_zero:
mov     bl,[Flags.Negative]
and     bl,10000000b
or      al,bl
mov     bl,[Flags.Overflow]
ror     bl,2
or      al,bl
ret
ENDP    MakeFlagByte

MACRO   BIT6502 AdrMode
AdrMode
mov     al,[CPUmemory + ebx]
mov     bl,al
and     al,Ar
mov     [Flags.Zero],al
mov     [Flags.Negative],bl
and     bl,01000000b
rol     bl,2
mov     [Flags.Overflow],bl
ENDM

MACRO   SHL6502 AdrMode
AdrMode
mov     al,[CPUmemory + ebx]
add     al,al
setczn  al
mov     [CPUmemory + ebx],al
ENDM

MACRO   SHR6502 AdrMode
AdrMode
mov     al,[CPUmemory + ebx]
shr     al,1
setczn  al
mov     [CPUmemory + ebx],al
ENDM

MACRO   ROR6502 AdrMode
AdrMode
getc
mov     al,[CPUmemory + ebx]
rcr     al,1
setczn  al
mov     [CPUmemory + ebx],al
ENDM

MACRO   ROL6502 AdrMode
AdrMode
getc
mov     al,[CPUmemory + ebx]
adc     al,al
setczn  al
mov     [CPUmemory + ebx],al
ENDM

MACRO   perform_adc AdrMode
AdrMode
getc
adc     Ar,[CPUmemory + ebx]
setczn  Ar
seto    [Flags.Overflow]
ENDM

MACRO   perform_sbc AdrMode
AdrMode
getc
cmc
sbb     Ar,[CPUmemory + ebx]
setnczn Ar
seto    [Flags.Overflow]
ENDM

MACRO   inc_dec Inst,AdrMode
AdrMode
mov     al,[CPUmemory + ebx]
Inst    al
setzn   al
mov     [CPUmemory + ebx],al
ENDM

MACRO   LDreg Reg,AdrMode
AdrMode
mov     Reg,[CPUmemory + ebx]
setzn   Reg
ENDM

MACRO   cmp_op Reg,AdrMode
AdrMode
mov     al,Reg
sub     al,[CPUmemory + ebx]
setnczn al
ENDM

MACRO   logic Inst,AdrMode
AdrMode
Inst    Ar,[CPUmemory + ebx]
setzn   Ar
ENDM

MACRO   setzn Reg
mov     [Flags.Zero],Reg
mov     [Flags.Negative],Reg
ENDM

MACRO   setczn Reg
setc    [Flags.Carry]
mov     [Flags.Zero],Reg
mov     [Flags.Negative],Reg
ENDM

MACRO   setnczn Reg
setnc   [Flags.Carry]
mov     [Flags.Zero],Reg
mov     [Flags.Negative],Reg
ENDM

MACRO   zero
mov     bl,[byte ptr esi]
inc     esi
ENDM

MACRO   zero_x
mov     bl,[byte ptr esi]
add     bl,Xr
inc     esi
ENDM

MACRO   zero_y
mov     bl,[byte ptr esi]
add     bl,Yr
inc     esi
ENDM

MACRO   abs_
mov     bx,[word ptr esi]
add     esi,2
ENDM

MACRO   abs_x
mov     bl,Xr
add     bx,[word ptr esi]
add     esi,2
ENDM

MACRO   abs_y
mov     bl,Yr
add     bx,[word ptr esi]
add     esi,2
ENDM

MACRO   ind_x
mov     al,[byte ptr esi]
add     al,Xr
mov     bl,[CPUmemory + eax]
inc     al
mov     bh,[CPUmemory + eax]
inc     esi
ENDM

MACRO   ind_y
mov     al,[byte ptr esi]
mov     bl,[CPUmemory + eax]
inc     al
mov     bh,[CPUmemory + eax]
add     bl,Yr
adc     bh,ah
inc     esi
ENDM

MACRO   CheckCounter
cmp     ebp,0
jg      exec_loop
sub     esi,offset CPUmemory
mov     [PC],esi
mov     [A],Ar
mov     [X],Xr
mov     [Y],Yr
mov     [S],Sr
pop     ebx
pop     edi
pop     esi
pop     ebp
ret
ENDM

PROC    DoNMI6502

push    ebp
push    esi
push    edi
push    ebx

call    MakeFlagByte
xor     ebx,ebx
mov     bl,[S]
mov     [CPUmemory + STACK_6502 + ebx],al                    ;put Processor Status on stack
sub     [S],2
mov     bl,[S]
mov     eax,[PC]
mov     [word ptr CPUmemory + STACK_6502 + ebx],ax           ;put Program Counter on stack
dec     [S]

movzx   esi,[word ptr CPUmemory + NMI_VECTOR]
mov     [PC],esi

pop     ebx
pop     edi
pop     esi
pop     ebp
ret
ENDP    DoNMI6502

;----------------
; Main procedure!
;----------------

PROC    Exec6502

push    ebp
push    esi
push    edi
push    ebx

mov     esi,offset CPUmemory
add     esi,[PC]
mov     Ar,[A]
mov     Xr,[X]
mov     Yr,[Y]
mov     Sr,[S]

xor     eax,eax
mov     ebp,114

mov     ebx,[ScanLine]
cmp     bl,[byte ptr SpriteRAM]
jnz     short exec_loop

or      [CPUmemory + PPU_STAT],01000000b

exec_loop:

mov     al,[byte ptr esi]
inc     esi
xor     ebx,ebx
mov     bl,[OpCycles + eax]
sub     ebp,ebx
jmp     [Opcodes + eax*4]

unused:
; End this scanline through the normal register and stack cleanup.
xor     ebp,ebp
CheckCounter

RTI:
mov     [Flags.Brkflag],0
inc     Sr
mov     bl,Sr
movzx   esi,[word ptr CPUmemory + STACK_6502 + ebx]
add     esi,offset CPUmemory
add     Sr,2
mov     bl,Sr
mov     al,[CPUmemory + STACK_6502 + ebx]
call    MakeByteFlag
CheckCounter

BRK:
call    MakeFlagByte
movzx   ebx,Sr
mov     [CPUmemory + STACK_6502 + ebx],al
sub     Sr,2
mov     bl,Sr
sub     esi,offset CPUmemory
mov     [word ptr CPUmemory + STACK_6502 + ebx],si
dec     Sr
movzx   esi,[word ptr CPUmemory + BRK_VECTOR]
add     esi,offset CPUmemory
mov     [Flags.Brkflag],1
CheckCounter

ADC_IMMEDIATE:
getc
adc     Ar,[byte ptr esi]
setczn  Ar
seto    [Flags.Overflow]
inc     esi
CheckCounter
ADC_ABSOLUTE:
perform_adc abs_
CheckCounter
ADC_ABSOLUTE_X:
perform_adc abs_x
CheckCounter
ADC_ABSOLUTE_Y:
perform_adc abs_y
CheckCounter
ADC_ZERO:
perform_adc zero
CheckCounter
ADC_ZERO_X:
perform_adc zero_x
CheckCounter
ADC_INDIRECT_X:
perform_adc ind_x
CheckCounter
ADC_INDIRECT_Y:
perform_adc ind_y
CheckCounter

SBC_IMMEDIATE:
getc
cmc
sbb     Ar,[byte ptr esi]
setnczn Ar
seto    [Flags.Overflow]
inc     esi
CheckCounter
SBC_ABSOLUTE:
perform_sbc abs_
CheckCounter
SBC_ABSOLUTE_X:
perform_sbc abs_x
CheckCounter
SBC_ABSOLUTE_Y:
perform_sbc abs_y
CheckCounter
SBC_ZERO:
perform_sbc zero
CheckCounter
SBC_ZERO_X:
perform_sbc zero_x
CheckCounter
SBC_INDIRECT_X:
perform_sbc ind_x
CheckCounter
SBC_INDIRECT_Y:
perform_sbc ind_y
CheckCounter

AND_IMMEDIATE:
and     Ar,[byte ptr esi]
setzn   Ar
inc     esi
CheckCounter
AND_ZERO:
logic   and,zero
CheckCounter
AND_ZERO_X:
logic   and,zero_x
CheckCounter
AND_ABSOLUTE:
logic   and,abs_
CheckCounter
AND_ABSOLUTE_X:
logic   and,abs_x
CheckCounter
AND_ABSOLUTE_Y:
logic   and,abs_y
CheckCounter
AND_INDIRECT_X:
logic   and,ind_x
CheckCounter
AND_INDIRECT_Y:
logic   and,ind_y
CheckCounter

ORA_IMMEDIATE:
or      Ar,[byte ptr esi]
setzn   Ar
inc     esi
CheckCounter
ORA_ZERO:
logic   or,zero
CheckCounter
ORA_ZERO_X:
logic   or,zero_x
CheckCounter
ORA_ABSOLUTE:
logic   or,abs_
CheckCounter
ORA_ABSOLUTE_X:
logic   or,abs_x
CheckCounter
ORA_ABSOLUTE_Y:
logic   or,abs_y
CheckCounter
ORA_INDIRECT_X:
logic   or,ind_x
CheckCounter
ORA_INDIRECT_Y:
logic   or,ind_y
CheckCounter

EOR_IMMEDIATE:
xor     Ar,[byte ptr esi]
setzn   Ar
inc     esi
CheckCounter
EOR_ZERO:
logic   xor,zero
CheckCounter
EOR_ZERO_X:
logic   xor,zero_x
CheckCounter
EOR_ABSOLUTE:
logic   xor,abs_
CheckCounter
EOR_ABSOLUTE_X:
logic   xor,abs_x
CheckCounter
EOR_ABSOLUTE_Y:
logic   xor,abs_y
CheckCounter
EOR_INDIRECT_X:
logic   xor,ind_x
CheckCounter
EOR_INDIRECT_Y:
logic   xor,ind_y
CheckCounter

LDA_ZERO:
LDreg   Ar,zero
CheckCounter
LDA_ZERO_X:
LDreg   Ar,zero_x
CheckCounter
LDA_IMMEDIATE:
mov     Ar,[byte ptr esi]
setzn   Ar
inc     esi
CheckCounter
LDX_ZERO:
LDreg   Xr,zero
CheckCounter
LDX_ZERO_Y:
LDreg   Xr,zero_y
CheckCounter
LDX_IMMEDIATE:
mov     Xr,[byte ptr esi]
setzn   Xr
inc     esi
CheckCounter
LDY_ZERO:
LDreg   Yr,zero
CheckCounter
LDY_ZERO_X:
LDreg   Yr,zero_x
CheckCounter
LDY_IMMEDIATE:
mov     Yr,[byte ptr esi]
setzn   Yr
inc     esi
CheckCounter
LDA_ABSOLUTE:
abs_
call    ReadMem
mov     Ar,al
setzn   Ar
CheckCounter
LDA_ABSOLUTE_X:
abs_x
call    ReadMem
mov     Ar,al
setzn   Ar
CheckCounter
LDA_ABSOLUTE_Y:
abs_y
call    ReadMem
mov     Ar,al
setzn   Ar
CheckCounter
LDA_INDIRECT_X:
ind_x
call    ReadMem
mov     Ar,al
setzn   Ar
CheckCounter
LDA_INDIRECT_Y:
ind_y
call    ReadMem
mov     Ar,al
setzn   Ar
CheckCounter
LDX_ABSOLUTE:
abs_
call    ReadMem
mov     Xr,al
setzn   Xr
CheckCounter
LDX_ABSOLUTE_Y:
abs_y
call    ReadMem
mov     Xr,al
setzn   Xr
CheckCounter
LDY_ABSOLUTE:
abs_
call    ReadMem
mov     Yr,al
setzn   Yr
CheckCounter
LDY_ABSOLUTE_X:
abs_x
call    ReadMem
mov     Yr,al
setzn   Yr
CheckCounter
STA_ABSOLUTE:
abs_
mov     al,Ar
call    WriteMem
CheckCounter
STA_ABSOLUTE_X:
abs_x
mov     al,Ar
call    WriteMem
CheckCounter
STA_ABSOLUTE_Y:
abs_y
mov     al,Ar
call    WriteMem
CheckCounter
STA_INDIRECT_X:
ind_x
mov     al,Ar
call    WriteMem
CheckCounter
STA_INDIRECT_Y:
ind_y
mov     al,Ar
call    WriteMem
CheckCounter
STA_ZERO:
zero
mov     [CPUmemory + ebx],Ar
CheckCounter
STA_ZERO_X:
zero_x
mov     [CPUmemory + ebx],Ar
CheckCounter
STX_ZERO:
zero
mov     [CPUmemory + ebx],Xr
CheckCounter
STX_ZERO_Y:
zero_y
mov     [CPUmemory + ebx],Xr
CheckCounter
STX_ABSOLUTE:
abs_
mov     al,Xr
call    WriteMem
CheckCounter
STY_ZERO:
zero
mov     [CPUmemory + ebx],Yr
CheckCounter
STY_ZERO_X:
zero_x
mov     [CPUmemory + ebx],Yr
CheckCounter
STY_ABSOLUTE:
abs_
mov     al,Yr
call    WriteMem
CheckCounter

LSR_A:
shr     Ar,1
setczn  Ar
CheckCounter
LSR_ZERO:
SHR6502 zero
CheckCounter
LSR_ZERO_X:
SHR6502 zero_x
CheckCounter
LSR_ABSOLUTE:
SHR6502 abs_
CheckCounter
LSR_ABSOLUTE_X:
SHR6502 abs_x
CheckCounter

ASL_A:
add     Ar,Ar
setczn  Ar
CheckCounter
ASL_ZERO:
SHL6502 zero
CheckCounter
ASL_ZERO_X:
SHL6502 zero_x
CheckCounter
ASL_ABSOLUTE:
SHL6502 abs_
CheckCounter
ASL_ABSOLUTE_X:
SHL6502 abs_x
CheckCounter

ROL_A:
getc
adc     Ar,Ar
setczn  Ar
CheckCounter
ROL_ZERO:
ROL6502 zero
CheckCounter
ROL_ZERO_X:
ROL6502 zero_x
CheckCounter
ROL_ABSOLUTE:
ROL6502 abs_
CheckCounter
ROL_ABSOLUTE_X:
ROL6502 abs_x
CheckCounter

ROR_A:
getc
rcr     Ar,1
setczn  Ar
CheckCounter
ROR_ZERO:
ROR6502 zero
CheckCounter
ROR_ZERO_X:
ROR6502 zero_x
CheckCounter
ROR_ABSOLUTE:
ROR6502 abs_
CheckCounter
ROR_ABSOLUTE_X:
ROR6502 abs_x
CheckCounter

INC_ZERO:
inc_dec inc,zero
CheckCounter
INC_ZERO_X:
inc_dec inc,zero_x
CheckCounter
INC_ABSOLUTE:
inc_dec inc,abs_
CheckCounter
INC_ABSOLUTE_X:
inc_dec inc,abs_x
CheckCounter
JMP_ABSOLUTE:
movzx   esi,[word ptr esi]
add     esi,offset CPUmemory
CheckCounter
JMP_INDIRECT:
mov     bx,[word ptr esi]
movzx   esi,[word ptr CPUmemory + ebx]
add     esi,offset CPUmemory
CheckCounter
JSR:
push    esi
inc     esi
dec     Sr
mov     bl,Sr
sub     esi,offset CPUmemory
mov     [word ptr CPUmemory + STACK_6502 + ebx],si
dec     Sr
pop     esi
movzx   esi,[word ptr esi]
add     esi,offset CPUmemory
CheckCounter
RTS:
inc     Sr
mov     bl,Sr
movzx   esi,[word ptr CPUmemory + STACK_6502 + ebx]
inc     esi
add     esi,offset CPUmemory
inc     Sr
CheckCounter
BEQ:
inc     esi
cmp     [Flags.Zero],0
je      Test_Branch
CheckCounter
BNE:
inc     esi
cmp     [Flags.Zero],0
jnz     Test_Branch
CheckCounter
BPL:
inc     esi
test    [Flags.Negative],10000000b
jz      Test_Branch
CheckCounter
BMI:
inc     esi
test    [Flags.Negative],10000000b
jnz     Test_Branch
CheckCounter
BCC:
inc     esi
cmp     [Flags.Carry],0
je      Test_Branch
CheckCounter
BCS:
inc     esi
cmp     [Flags.Carry],1
je      Test_Branch
CheckCounter
BVC:
inc     esi
cmp     [Flags.Overflow],0
je      short Test_Branch
CheckCounter
BVS:
inc     esi
cmp     [Flags.Overflow],1
je      short Test_Branch
CheckCounter

Test_Branch:
dec     ebp
movsx   eax,[byte ptr esi-1]
add     esi,eax
xor     eax,eax
CheckCounter

CMP_IMMEDIATE:
mov     al,Ar
sub     al,[byte ptr esi]
setnczn al
inc     esi
CheckCounter
CMP_ZERO:
cmp_op  Ar,zero
CheckCounter
CMP_ZERO_X:
cmp_op  Ar,zero_x
CheckCounter
CMP_ABSOLUTE:
cmp_op  Ar,abs_
CheckCounter
CMP_ABSOLUTE_X:
cmp_op  Ar,abs_x
CheckCounter
CMP_ABSOLUTE_Y:
cmp_op  Ar,abs_y
CheckCounter
CMP_INDIRECT_X:
cmp_op  Ar,ind_x
CheckCounter
CMP_INDIRECT_Y:
cmp_op  Ar,ind_y
CheckCounter
CPX_IMMEDIATE:
mov     al,Xr
sub     al,[byte ptr esi]
setnczn al
inc     esi
CheckCounter
CPX_ZERO:
cmp_op  Xr,zero
CheckCounter
CPX_ABSOLUTE:
cmp_op  Xr,abs_
CheckCounter
CPY_IMMEDIATE:
mov     al,Yr
sub     al,[byte ptr esi]
setnczn al
inc     esi
CheckCounter
CPY_ZERO:
cmp_op  Yr,zero
CheckCounter
CPY_ABSOLUTE:
cmp_op  Yr,abs_
CheckCounter

DEC_ZERO:
inc_dec dec,zero
CheckCounter
DEC_ZERO_X:
inc_dec dec,zero_x
CheckCounter
DEC_ABSOLUTE:
inc_dec dec,abs_
CheckCounter
DEC_ABSOLUTE_X:
inc_dec dec,abs_x
CheckCounter
BIT_ZERO:
BIT6502 zero
CheckCounter
BIT_ABSOLUTE:
BIT6502 abs_
CheckCounter
PHP:
call    MakeFlagByte
mov     bl,Sr
mov     [CPUmemory + STACK_6502 + ebx],al
dec     Sr
CheckCounter
PLP:
inc     Sr
mov     bl,Sr
mov     al,[CPUmemory + STACK_6502 + ebx]
call    MakeByteFlag
CheckCounter
PHA:
mov     bl,Sr
mov     [CPUmemory + STACK_6502 + ebx],Ar
dec     Sr
CheckCounter
PLA:
inc     Sr
mov     bl,Sr
mov     Ar,[CPUmemory + STACK_6502 + ebx]
setzn   Ar
CheckCounter
INX:
inc     Xr
setzn   Xr
CheckCounter
INY:
inc     Yr
setzn   Yr
CheckCounter
DEX:
dec     Xr
setzn   Xr
CheckCounter
DEY:
dec     Yr
setzn   Yr
CheckCounter
TAX:
mov     Xr,Ar
setzn   Xr
CheckCounter
TAY:
mov     Yr,Ar
setzn   Yr
CheckCounter
TXA:
mov     Ar,Xr
setzn   Ar
CheckCounter
TYA:
mov     Ar,Yr
setzn   Ar
CheckCounter
TSX:
mov     Xr,Sr
setzn   Xr
CheckCounter
TXS:
mov     Sr,Xr
CheckCounter
CL_C:
mov     [Flags.Carry],0
CheckCounter
CL_D:
mov     [Flags.Decimal],0
CheckCounter
CL_I:
mov     [Flags.Interrupt],0
CheckCounter
CL_V:
mov     [Flags.Overflow],0
CheckCounter
SEC:
mov     [Flags.Carry],1
CheckCounter
SED:
mov     [Flags.Decimal],1
CheckCounter
SEI:
mov     [Flags.Interrupt],1
CheckCounter
NOP_:
CheckCounter

ENDP    Exec6502

align   4

_2000h_Regs     dd WRITE_PPUCNT0
                dd WRITE_PPUCNT1
                dd WRITE_PPUSTAT
                dd WRITE_SPRADDR
                dd SPRITE_INPUT
                dd BG_SCROLL
                dd SET_PPU_ADDR
                dd WRITE_VRAM

_4000h_Regs     dd PULSE_1_CNT0
                dd PULSE_1_CNT1
                dd PULSE_1_FREQ0
                dd PULSE_1_FREQ1
                dd PULSE_2_CNT0
                dd PULSE_2_CNT1
                dd PULSE_2_FREQ0
                dd PULSE_2_FREQ1
                dd TRIANGLE_CNT0
                dd TRIANGLE_CNT1
                dd TRIANGLE_FREQ0
                dd TRIANGLE_FREQ1
                dd NOISE_CNT0
                dd NOISE_CNT1
                dd NOISE_FREQ0
                dd NOISE_FREQ1
                dd DMC_CNT
                dd DMC_VOLUME
                dd DMC_ADDRESS
                dd DMC_DATA_LENGTH
                dd SPRITE_DMA
                dd SND_STAT
                dd WRITE_JOYPAD0
                dd WRITE_JOYPAD1

;*****************************************************************************
;******************************** READ MEMORY ********************************
;*****************************************************************************

PROC    ReadMem

cmp     ebx,2000h
jb      @@READ_CPURAM
cmp     ebx,4000h
jb      @@READ_2000h_REGS
cmp     ebx,5000h
jb      @@READ_4000h_REGS
cmp     ebx,8000h
jb      @@READ_WRAM

mov     al,[CPUmemory + ebx]   ; PRG-ROM
ret

@@READ_WRAM:
mov     al,[CPUmemory + ebx]   ; Read WRAM/PRG-ROM
ret

@@READ_CPURAM:
and     ebx,7FFh                ; Mirror RAM
mov     al,[CPUmemory + ebx]
ret

@@READ_2000h_REGS:
and     ebx,07h
cmp     ebx,2
je      @@READ_PPUSTAT
cmp     ebx,4
je      @@READ_SPRITE_RAM
cmp     ebx,7
je      @@READ_VRAM

mov     al,[CPUmemory + ebx]
ret

@@READ_PPUSTAT:
mov     al,[CPUmemory + PPU_STAT]
and     [CPUmemory + PPU_STAT],01111111b
mov     [SCROLLflag],0
ret

@@READ_SPRITE_RAM:
xor     ebx,ebx
mov     bl,[CPUmemory + SPRITE_MEM_ADDR]
mov     al,[SpriteRAM + ebx]
inc     bl
mov     [CPUmemory + SPRITE_MEM_ADDR],bl
ret

@@READ_VRAM:
cmp     [VREADinvalid],0
je      @@dont_read
mov     ebx,[VRAMaddr]
mov     al,[PPUmemory + ebx]
inc     [VRAMaddr]
test    [CPUmemory + PPU_CNT_0],00000100b
jz      return
add     [VRAMaddr],31
ret
@@dont_read:
mov     [VREADinvalid],1
ret

@@READ_4000h_REGS:
xor     bh,bh
cmp     bl,17h
ja      return
cmp     ebx,16h
je      @@READ_JOYPAD_0
cmp     ebx,17h
je      @@READ_JOYPAD_1

mov     al,[CPUmemory + ebx]
ret

@@READ_JOYPAD_0:
; cmp     [input_device_0],1
; je      @@read_gamepad_0
;
; mov     al,[JoyRead]
; and     al,00000111b
; mov     al,[Keys + eax]
; mov     al,[Keyboard + eax]
; inc     [JoyRead]
ret

; @@read_gamepad_0:
; push    cx
; mov     cl,[JoyRead]
; and     cl,00000111b
; mov     al,[JoyStat]
; ror     al,cl
; and     al,1
; pop     cx
; inc     [JoyRead]
; ret

@@READ_JOYPAD_1:
; mov     al,[JoyRead2]
; and     al,00000111b
; mov     al,[Keys2 + eax]
; mov     al,[Keyboard + eax]
; inc     [JoyRead2]
ret

ENDP    ReadMem

;*****************************************************************************
;******************************** WRITE MEMORY *******************************
;*****************************************************************************

PROC    WriteMem

cmp     ebx,2000h
jb      @@WRITE_CPURAM
cmp     ebx,4000h
jb      @@WRITE_2000h_REGS
cmp     ebx,5000h
jb      @@WRITE_4000h_REGS
cmp     ebx,8000h
jb      @@WRITE_WRAM
ret

@@WRITE_CPURAM:
and     ebx,7FFh                ; Mirror RAM
mov     [CPUmemory + ebx],al
ret

@@WRITE_WRAM:
mov     [CPUmemory + ebx],al
ret

;************************** WRITE TO 2000h-2007h *****************************

@@WRITE_2000h_REGS:
and     ebx,7
jmp     [_2000h_Regs + ebx*4]

WRITE_PPUCNT0:
mov     [CPUmemory + PPU_CNT_0],al
ret

WRITE_PPUCNT1:
mov     [CPUmemory + PPU_CNT_1],al
ret

WRITE_PPUSTAT:
mov     [CPUmemory + PPU_STAT],al
ret

WRITE_SPRADDR:
mov     [CPUmemory + SPRITE_MEM_ADDR],al
ret

SPRITE_INPUT:
mov     bl,[CPUmemory + SPRITE_MEM_ADDR]
mov     [SpriteRAM + ebx],al
inc     bl
mov     [CPUmemory + SPRITE_MEM_ADDR],bl
ret

BG_SCROLL:
xor     [SCROLLflag],1
jz      short __2nd
mov     [HScroll],al
ret
__2nd:
mov     [VScroll],al
ret

SET_PPU_ADDR:
xor     [VADDRflag],1
jz      short _2nd
mov     [byte ptr VRAMaddr+1],al
mov     [VREADinvalid],0
ret
_2nd:
mov     [byte ptr VRAMaddr],al
mov     ebx,[VRAMaddr]
call    MAP_PPU
mov     [VRAMaddr],ebx
ret

WRITE_VRAM:
mov     ebx,[VRAMaddr]
cmp     bh,3Fh
je      WRITE_PAL
mov     [PPUmemory + ebx],al
inc     [VRAMaddr]
test    [CPUmemory + PPU_CNT_0],00000100b
jz      return
add     [VRAMaddr],31
ret

;************************** WRITE TO 4000h-4017h *****************************

@@WRITE_4000h_REGS:
xor     bh,bh
cmp     bl,17h                          ; if above 4017h, ignore write
ja      return
jmp     [_4000h_Regs + ebx*4]

PULSE_1_CNT0:
mov     [CPUmemory + 4000h],al
ret

PULSE_1_CNT1:
mov     [CPUmemory + 4001h],al
ret

PULSE_1_FREQ0:
mov     [CPUmemory + 4002h],al
ret

PULSE_1_FREQ1:
mov     [CPUmemory + 4003h],al
ret

PULSE_2_CNT0:
mov     [CPUmemory + 4004h],al
ret

PULSE_2_CNT1:
mov     [CPUmemory + 4005h],al
ret

PULSE_2_FREQ0:
mov     [CPUmemory + 4006h],al
ret

PULSE_2_FREQ1:
mov     [CPUmemory + 4007h],al
ret

TRIANGLE_CNT0:
mov     [CPUmemory + 4008h],al
ret

TRIANGLE_CNT1:
mov     [CPUmemory + 4009h],al
ret

TRIANGLE_FREQ0:
mov     [CPUmemory + 400Ah],al
ret

TRIANGLE_FREQ1:
mov     [CPUmemory + 400Bh],al
ret

NOISE_CNT0:
mov     [CPUmemory + 400Ch],al
ret

NOISE_CNT1:
mov     [CPUmemory + 400Dh],al
ret

NOISE_FREQ0:
mov     [CPUmemory + 400Eh],al
ret

NOISE_FREQ1:
mov     [CPUmemory + 400Fh],al
ret

DMC_CNT:
mov     [CPUmemory + 4010h],al
ret

DMC_VOLUME:
mov     [CPUmemory + 4011h],al
ret

DMC_ADDRESS:
mov     [CPUmemory + 4012h],al
ret

DMC_DATA_LENGTH:
mov     [CPUmemory + 4013h],al
ret

SPRITE_DMA:
mov     bh,al
xor     bl,bl
push    eax ecx esi
mov     esi,offset CPUmemory
add     esi,ebx
mov     edi,offset SpriteRAM
mov     ecx,256/4
rep     movsd
pop     esi ecx eax
ret

SND_STAT:
mov     [CPUmemory + 4015h],al
ret

WRITE_JOYPAD0:
; mov     [JoyRead],0
ret

WRITE_JOYPAD1:
; mov     [JoyRead2],0
ret

ENDP    WriteMem

WRITE_PAL:
mov     [PPUmemory + ebx],al
inc     [VRAMaddr]
ret

PROC    MAP_PPU NEAR
and     bh,3Fh
cmp     bh,3Fh
je      short @@10
cmp     bh,24h
jb      short @@10
cmp     [Mirroring],0
je      short HORIZONTAL_MIRROR
and     bh,11110111b
ret
HORIZONTAL_MIRROR:
and     bh,11111011b
@@10:
ret
ENDP    MAP_PPU

return:
ret

END
