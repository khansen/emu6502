//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
USERES("emu.res");
USEFORM("emu6502.cpp", MainForm);
USEFORM("emulog.cpp", LogForm);
USEASM("6502.asm");
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
        Application->Initialize();
        Application->CreateForm(__classid(TMainForm), &MainForm);
        Application->CreateForm(__classid(TLogForm), &LogForm);
        Application->Run();
    }
    catch (Exception &exception)
    {
        Application->ShowException(&exception);
    }
    return 0;
}
//---------------------------------------------------------------------------
