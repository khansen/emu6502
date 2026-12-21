//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "emu6502.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;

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

void *ROMpointer;

unsigned char A             =   0x00;
unsigned char X             =   0x00;
unsigned char Y             =   0x00;
unsigned char S             =   0xFF;
unsigned short PC           =   0x0000;

unsigned char CPUstatus     =   0x00;
unsigned char ZPaddr        =   0x00;
unsigned short ABSaddr      =   0x0000;
unsigned char OpCode        =   0x00;
unsigned char OpCycles      =   0x00;
unsigned char OpLength      =   0x00;
unsigned int  TotalCycles   =   0x00000000;

unsigned char temp          =   0x00;

unsigned char    CPUmemory[0x200] = {0xD8, 0x78, 0xad, 0x02, 0x20,
                                    0x10, 0xfb, 0xa2, 0x00, 0x8e,
                                    0x00, 0x20, 0x8e, 0x01, 0x20,
                                    0xca, 0x9a, 0xa6, 0x70, 0xa0,
                                    0x06, 0x84, 0x01, 0xa0, 0x00};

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

void MakeFlagsByte(void);
void MakeByteFlags(void);

void MakeFlagsByte(void)
{
    CPUstatus = 0x00;
    CPUstatus |= Flags6502.CarryFlag;
    CPUstatus |= (Flags6502.SignFlag & 0x80);
    if (Flags6502.OverFlag == 1) CPUstatus |= 0x40;
    if (Flags6502.BrkFlag == 1) CPUstatus |= 0x10;
    if (Flags6502.DecFlag == 1) CPUstatus |= 0x08;
    if (Flags6502.IntFlag == 1) CPUstatus |= 0x04;
    if (Flags6502.ZeroFlag == 0x00) CPUstatus |= 0x02;
}

void MakeByteFlags(void)
{
    Flags6502.OverFlag = 0;
    Flags6502.BrkFlag = 0;
    Flags6502.DecFlag = 0;
    Flags6502.IntFlag = 0;
    Flags6502.ZeroFlag = 0xFF;
    Flags6502.SignFlag = CPUstatus;
    Flags6502.CarryFlag = (CPUstatus & 0x01);
    if ((CPUstatus & 0x40) == 1) Flags6502.OverFlag = 1;
    if ((CPUstatus & 0x10) == 1) Flags6502.BrkFlag = 1;
    if ((CPUstatus & 0x08) == 1) Flags6502.DecFlag = 1;
    if ((CPUstatus & 0x04) == 1) Flags6502.IntFlag = 1;
    if ((CPUstatus & 0x02) == 1) Flags6502.ZeroFlag = 0x00;
}

char textbuffer[128];

