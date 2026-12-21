//---------------------------------------------------------------------------
#include <vcl.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloc.h>
#pragma hdrstop

#include "emu6502.h"
#include "emulog.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;

void *ROMpointer;
FILE *nesfile;
char *PRGpointer;
char *CHRpointer;

bool    SCROLLflag = 0;
bool    VADDRflag = 0;
bool    VREADinvalid = true;
bool    ROMloaded = false;

//---------------------------------------------------------------------------
// Variables

unsigned char   HScroll         =   0x00;
unsigned char   VScroll         =   0x00;
unsigned int    ScanLine        =   0x00;
unsigned char   A               =   0x00;
unsigned char   X               =   0x00;
unsigned char   Y               =   0x00;
unsigned char   S               =   0xFF;
unsigned int    PC              =   0x0000;

unsigned char   CPUstatus       =   0;
unsigned int    CPUaddr         =   0;
unsigned int    SPRaddr         =   0;
unsigned int    VRAMaddr        =   0;
unsigned char   OpCode          =   0;
unsigned char   OpCycles        =   0;
unsigned char   OpLength        =   0;
unsigned int    TotalCycles     =   0;

unsigned char   PRGcount        =   0;
unsigned char   CHRcount        =   0;
unsigned char   Mapper          =   0;

unsigned char   temp            =   0x00;

unsigned char   CPUmemory[0x10000];
unsigned char   PPUmemory[0x4000];
unsigned char   SpriteRAM[0x100];
unsigned char   TilePatterns[0x10000 * 8];

char textbuffer[128];
char romfilename[256];
char NESheader[16];

//---------------------------------------------------------------------------
// Lookup-table containing length of all opcodes

char    OpLenList[0x100]    =   {
    1, 2, 1, 2, 1, 2, 2, 2, 1, 2, 1, 2, 1, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3,
    3, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3,
    1, 2, 1, 2, 1, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3,
    1, 2, 1, 2, 1, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3,
    1, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 2, 2, 2, 2, 1, 3, 1, 3, 3, 3, 3, 3,
    2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 2, 2, 2, 2, 1, 3, 1, 3, 3, 3, 3, 3,
    2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3,
    2, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 2, 3, 3, 3, 3,
    2, 2, 1, 2, 1, 2, 2, 2, 1, 3, 1, 3, 1, 3, 3, 3
    };

//---------------------------------------------------------------------------
// Lookup-table containing cycles of all opcodes

char    OpCycleList[0x100]  =   {
    7, 6, 2, 2, 2, 3, 5, 2, 3, 2, 2, 2, 2, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2,
    6, 6, 2, 2, 3, 3, 5, 2, 4, 2, 2, 2, 4, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2,
    6, 6, 2, 2, 2, 3, 5, 2, 3, 2, 2, 2, 3, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2,
    6, 6, 2, 2, 2, 3, 5, 2, 4, 2, 2, 2, 5, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2,
    2, 6, 2, 2, 3, 3, 3, 2, 2, 2, 2, 2, 4, 4, 4, 2,
    2, 6, 2, 2, 4, 4, 4, 2, 2, 5, 2, 2, 2, 5, 2, 2,
    2, 6, 2, 2, 3, 3, 3, 2, 2, 2, 2, 2, 4, 4, 4, 2,
    2, 5, 2, 2, 4, 4, 4, 2, 2, 4, 2, 2, 4, 4, 4, 2,
    2, 6, 2, 2, 3, 3, 5, 2, 2, 2, 2, 2, 4, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2,
    2, 6, 2, 2, 3, 3, 5, 2, 2, 2, 2, 2, 4, 4, 6, 2,
    2, 5, 2, 2, 2, 4, 6, 2, 2, 4, 2, 2, 2, 4, 7, 2
    };

//---------------------------------------------------------------------------
// Flag managing

struct FlagStruct
    {
    bool    CarryFlag;
    bool    BrkFlag;
    bool    IntFlag;
    bool    DecFlag;
    bool    OverFlag;
    char    SignFlag;
    char    ZeroFlag;
    };

FlagStruct  Flags6502;

inline void MakeFlagsByte(void)
{
    CPUstatus = 0x00;
    CPUstatus |= Flags6502.CarryFlag;
    CPUstatus |= (Flags6502.SignFlag & 0x80);
    CPUstatus |= (Flags6502.OverFlag << 6);
    CPUstatus |= (Flags6502.BrkFlag << 4);
    CPUstatus |= (Flags6502.DecFlag << 3);
    CPUstatus |= (Flags6502.IntFlag << 2);
    if (Flags6502.ZeroFlag == 0x00) CPUstatus |= 0x02;
}

