#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
USEFORM("UnitCliente.cpp", FormCliente);
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int) {
    try {
        Application->Initialize();
        Application->MainFormOnTaskBar = true;
        Application->Title = L"ChatRatchet - Cliente";
        Application->CreateForm(__classid(TFormCliente), &FormCliente);
        Application->Run();
    } catch (Exception &e) { Application->ShowException(&e); }
    catch (...) { try { throw Exception(L"Error inesperado"); } catch(Exception &e) { Application->ShowException(&e); } }
    return 0;
}
