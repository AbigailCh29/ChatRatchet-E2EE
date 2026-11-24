#ifndef UnitServidorH
#define UnitServidorH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
#include "../Comun/Motor.hpp"
class TFormServidor : public TForm {
__published:
    TLabel *Titulo;
    TLabel *LblMotor;
    TEdit *RutaMotor;
    TButton *BuscarMotor;
    TLabel *LblIP;
    TEdit *IP;
    TLabel *LblPuerto;
    TEdit *Puerto;
    TButton *Iniciar;
    TButton *Detener;
    TCheckBox *Manipular;
    TLabel *Estado;
    TLabel *LblEventos;
    TMemo *Eventos;
    TLabel *Nota;
    TTimer *Timer;
    TOpenDialog *Dialogo;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall BuscarMotorClick(TObject *Sender);
    void __fastcall DetenerClick(TObject *Sender);
    void __fastcall IniciarClick(TObject *Sender);
    void __fastcall TimerTimer(TObject *Sender);
private:
    Motor motor;
    void actualizar();
    void procesar(const std::string &line);
public:
    __fastcall TFormServidor(TComponent* Owner);
};
extern PACKAGE TFormServidor *FormServidor;
#endif