inline void MakeByteFlags(void)
{
    Flags6502.SignFlag = CPUstatus;
    Flags6502.CarryFlag = (CPUstatus & 1);
    Flags6502.OverFlag = ((CPUstatus >> 6) & 1);
    Flags6502.BrkFlag = ((CPUstatus >> 4) & 1);
    Flags6502.DecFlag = ((CPUstatus >> 3) & 1);
    Flags6502.IntFlag = ((CPUstatus >> 2) & 1);
    if ((CPUstatus & 0x02) == 2)
        Flags6502.ZeroFlag = 0x00;
    else
        Flags6502.ZeroFlag = 0xFF;
}

//---------------------------------------------------------------------------
// 6502 addressing modes

inline void ADZeroPage(void)
{
    CPUaddr = (unsigned char) CPUmemory[PC++];
}

inline void ADZeroPageX(void)
{
    CPUaddr = (unsigned char) CPUmemory[PC++];
    CPUaddr += (unsigned char) X;
}

inline void ADZeroPageY(void)
{
    CPUaddr = (unsigned char) CPUmemory[PC++];
    CPUaddr += (unsigned char) Y;
}

inline void ADAbsolute(void)
{
    ROMpointer = &CPUmemory[PC];
    CPUaddr = *(unsigned short *)ROMpointer;
    PC += 2;
}

inline void ADAbsoluteX(void)
{
    ROMpointer = &CPUmemory[PC];
    CPUaddr = *(unsigned short *)ROMpointer;
    CPUaddr += (unsigned char) X;
    PC += 2;
}

inline void ADAbsoluteY(void)
{
    ROMpointer = &CPUmemory[PC];
    CPUaddr = *(unsigned short *)ROMpointer;
    CPUaddr += (unsigned char) Y;
    PC += 2;
}

inline void ADIndirectX(void)
{
    CPUaddr = (unsigned char) CPUmemory[PC++];
    CPUaddr += (unsigned char) X;
    ROMpointer = &CPUmemory[CPUaddr];
    CPUaddr = *(unsigned short *)ROMpointer;
}

inline void ADIndirectY(void)
{
    CPUaddr = (unsigned char) CPUmemory[PC++];
    ROMpointer = &CPUmemory[CPUaddr];
    CPUaddr = *(unsigned short *)ROMpointer;
    CPUaddr += (unsigned char) Y;
}

//----------------------------------------------
// 6502 instructions

inline void Compare(unsigned char Reg, unsigned char Var)
{
temp = Reg - Var;
Flags6502.SignFlag = temp;
Flags6502.ZeroFlag = temp;
if (Reg < Var)
    Flags6502.CarryFlag = 0;
else
    Flags6502.CarryFlag = 1;
}

inline unsigned char Ror(unsigned char Mem)
{
    temp = Mem;
    temp >>= 1;
    temp |= (Flags6502.CarryFlag << 7);
    Flags6502.CarryFlag = (Mem & 1);
    Flags6502.SignFlag = temp;
    Flags6502.ZeroFlag = temp;
    return temp;
}

inline unsigned char Rol(unsigned char Mem)
{
    temp = Mem;
    temp <<= 1;
    temp |= Flags6502.CarryFlag;
    Flags6502.CarryFlag = (Mem >> 7);
    Flags6502.SignFlag = temp;
    Flags6502.ZeroFlag = temp;
    return temp;
}

inline void Adc(unsigned char Mem)
{
    temp = (A + Mem + Flags6502.CarryFlag);
    Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
    if ((A + Mem + Flags6502.CarryFlag) > 0xFF)
        Flags6502.CarryFlag = 1;
    else
        Flags6502.CarryFlag = 0;
    A = temp;
    Flags6502.SignFlag = A;
    Flags6502.ZeroFlag = A;
}

inline void Sbc(unsigned char Mem)
{
    temp = (A - Mem - (Flags6502.CarryFlag ^ 1));
    Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
    if ((A - Mem - (Flags6502.CarryFlag ^ 1)) < 0)
        Flags6502.CarryFlag = 0;
    else
        Flags6502.CarryFlag = 1;
    A = temp;
    Flags6502.SignFlag = A;
    Flags6502.ZeroFlag = A;
}

//---------------------------------------------------------------------------
// Memory I/O