//---------------------------------------------------------------------------
__fastcall TMainForm::TMainForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Button1Click(TObject *Sender)
{

TotalCycles = 0;

while (TotalCycles<114)     // Exec 114 cycles (one scanline)

{

OpCode      =   CPUmemory[PC];
OpLength    =   OpLenList[OpCode];
OpCycles    =   OpCycleList[OpCode];
TotalCycles +=  OpCycles;

// Show CPU status

wsprintf(textbuffer, "A=%x X=%x Y=%x S=%x PC=%x", A, X, Y, S, PC);
Canvas->TextOut(10, 10, textbuffer);
wsprintf(textbuffer, "Flags: S=%d Z =%d C=%d", Flags6502.SignFlag, Flags6502.ZeroFlag, Flags6502.CarryFlag);
Canvas->TextOut(10, 30, textbuffer);
wsprintf(textbuffer, "OpCode=%x OpLength=%x OpCycles=%x TotalCycles=%x", OpCode, OpLength, OpCycles, TotalCycles);
Canvas->TextOut(10, 50, textbuffer);

//

    switch (OpCode)

    {

        case 0x00:      // BRK
        ROMpointer = &CPUmemory[0xFFFE];
        PC = *(unsigned short *)ROMpointer;
        Flags6502.BrkFlag = 1;
        break;

        case 0x01:      // ORA (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        A = CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x05:      // ORA ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        A |= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x06:      // ASL ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] >> 7);
        CPUmemory[ZPaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x08:      // PHP
        MakeFlagsByte();
        CPUmemory[0x100 + (unsigned char) S] = CPUstatus;
        S--;
        PC += OpLength;
        break;

        case 0x09:      // ORA Immediate
        A |= CPUmemory[PC+1];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x0A:      // ASL Accumulator
        Flags6502.CarryFlag = (A >> 7);
        A <<= 1;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x0D:      // ORA Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        A |= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x0E:      // ASL Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] >> 7);
        CPUmemory[ABSaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x10:      // BPL
        PC += OpLength;
        if ((signed char) Flags6502.SignFlag < 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x11:      // ORA (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A |= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x15:      // ORA ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        A |= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x16:      // ASL ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] >> 7);
        CPUmemory[ZPaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x18:      // CLC
        Flags6502.CarryFlag = 0;
        PC += OpLength;
        break;

        case 0x19:      // ORA Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A |= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x1D:      // ORA Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        A |= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x1E:      // ASL Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] >> 7);
        CPUmemory[ABSaddr] <<= 1;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x20:      // JSR
        S--;
        ROMpointer = &CPUmemory[0x100 + (unsigned char) S];
        *(unsigned short *)ROMpointer = PC+2;
        ROMpointer = &CPUmemory[PC+1];
        PC = *(unsigned short *)ROMpointer;
        S--;
        break;

        case 0x21:      // AND (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        A &= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x24:      // BIT ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.OverFlag = (CPUmemory[ZPaddr] >> 6);
        Flags6502.ZeroFlag = (CPUmemory[ZPaddr] & A);
        PC += OpLength;
        break;

        case 0x25:      // AND ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        A &= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x26:      // ROL ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        temp = CPUmemory[ZPaddr];
        temp <<= 1;
        temp |= Flags6502.CarryFlag;
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] >> 7);
        CPUmemory[ZPaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x28:      // PLP
        S++;
        CPUstatus = CPUmemory[0x100 + (unsigned char) S];
        MakeByteFlags();
        PC += OpLength;
        break;

        case 0x29:      // AND Immediate
        A &= CPUmemory[PC+1];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x2A:      // ROL Accumulator
        temp = A;
        temp <<= 1;
        temp |= Flags6502.CarryFlag;
        Flags6502.CarryFlag = (A >> 7);
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x2C:      // BIT Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.OverFlag = (CPUmemory[ABSaddr] >> 6);
        Flags6502.ZeroFlag = (CPUmemory[ABSaddr] & A);
        PC += OpLength;
        break;

        case 0x2D:      // AND Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        A &= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x2E:      // ROL Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = CPUmemory[ABSaddr];
        temp <<= 1;
        temp |= Flags6502.CarryFlag;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] >> 7);
        CPUmemory[ABSaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x30:      // BMI
        PC += OpLength;
        if ((signed char) Flags6502.SignFlag >= 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x31:      // AND (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A &= ABSaddr[CPUmemory];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x35:      // AND ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        A &= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x36:      // ROL ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        temp = CPUmemory[ZPaddr];
        temp <<= 1;
        temp |= Flags6502.CarryFlag;
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] >> 7);
        CPUmemory[ZPaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x38:      // SEC
        Flags6502.CarryFlag = 1;
        PC += OpLength;
        break;

        case 0x39:      // AND Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A &= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x3D:      // AND Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        A &= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x3E:      // ROL Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        temp = CPUmemory[ABSaddr];
        temp <<= 1;
        temp |= Flags6502.CarryFlag;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] >> 7);
        CPUmemory[ABSaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x40:      // RTI
        PC += OpLength;
        break;

        case 0x41:      // EOR (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        A ^= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x45:      // EOR ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        A ^= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x46:      // LSR ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] & 1);
        CPUmemory[ZPaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x48:      // PHA
        CPUmemory[0x100 + (unsigned char) S] = A;
        S--;
        PC += OpLength;
        break;

        case 0x49:      // EOR Immediate
        A ^= CPUmemory[PC+1];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x4A:      // LSR Accumulator
        Flags6502.CarryFlag = (A & 1);
        A >>= 1;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x4C:      // JMP Absolute
        ROMpointer = &CPUmemory[PC+1];
        PC = *(unsigned short *)ROMpointer;
        break;

        case 0x4D:      // EOR Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        A ^= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x4E:      // LSR Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] & 1);
        CPUmemory[ABSaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x50:      // BVC
        PC += OpLength;
        if (Flags6502.OverFlag == 1) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x51:      // EOR (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A ^= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x55:      // EOR ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        A ^= CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x56:      // LSR ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] & 1);
        CPUmemory[ZPaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x58:      // CLI
        Flags6502.IntFlag = 0;
        PC += OpLength;
        break;

        case 0x59:      // EOR Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A ^= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x5D:      // EOR Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        A ^= CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x5E:      // LSR Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] & 1);
        CPUmemory[ABSaddr] >>= 1;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x60:      // RTS
        S++;
        ROMpointer = &CPUmemory[0x100 + (unsigned char) S];
        PC = *(unsigned short *)ROMpointer;
        PC++;
        S++;
        break;

        case 0x61:      // ADC (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = (A + CPUmemory[ABSaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ABSaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x65:      // ADC ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        temp = (A + CPUmemory[ZPaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ZPaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x66:      // ROR ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        temp = CPUmemory[ZPaddr];
        temp >>= 1;
        temp |= (Flags6502.CarryFlag << 7);
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] & 1);
        CPUmemory[ZPaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x68:      // PLA
        S++;
        A = CPUmemory[0x100 + (unsigned char) S];
        PC += OpLength;
        break;

        case 0x69:      // ADC Immediate
        temp = (A + CPUmemory[PC+1] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[PC+1] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x6A:      // ROR Accumulator
        temp = A;
        temp >>= 1;
        temp |= (Flags6502.CarryFlag << 7);
        Flags6502.CarryFlag = (A & 1);
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x6C:      // JMP (Indirect)
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ROMpointer = &CPUmemory[ABSaddr];
        PC = *(unsigned short *)ROMpointer;
        break;

        case 0x6D:      // ADC Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = (A + CPUmemory[ABSaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ABSaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x6E:      // ROR Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = CPUmemory[ABSaddr];
        temp >>= 1;
        temp |= (Flags6502.CarryFlag << 7);
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] & 1);
        CPUmemory[ABSaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x70:      // BVS
        PC += OpLength;
        if (Flags6502.OverFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x71:      // ADC (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        temp = (A + CPUmemory[ABSaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ABSaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x75:      // ADC ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        temp = (A + CPUmemory[ZPaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ZPaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x76:      // ROR ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        temp = CPUmemory[ZPaddr];
        temp >>= 1;
        temp |= (Flags6502.CarryFlag << 7);
        Flags6502.CarryFlag = (CPUmemory[ZPaddr] & 1);
        CPUmemory[ZPaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0x78:      // SEI
        Flags6502.IntFlag = 1;
        PC += OpLength;
        break;

        case 0x79:      // ADC Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        temp = (A + CPUmemory[ABSaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ABSaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x7D:      // ADC Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        temp = (A + CPUmemory[ABSaddr] + Flags6502.CarryFlag);
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A + CPUmemory[ABSaddr] + Flags6502.CarryFlag) > 0xFF)
            Flags6502.CarryFlag = 1;
        else
            Flags6502.CarryFlag = 0;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x7E:      // ROR Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        temp = CPUmemory[ABSaddr];
        temp >>= 1;
        temp |= (Flags6502.CarryFlag << 7);
        Flags6502.CarryFlag = (CPUmemory[ABSaddr] & 1);
        CPUmemory[ABSaddr] = temp;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x81:      // STA (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr] = A;
        PC += OpLength;
        break;

        case 0x84:      // STY ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        CPUmemory[ZPaddr] = Y;
        PC += OpLength;
        break;

        case 0x85:      // STA ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        CPUmemory[ZPaddr] = A;
        PC += OpLength;
        break;

        case 0x86:      // STX ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        CPUmemory[ZPaddr] = X;
        PC += OpLength;
        break;

        case 0x88:      // DEY
        Y--;
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0x8A:      // TXA
        A = X;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x8C:      // STY Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr] = Y;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x8D:      // STA Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr] = A;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x8E:      // STX Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr] = X;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0x90:      // BCC
        PC += OpLength;
        if (Flags6502.CarryFlag == 1) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0x91:      // STA (Indirect),Y
        PC += OpLength;
        break;

        case 0x94:      // STY ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        CPUmemory[ZPaddr] = Y;
        PC += OpLength;
        break;

        case 0x95:      // STA ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        CPUmemory[ZPaddr] = A;
        PC += OpLength;
        break;

        case 0x96:      // STX ZeroPage,Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) Y;
        CPUmemory[ZPaddr] = X;
        PC += OpLength;
        break;

        case 0x98:      // TYA
        A = Y;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0x99:      // STA Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        CPUmemory[ABSaddr] = A;
        PC += OpLength;
        break;

        case 0x9A:      // TXS
        S = X;
        PC += OpLength;
        break;

        case 0x9D:      // STA Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        CPUmemory[ABSaddr] = A;
        PC += OpLength;
        break;

        case 0xA0:      // LDY Immediate
        Y = CPUmemory[PC+1];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xA1:      // LDA (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        A = CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xA2:      // LDX Immediate
        X = CPUmemory[PC+1];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xA4:      // LDY ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        Y = CPUmemory[ZPaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xA5:      // LDA ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        A = CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xA6:      // LDX ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        X = CPUmemory[ZPaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xA8:      // TAY
        Y = A;
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xA9:      // LDA Immediate
        A = CPUmemory[PC+1];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xAA:      // TAX
        X = A;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xAC:      // LDY Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        Y = CPUmemory[ABSaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xAD:      // LDA Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        A = CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xAE:      // LDX Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        X = CPUmemory[ABSaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xB0:      // BCS
        PC += OpLength;
        if (Flags6502.CarryFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xB1:      // LDA (Indirect),Y
        PC += OpLength;
        break;

        case 0xB4:      // LDY ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        Y = CPUmemory[ZPaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xB5:      // LDA ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        A = CPUmemory[ZPaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xB6:      // LDX ZeroPage,Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) Y;
        X = CPUmemory[ZPaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xB8:      // CLV
        Flags6502.OverFlag = 0;
        PC += OpLength;
        break;

        case 0xB9:      // LDA Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        A = CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xBA:      // TSX
        X = S;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xBC:      // LDY Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        Y = CPUmemory[ABSaddr];
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xBD:      // LDA Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        A = CPUmemory[ABSaddr];
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xBE:      // LDX Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        X = CPUmemory[ABSaddr];
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xC0:      // CPY Immediate
        if (Y == CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if (Y < CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if (Y > CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xC1:      // CMP (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        if ((signed char) A == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xC4:      // CPY ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        if ((signed char) Y == CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) Y < CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) Y > CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xC5:      // CMP ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        if ((signed char) A == CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xC6:      // DEC ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        CPUmemory[ZPaddr]--;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0xC8:      // INY
        Y++;
        Flags6502.SignFlag = Y;
        Flags6502.ZeroFlag = Y;
        PC += OpLength;
        break;

        case 0xC9:      // CMP Immediate
        if ((signed char) A == CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xCA:      // DEX
        X--;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xCC:      // CPY Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        if ((signed char) Y == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) Y < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) Y > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xCD:      // CMP Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        if ((signed char) A == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xCE:      // DEC Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr]--;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0xD0:      // BNE
        PC += OpLength;
        if (Flags6502.ZeroFlag == 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xD1:      // CMP (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        if ((signed char) A == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xD5:      // CMP ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        if ((signed char) A == CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xD6:      // DEC ZeroPage,X
        ZPaddr = CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        CPUmemory[ZPaddr]--;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0xD8:      // CLD
        Flags6502.DecFlag = 0;
        PC += OpLength;
        break;

        case 0xD9:      // CMP Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        if ((signed char) A == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xDD:      // CMP Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        if ((signed char) A == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) A < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) A > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xDE:      // DEC Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        CPUmemory[ABSaddr]--;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0xE0:      // CPX Immediate
        if ((signed char) X == CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) X < CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) X > CPUmemory[PC+1])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xE1:      // SBC (Indirect,X)
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = (A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xE4:      // CPX ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        if ((signed char) X == CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) X < CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) X > CPUmemory[ZPaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xE5:      // SBC ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        temp = (A - CPUmemory[ZPaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ZPaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xE6:      // INC ZeroPage
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        CPUmemory[ZPaddr]++;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0xE8:      // INX
        X++;
        Flags6502.SignFlag = X;
        Flags6502.ZeroFlag = X;
        PC += OpLength;
        break;

        case 0xE9:      // SBC Immediate
        temp = (A - CPUmemory[PC+1] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[PC+1] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xEA:      // NOP
        PC += OpLength;
        break;

        case 0xEC:      // CPX Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        if ((signed char) X == CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0x00;
            Flags6502.CarryFlag = 1;
            }
        if ((signed char) X < CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x80;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 0;
            }
        if ((signed char) X > CPUmemory[ABSaddr])
            {
            Flags6502.SignFlag  = 0x00;
            Flags6502.ZeroFlag  = 0xFF;
            Flags6502.CarryFlag = 1;
            }
        PC += OpLength;
        break;

        case 0xED:      // SBC Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        temp = (A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xEE:      // INC Absolute
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        CPUmemory[ABSaddr]++;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

        case 0xF0:      // BEQ
        PC += OpLength;
        if (Flags6502.ZeroFlag != 0) break;
        PC += (signed char) CPUmemory[PC-1];
        TotalCycles++;
        break;

        case 0xF1:      // SBC (Indirect),Y
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ROMpointer = &CPUmemory[ZPaddr];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        temp = (A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xF5:      // SBC ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        temp = (A - CPUmemory[ZPaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ZPaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xF6:      // INC ZeroPage,X
        ZPaddr = (unsigned char) CPUmemory[PC+1];
        ZPaddr += (unsigned char) X;
        CPUmemory[ZPaddr]++;
        Flags6502.SignFlag = CPUmemory[ZPaddr];
        Flags6502.ZeroFlag = CPUmemory[ZPaddr];
        PC += OpLength;
        break;

        case 0xF8:      // SED
        Flags6502.DecFlag = 0;
        PC += OpLength;
        break;

        case 0xF9:      // SBC Absolute,Y
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) Y;
        temp = (A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xFD:      // SBC Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        temp = (A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1));
        Flags6502.OverFlag = ((A >> 7) ^ (temp >> 7));
        if ((A - CPUmemory[ABSaddr] - (Flags6502.CarryFlag ^ 1)) < 0)
            Flags6502.CarryFlag = 0;
        else
            Flags6502.CarryFlag = 1;
        A = temp;
        Flags6502.SignFlag = A;
        Flags6502.ZeroFlag = A;
        PC += OpLength;
        break;

        case 0xFE:      // INC Absolute,X
        ROMpointer = &CPUmemory[PC+1];
        ABSaddr = *(unsigned short *)ROMpointer;
        ABSaddr += (unsigned char) X;
        CPUmemory[ABSaddr]++;
        Flags6502.SignFlag = CPUmemory[ABSaddr];
        Flags6502.ZeroFlag = CPUmemory[ABSaddr];
        PC += OpLength;
        break;

    default:
    Application->MessageBox(
    "Unrecognized opcode encountered.",
    "Emulation error", 0);
    break;

    }
  }
}
//---------------------------------------------------------------------------

