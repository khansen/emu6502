//---------------------------------------------------------------------------
#include <vcl.h>
#include <stdio.h>
#include <stdlib.h>
#include <alloc.h>
#pragma hdrstop

#include "emu6502.h"
#include "emulog.h"
#include "6502.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;

extern Flags;

void *ROMpointer;
FILE *nesfile;
char *PRGpointer;
char *CHRpointer;

bool    Mirroring = 0;
bool    ROMloaded = false;

//---------------------------------------------------------------------------
// Variables

char SCROLLflag      = 0;
char VADDRflag       = 0;
char VREADinvalid    = 0;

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
unsigned int    VRAMaddr        =   0;
unsigned char   OpCode          =   0;
unsigned char   OpCycles        =   0;
unsigned char   OpLength        =   0;
unsigned int    TotalCycles     =   0;

unsigned char   PRGcount        =   0;
unsigned char   CHRcount        =   0;
unsigned char   Mapper          =   0;

unsigned char   CPUmemory[0x10000];
unsigned char   PPUmemory[0x4000];
unsigned char   SpriteRAM[0x100];
unsigned char   TilePatterns[0x10000 * 8];

char textbuffer[128];
char romfilename[256];
char NESheader[16];

//---------------------------------------------------------------------------
// NES palette

NESPalette[] = { 117, 117, 117,
                  39,  27, 143,
                   0,   0, 171,
                  71,   0, 159,
                 143,   0, 119,
                 171,   0,  19,
                 167,   0,   0,
                 127,  11,   0,
                  67,  47,   0,
                   0,  71,   0,
                   0,  81,   0,
                   0,  63,  23,
                  27,  63,  95,
                   0,   0,   0,
                   0,   0,   0,
                   0,   0,   0,
                 188, 188, 188,
                   0, 115, 239,
                  35,  59, 239,
                 131,   0, 243,
                 191,   0, 191,
                 231,   0,  91,
                 219,  43,   0,
                 203,  79,  15,
                 139, 115,   0,
                   0, 151,   0,
                   0, 171,   0,
                   0, 147,  59,
                   0, 131, 139,
                   0,   0,   0,
                   0,   0,   0,
                   0,   0,   0,
                 255, 255, 255,
                  63, 191, 255,
                  95, 151, 255,
                 167, 139, 253,
                 247, 123, 255,
                 255, 119, 183,
                 255, 119,  99,
                 255, 155,  59,
                 243, 191,  63,
                 131, 211,  19,
                  79, 223,  75,
                  88, 248, 152,
                   0, 235, 219,
                   0,   0,   0,
                   0,   0,   0,
                   0,   0,   0,
                 255, 255, 255,
                 171, 231, 255,
                 199, 215, 255,
                 215, 203, 255,
                 255, 199, 255,
                 255, 199, 219,
                 255, 191, 179,
                 255, 219, 171,
                 255, 231, 163,
                 227, 255, 163,
                 171, 243, 191,
                 179, 255, 207,
                 159, 255, 243,
                   0,   0,   0,
                   0,   0,   0,
                   0,   0,   0 };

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
    Exec6502();  // Do one scanline
}

for (ScanLine = 240; ScanLine < 243; ScanLine++)
{
    Exec6502();  // Do one scanline
}

CPUmemory[0x2002] |= 0x80;

if ((CPUmemory[0x2000] & 0x80) == 0x80)
{
    DoNMI6502();
}

for (ScanLine = 243; ScanLine < 262; ScanLine++)
{
    Exec6502();  // Do one scanline
}

// Show CPU status

wsprintf(textbuffer, "A=%x X=%x Y=%x S=%x PC=%x", A, X, Y, S, PC);
Canvas->TextOut(10, 10, textbuffer);
//wsprintf(textbuffer, "Flags: S=%d Z =%d C=%d", *Flags->Negative, Flags.ZeroFlag, Flags.CarryFlag);
//Canvas->TextOut(10, 30, textbuffer);
wsprintf(textbuffer, "OpCode=%x OpLength=%x OpCycles=%x TotalCycles=%d ScanLine=%d", OpCode, OpLength, OpCycles, TotalCycles, ScanLine);
Canvas->TextOut(10, 50, textbuffer);

//

}
//---------------------------------------------------------------------------

