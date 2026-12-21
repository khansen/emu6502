//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "emulog.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TLogForm *LogForm;
//---------------------------------------------------------------------------
__fastcall TLogForm::TLogForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TLogForm::FormCreate(TObject *Sender)
{
LogMemo->Lines->Strings[0] = "----------------------------------------";
LogMemo->Lines->Add("Captain's log");
LogMemo->Lines->Add("----------------------------------------");
LogMemo->Lines->Add("");
}
//---------------------------------------------------------------------------