inline void WriteMem(unsigned char Reg)
{

if  (CPUaddr < 0x2000)
    {
    CPUaddr &= 0x7FF; // mirror RAM
    CPUmemory[CPUaddr] = Reg;
    return;
    }

if  ((CPUaddr & 0x2000) == 0x2000)
    {
    switch (CPUaddr & 0x07)
        {
        case 0x04:  // Write Sprite RAM
        SPRaddr = CPUmemory[0x2003]++;
        SpriteRAM[SPRaddr] = Reg;
        break;

        case 0x05:  // Write scroll regs
        SCROLLflag = !SCROLLflag;
        if (SCROLLflag == 1)
            HScroll = Reg;
        else
            VScroll = Reg;
        break;

        case 0x06:  // Write VRAM address
        VREADinvalid = true;
        VADDRflag = !VADDRflag;
        if  (VADDRflag == 1)
            VRAMaddr = (Reg << 8);
        else
            VRAMaddr |= Reg;
        VRAMaddr &= 0x3FFF;
        break;

        case 0x07:  // Write VRAM
        PPUmemory[VRAMaddr++] = Reg;
        if ((CPUmemory[0x2000] & 0x04) == 4)
            VRAMaddr += 31;
        break;

        default:
        CPUmemory[CPUaddr] = Reg;
        break;
        }
    return;
    }

if  ((CPUaddr & 0x4000) == 0x4000)
    {
    switch (CPUaddr & 0x17)
        {
        case 0x14:  // Sprite DMA
        CPUaddr = (Reg << 8);
        memcpy(SpriteRAM, &CPUmemory[CPUaddr], 0x100);
        break;

        default:
        CPUmemory[CPUaddr] = Reg;
        break;
        }
    return;
    }

if  (CPUaddr > 0x8000) return;

CPUmemory[CPUaddr] = Reg; // Write WRAM

}

//---------------------------------------------------------------------------

inline unsigned char ReadMem(unsigned char Reg)
{

if (CPUaddr < 0x2000)
    {
    CPUaddr &= 0x7FF; // mirror RAM
    Flags6502.SignFlag = CPUmemory[CPUaddr];
    Flags6502.ZeroFlag = CPUmemory[CPUaddr];
    return CPUmemory[CPUaddr];
    }

if (CPUaddr >= 0x6000)
    {
    Flags6502.SignFlag = CPUmemory[CPUaddr];
    Flags6502.ZeroFlag = CPUmemory[CPUaddr];
    return CPUmemory[CPUaddr];
    }

if (CPUaddr == 0x2002)
    {
    Flags6502.SignFlag = CPUmemory[0x2002];
    Flags6502.ZeroFlag = CPUmemory[0x2002];
    return CPUmemory[0x2002];
    }

if (CPUaddr == 0x2004)  // Read Sprite RAM
    {
    SPRaddr = CPUmemory[0x2003]++;
    Reg = SpriteRAM[SPRaddr];
    Flags6502.SignFlag = Reg;
    Flags6502.ZeroFlag = Reg;
    return Reg;
    }

if (CPUaddr == 0x2007) // Read VRAM
    {
    if (VREADinvalid == true)
        {
        VREADinvalid = false;
        return Reg;
        }
    Reg = PPUmemory[VRAMaddr++];
    Flags6502.SignFlag = Reg;
    Flags6502.ZeroFlag = Reg;
    if ((CPUmemory[0x2000] & 0x04) == 4)
        VRAMaddr += 31;
    return Reg;
    }

if (CPUaddr == 0x4016)  // Read joypad 0
    {
    }

if (CPUaddr == 0x4017)  // Read joypad 1
    {
    }

Flags6502.SignFlag = CPUmemory[CPUaddr];
Flags6502.ZeroFlag = CPUmemory[CPUaddr];
return CPUmemory[CPUaddr];
}

//----------------------------------------------

