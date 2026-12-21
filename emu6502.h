//---------------------------------------------------------------------------
#ifndef emu6502H
#define emu6502H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Dialogs.hpp>
#include <Menus.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TMainForm : public TForm
{
__published:	// IDE-managed Components
    TOpenDialog *OpenDialog;
    TMainMenu *MainMenu1;
    TMenuItem *FileMenu;
    TMenuItem *LoadROM1;
    TMenuItem *Exit1;
    TMenuItem *ViewMenu;
    TMenuItem *Log1;
    TMenuItem *N1;
    TTimer *Timer1;
    void __fastcall LoadROM1Click(TObject *Sender);
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall Log1Click(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TMainForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TMainForm *MainForm;
//---------------------------------------------------------------------------
#endif
