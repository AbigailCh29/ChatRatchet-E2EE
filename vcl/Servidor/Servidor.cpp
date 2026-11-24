#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
USEFORM("UnitServidor.cpp", FormServidor);
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int) {
    try {
        Application->Initialize();
        Application->MainFormOnTaskBar = true;
        Application->Title = L"ChatRatchet - Servidor";
        Application->CreateForm(__classid(TFormServidor), &FormServidor);
        Application->Run();
    } catch (Exception &e) { Application->ShowException(&e); }
    catch (...) { try { throw Exception(L"Error inesperado"); } catch(Exception &e) { Application->ShowException(&e); } }
    return 0;
}