inline void Exec6502(unsigned int NumCycles)
{

TotalCycles = 0;

while (TotalCycles<NumCycles)     // Exec X cycles

{

OpCode      =   CPUmemory[PC++];
OpCycles    =   OpCycleList[OpCode];
TotalCycles +=  OpCycles;

    switch (OpCode)

    {

        case 0x00:      // BRK
        MakeFlagsByte();
        CPUmemory[0x100 + (unsigned char) S] = CPUstatus;
        S -= 2;
        ROMpointer = &CPUmemory[0x100 + (unsigned char) S];
        *(unsigned short *)ROMpointer = PC;
        S--;
        ROMpointer = &CPUmemory[0xFFFE];
        PC = *(unsigned short *)ROMpointer;
        Flags6502.BrkFlag = 1;

        //
        Application->MessageBox("BRK executed. Possible faulty emulation.", "Warning message", 0);
        //

        break;

        case 0x01:      // ORA (Indirect,X)
        ADIndirectX();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x05:      // ORA ZeroPage
        ADZeroPage();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x06:      // ASL ZeroPage
        ADZeroPage();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] >> 7);
        CPUmemory[CPUaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x08:      // PHP
        MakeFlagsByte();
        CPUmemory[0x100 + (unsigned char) S--] = CPUstatus;
        break;

        case 0x09:      // ORA Immediate
        A |= CPUmemory[PC++];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x0A:      // ASL Accumulator
        Flags6502.CarryFlag = (A >> 7);
        A <<= 1;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x0D:      // ORA Absolute
        ADAbsolute();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x0E:      // ASL Absolute
        ADAbsolute();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] >> 7);
        CPUmemory[CPUaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x10:      // BPL
        PC++;
        if ((signed char) Flags6502.SignFlag < 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x11:      // ORA (Indirect),Y
        ADIndirectY();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x15:      // ORA ZeroPage,X
        ADZeroPageX();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x16:      // ASL ZeroPage,X
        ADZeroPageX();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] >> 7);
        CPUmemory[CPUaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x18:      // CLC
        Flags6502.CarryFlag = 0;
        break;

        case 0x19:      // ORA Absolute,Y
        ADAbsoluteY();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x1D:      // ORA Absolute,X
        ADAbsoluteX();
        A |= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x1E:      // ASL Absolute,X
        ADAbsoluteX();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] >> 7);
        CPUmemory[CPUaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x20:      // JSR
        ROMpointer = &CPUmemory[0x100 + (unsigned char) --S];
        *(unsigned short *)ROMpointer = PC+1;
        ROMpointer = &CPUmemory[PC];
        PC = *(unsigned short *)ROMpointer;
        S--;
        break;

        case 0x21:      // AND (Indirect,X)
        ADIndirectX();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x24:      // BIT ZeroPage
        ADZeroPage();
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.OverFlag = (CPUmemory[CPUaddr] & 0x40) >> 6;
        Flags6502.ZeroFlag = (CPUmemory[CPUaddr] & A);
        break;

        case 0x25:      // AND ZeroPage
        ADZeroPage();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x26:      // ROL ZeroPage
        ADZeroPage();
        CPUmemory[CPUaddr] = Rol(CPUmemory[CPUaddr]);
        break;

        case 0x28:      // PLP
        CPUstatus = CPUmemory[0x100 + (unsigned char) ++S];
        MakeByteFlags();
        break;

        case 0x29:      // AND Immediate
        A &= CPUmemory[PC++];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x2A:      // ROL Accumulator
        A = Rol(A);
        break;

        case 0x2C:      // BIT Absolute
        ADAbsolute();
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.OverFlag = (CPUmemory[CPUaddr] & 0x40) >> 6;
        Flags6502.ZeroFlag = (CPUmemory[CPUaddr] & A);
        break;

        case 0x2D:      // AND Absolute
        ADAbsolute();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x2E:      // ROL Absolute
        ADAbsolute();
        CPUmemory[CPUaddr] = Rol(CPUmemory[CPUaddr]);
        break;

        case 0x30:      // BMI
        PC++;
        if ((signed char) Flags6502.SignFlag >= 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x31:      // AND (Indirect),Y
        ADIndirectY();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x35:      // AND ZeroPage,X
        ADZeroPageX();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x36:      // ROL ZeroPage,X
        ADZeroPageX();
        CPUmemory[CPUaddr] = Rol(CPUmemory[CPUaddr]);
        break;

        case 0x38:      // SEC
        Flags6502.CarryFlag = 1;
        break;

        case 0x39:      // AND Absolute,Y
        ADAbsoluteY();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x3D:      // AND Absolute,X
        ADAbsoluteX();
        A &= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x3E:      // ROL Absolute,X
        ADAbsoluteX();
        CPUmemory[CPUaddr] = Rol(CPUmemory[CPUaddr]);
        break;

        case 0x40:      // RTI
        Flags6502.BrkFlag = 0;
        ROMpointer = &CPUmemory[0x100 + (unsigned char) ++S];
        PC = *(unsigned short *)ROMpointer;
        S += 2;
        CPUstatus = CPUmemory[0x100 + (unsigned char) S];
        MakeByteFlags();
        break;

        case 0x41:      // EOR (Indirect,X)
        ADIndirectX();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x45:      // EOR ZeroPage
        ADZeroPage();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x46:      // LSR ZeroPage
        ADZeroPage();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] & 1);
        CPUmemory[CPUaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x48:      // PHA
        CPUmemory[0x100 + (unsigned char) S--] = A;
        break;

        case 0x49:      // EOR Immediate
        A ^= CPUmemory[PC++];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x4A:      // LSR Accumulator
        Flags6502.CarryFlag = (A & 1);
        A >>= 1;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x4C:      // JMP Absolute
        ROMpointer = &CPUmemory[PC];
        PC = *(unsigned short *)ROMpointer;
        break;

        case 0x4D:      // EOR Absolute
        ADAbsolute();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x4E:      // LSR Absolute
        ADAbsolute();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] & 1);
        CPUmemory[CPUaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x50:      // BVC
        PC++;
        if (Flags6502.OverFlag == 1) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x51:      // EOR (Indirect),Y
        ADIndirectY();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x55:      // EOR ZeroPage,X
        ADZeroPageX();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x56:      // LSR ZeroPage,X
        ADZeroPageX();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] & 1);
        CPUmemory[CPUaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x58:      // CLI
        Flags6502.IntFlag = 0;
        break;

        case 0x59:      // EOR Absolute,Y
        ADAbsoluteY();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x5D:      // EOR Absolute,X
        ADAbsoluteX();
        A ^= CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x5E:      // LSR Absolute,X
        ADAbsoluteX();
        Flags6502.CarryFlag = (CPUmemory[CPUaddr] & 1);
        CPUmemory[CPUaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = CPUmemory[CPUaddr];
        break;

        case 0x60:      // RTS
        ROMpointer = &CPUmemory[0x100 + (unsigned char) ++S];
        PC = *(unsigned short *)ROMpointer;
        PC++;
        S++;
        break;

        case 0x61:      // ADC (Indirect,X)
        ADIndirectX();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x65:      // ADC ZeroPage
        ADZeroPage();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x66:      // ROR ZeroPage
        ADZeroPage();
        CPUmemory[CPUaddr] = Ror(CPUmemory[CPUaddr]);
        break;

        case 0x68:      // PLA
        A = CPUmemory[0x100 + (unsigned char) ++S];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x69:      // ADC Immediate
        Adc(CPUmemory[PC++]);
        break;

        case 0x6A:      // ROR Accumulator
        A = Ror(A);
        break;

        case 0x6C:      // JMP (Indirect)
        ROMpointer = &CPUmemory[PC];
        CPUaddr = *(unsigned short *)ROMpointer;
        ROMpointer = &CPUmemory[CPUaddr];
        PC = *(unsigned short *)ROMpointer;
        break;

        case 0x6D:      // ADC Absolute
        ADAbsolute();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x6E:      // ROR Absolute
        ADAbsolute();
        CPUmemory[CPUaddr] = Ror(CPUmemory[CPUaddr]);
        break;

        case 0x70:      // BVS
        PC++;
        if (Flags6502.OverFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x71:      // ADC (Indirect),Y
        ADIndirectY();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x75:      // ADC ZeroPage,X
        ADZeroPageX();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x76:      // ROR ZeroPage,X
        ADZeroPageX();
        CPUmemory[CPUaddr] = Ror(CPUmemory[CPUaddr]);
        break;

        case 0x78:      // SEI
        Flags6502.IntFlag = 1;
        break;

        case 0x79:      // ADC Absolute,Y
        ADAbsoluteY();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x7D:      // ADC Absolute,X
        ADAbsoluteX();
        Adc(CPUmemory[CPUaddr]);
        break;

        case 0x7E:      // ROR Absolute,X
        ADAbsoluteX();
        CPUmemory[CPUaddr] = Ror(CPUmemory[CPUaddr]);
        break;

        case 0x81:      // STA (Indirect,X)
        ADIndirectX();
        WriteMem(A);
        break;

        case 0x84:      // STY ZeroPage
        ADZeroPage();
        CPUmemory[CPUaddr] = Y;
        break;

        case 0x85:      // STA ZeroPage
        ADZeroPage();
        CPUmemory[CPUaddr] = A;
        break;

        case 0x86:      // STX ZeroPage
        ADZeroPage();
        CPUmemory[CPUaddr] = X;
        break;

        case 0x88:      // DEY
        Flags6502.SignFlag = --Y;
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0x8A:      // TXA
        A = X;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x8C:      // STY Absolute
        ADAbsolute();
        WriteMem(Y);
        break;

        case 0x8D:      // STA Absolute
        ADAbsolute();
        WriteMem(A);
        break;

        case 0x8E:      // STX Absolute
        ADAbsolute();
        WriteMem(X);
        break;

        case 0x90:      // BCC
        PC++;
        if (Flags6502.CarryFlag == 1) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x91:      // STA (Indirect),Y
        ADIndirectY();
        WriteMem(A);
        break;

        case 0x94:      // STY ZeroPage,X
        ADZeroPageX();
        CPUmemory[CPUaddr] = Y;
        break;

        case 0x95:      // STA ZeroPage,X
        ADZeroPageX();
        CPUmemory[CPUaddr] = A;
        break;

        case 0x96:      // STX ZeroPage,Y
        ADZeroPageY();
        CPUmemory[CPUaddr] = X;
        break;

        case 0x98:      // TYA
        A = Y;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0x99:      // STA Absolute,Y
        ADAbsoluteY();
        WriteMem(A);
        break;

        case 0x9A:      // TXS
        S = X;
        break;

        case 0x9D:      // STA Absolute,X
        ADAbsoluteX();
        WriteMem(A);
        break;

        case 0xA0:      // LDY Immediate
        Y = CPUmemory[PC++];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        break;

        case 0xA1:      // LDA (Indirect,X)
        ADIndirectX();
        A = ReadMem(A);
        break;

        case 0xA2:      // LDX Immediate
        X = CPUmemory[PC++];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        break;

        case 0xA4:      // LDY ZeroPage
        ADZeroPage();
        Y = CPUmemory[CPUaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        break;

        case 0xA5:      // LDA ZeroPage
        ADZeroPage();
        A = CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0xA6:      // LDX ZeroPage
        ADZeroPage();
        X = CPUmemory[CPUaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        break;

        case 0xA8:      // TAY
        Y = A;
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        break;

        case 0xA9:      // LDA Immediate
        A = CPUmemory[PC++];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0xAA:      // TAX
        X = A;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        break;

        case 0xAC:      // LDY Absolute
        ADAbsolute();
        Y = ReadMem(Y);
        break;

        case 0xAD:      // LDA Absolute
        ADAbsolute();
        A = ReadMem(A);
        break;

        case 0xAE:      // LDX Absolute
        ADAbsolute();
        X = ReadMem(X);
        break;

        case 0xB0:      // BCS
        PC++;
        if (Flags6502.CarryFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xB1:      // LDA (Indirect),Y
        ADIndirectY();
        A = ReadMem(A);
        break;

        case 0xB4:      // LDY ZeroPage,X
        ADZeroPageX();
        Y = CPUmemory[CPUaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        break;

        case 0xB5:      // LDA ZeroPage,X
        ADZeroPageX();
        A = CPUmemory[CPUaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        break;

        case 0xB6:      // LDX ZeroPage,Y
        ADZeroPageY();
        X = CPUmemory[CPUaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        break;

        case 0xB8:      // CLV
        Flags6502.OverFlag = 0;
        break;

        case 0xB9:      // LDA Absolute,Y
        ADAbsoluteY();
        A = ReadMem(A);
        break;

        case 0xBA:      // TSX
        X = S;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        break;

        case 0xBC:      // LDY Absolute,X
        ADAbsoluteX();
        Y = ReadMem(Y);
        break;

        case 0xBD:      // LDA Absolute,X
        ADAbsoluteX();
        A = ReadMem(A);
        break;

        case 0xBE:      // LDX Absolute,Y
        ADAbsoluteY();
        X = ReadMem(X);
        break;

        case 0xC0:      // CPY Immediate
        Compare(Y, CPUmemory[PC++]);
        break;

        case 0xC1:      // CMP (Indirect,X)
        ADIndirectX();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xC4:      // CPY ZeroPage
        ADZeroPage();
        Compare(Y, CPUmemory[CPUaddr]);
        break;

        case 0xC5:      // CMP ZeroPage
        ADZeroPage();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xC6:      // DEC ZeroPage
        ADZeroPage();
        Flags6502.SignFlag = --CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xC8:      // INY
        Flags6502.SignFlag = ++Y;
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xC9:      // CMP Immediate
        Compare(A, CPUmemory[PC++]);
        break;

        case 0xCA:      // DEX
        Flags6502.SignFlag = --X;
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xCC:      // CPY Absolute
        ADAbsolute();
        Compare(Y, CPUmemory[CPUaddr]);
        break;

        case 0xCD:      // CMP Absolute
        ADAbsolute();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xCE:      // DEC Absolute
        ADAbsolute();
        Flags6502.SignFlag = --CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xD0:      // BNE
        PC++;
        if (Flags6502.ZeroFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xD1:      // CMP (Indirect),Y
        ADIndirectY();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xD5:      // CMP ZeroPage,X
        ADZeroPageX();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xD6:      // DEC ZeroPage,X
        ADZeroPageX();
        Flags6502.SignFlag = --CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xD8:      // CLD
        Flags6502.DecFlag = 0;
        break;

        case 0xD9:      // CMP Absolute,Y
        ADAbsoluteY();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xDD:      // CMP Absolute,X
        ADAbsoluteX();
        Compare(A, CPUmemory[CPUaddr]);
        break;

        case 0xDE:      // DEC Absolute,X
        ADAbsoluteX();
        Flags6502.SignFlag = --CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xE0:      // CPX Immediate
        Compare(X, CPUmemory[PC++]);
        break;

        case 0xE1:      // SBC (Indirect,X)
        ADIndirectX();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xE4:      // CPX ZeroPage
        ADZeroPage();
        Compare(X, CPUmemory[CPUaddr]);
        break;

        case 0xE5:      // SBC ZeroPage
        ADZeroPage();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xE6:      // INC ZeroPage
        ADZeroPage();
        Flags6502.SignFlag = ++CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xE8:      // INX
        Flags6502.SignFlag = ++X;
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xE9:      // SBC Immediate
        Sbc(CPUmemory[PC++]);
        break;

        case 0xEA:      // NOP
        break;

        case 0xEC:      // CPX Absolute
        ADAbsolute();
        Compare(X, CPUmemory[CPUaddr]);
        break;

        case 0xED:      // SBC Absolute
        ADAbsolute();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xEE:      // INC Absolute
        ADAbsolute();
        Flags6502.SignFlag = ++CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xF0:      // BEQ
        PC++;
        if (Flags6502.ZeroFlag != 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xF1:      // SBC (Indirect),Y
        ADIndirectY();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xF5:      // SBC ZeroPage,X
        ADZeroPageX();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xF6:      // INC ZeroPage,X
        ADZeroPageX();
        Flags6502.SignFlag = ++CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

        case 0xF8:      // SED
        Flags6502.DecFlag = 1;
        break;

        case 0xF9:      // SBC Absolute,Y
        ADAbsoluteY();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xFD:      // SBC Absolute,X
        ADAbsoluteX();
        Sbc(CPUmemory[CPUaddr]);
        break;

        case 0xFE:      // INC Absolute,X
        ADAbsoluteX();
        Flags6502.SignFlag = ++CPUmemory[CPUaddr];
        Flags6502.ZeroFlag = Flags6502.SignFlag;
        break;

    default:
    Application->MessageBox(
    "Unrecognized opcode encountered. Emulation halted.",
    "Emulation error", 0);
    break;

    }
  }

}

//---------------------------------------------------------------------------
__fastcall TMainForm::TMainForm(TComponent* Owner)
    : TForm(Owner)
{
}

//---------------------------------------------------------------------------



void __fastcall TMainForm::LoadROM1Click(TObject *Sender)
{

Timer1->Enabled = false;

if(OpenDialog->Execute() == 0) return;

if (ROMloaded == true)
    {
    free(PRGpointer);
    free(CHRpointer);
    }

wsprintf(romfilename, "%s", OpenDialog->FileName);
nesfile = fopen(romfilename,"rb");
fread(&NESheader, 1, 16, nesfile);
PRGcount = NESheader[4];
CHRcount = NESheader[5];
Mapper = NESheader[6] >> 4;
Mapper |= NESheader[7];

PRGpointer = (char *)malloc(PRGcount * 16384);
if (PRGpointer == 0)
    Application->MessageBox("Could not allocate memory for PRG-ROM!", "Error loading ROM", 0);
fread(PRGpointer, 1, PRGcount * 16384, nesfile);

CHRpointer = (char *)malloc(CHRcount * 8192);
if (CHRpointer == 0)
    Application->MessageBox("Could not allocate memory for CHR-ROM!", "Error loading ROM", 0);
fread(CHRpointer, 1, CHRcount * 8192, nesfile);

fclose(nesfile);

ROMloaded = true;

switch (Mapper)
    {
    case 0x00:
        memcpy(PPUmemory, CHRpointer, 0x2000);
    if (PRGcount == 2)
        memcpy(&CPUmemory[0x8000], PRGpointer, 0x8000);
    else
        {
        memcpy(&CPUmemory[0x8000], PRGpointer, 0x4000);
        memcpy(&CPUmemory[0xC000], PRGpointer, 0x4000);
        }
    break;

    default:
    Application->MessageBox("Mapper type not supported.", "Error message", 0);
    free(PRGpointer);
    free(CHRpointer);
    ROMloaded = false;
    }

ROMpointer = &CPUmemory[0xFFFC];    //0xFFFC = Reset Vector
PC = *(unsigned short *)ROMpointer; // Set initial PC to Reset Vector

//

wsprintf(textbuffer, "ROM loaded. (%s)", ExtractFileName(OpenDialog->FileName));
LogForm->LogMemo->Lines->Add(textbuffer);
wsprintf(textbuffer, "Mapper: %d", Mapper);
LogForm->LogMemo->Lines->Add(textbuffer);
wsprintf(textbuffer, "PRG banks (16K): %d", PRGcount);
LogForm->LogMemo->Lines->Add(textbuffer);
wsprintf(textbuffer, "CHR banks (8K): %d", CHRcount);
LogForm->LogMemo->Lines->Add(textbuffer);
wsprintf(textbuffer, "Program entrypoint: $%x", PC);
LogForm->LogMemo->Lines->Add(textbuffer);
LogForm->LogMemo->Lines->Add("");

//

Timer1->Enabled = true;

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Exit1Click(TObject *Sender)
{
if (ROMloaded == true)
    {
    free(PRGpointer);
    free(CHRpointer);
    }
Timer1->Enabled = false;
Application->Terminate();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Log1Click(TObject *Sender)
{
LogForm->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormCreate(TObject *Sender)
{

char bp1;
char bp2;
int index = 0;

for (int a=0; a<65536; a++)
    {
    bp1 = a & 0xFF;
    bp2 = a >> 8;
    bp2 = _rotl(bp2, 1);
    for (int b=0; b<8; b++)
        {
        bp1 = _rotl(bp1, 1);
        bp2 = _rotl(bp2, 1);
        TilePatterns[index++] = (bp1 & 1) | (bp2 & 2);
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Timer1Timer(TObject *Sender)
{

CPUmemory[0x2002] = 0x00;   // Reset flags

for (ScanLine = 0; ScanLine < 240; ScanLine++)
{
    if (ScanLine == SpriteRAM[0x00])
        CPUmemory[0x2002] |= 0x40;

    Exec6502(114);  // Do one scanline
}

for (ScanLine = 240; ScanLine < 243; ScanLine++)
{
    Exec6502(114);  // Do one scanline
}

CPUmemory[0x2002] |= 0x80;

if ((CPUmemory[0x2000] & 0x80) == 0x80)
{
    MakeFlagsByte();
    CPUmemory[0x100 + (unsigned char) S] = CPUstatus;
    S -= 2;
    ROMpointer = &CPUmemory[0x100 + (unsigned char) S];
    *(unsigned short *)ROMpointer = PC;
    S--;
    ROMpointer = &CPUmemory[0xFFFA];
    PC = *(unsigned short *)ROMpointer;
}

for (ScanLine = 243; ScanLine < 262; ScanLine++)
{
    Exec6502(114);  // Do one scanline
}

// Show CPU status

wsprintf(textbuffer, "A=%x X=%x Y=%x S=%x PC=%x", A, X, Y, S, PC);
Canvas->TextOut(10, 10, textbuffer);
wsprintf(textbuffer, "Flags: S=%d Z =%d C=%d", Flags6502.SignFlag, Flags6502.ZeroFlag, Flags6502.CarryFlag);
Canvas->TextOut(10, 30, textbuffer);
wsprintf(textbuffer, "OpCode=%x OpLength=%x OpCycles=%x TotalCycles=%d ScanLine=%d", OpCode, OpLength, OpCycles, TotalCycles, ScanLine);
Canvas->TextOut(10, 50, textbuffer);

//

}
//---------------------------------------------------------------------------

