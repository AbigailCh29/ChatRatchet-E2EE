#ifndef UnitClienteH
#define UnitClienteH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
#include "../Comun/Motor.hpp"
class TFormCliente : public TForm {
__published:
    TLabel *Titulo;
    TLabel *LblMotor;
    TEdit *RutaMotor;
    TButton *BuscarMotor;
    TLabel *LblIP;
    TEdit *IP;
    TLabel *LblPuerto;
    TEdit *Puerto;
    TButton *Conectar;
    TButton *Desconectar;
    TCheckBox *ModoPKI;
    TLabel *LblPeer;
    TEdit *Peer;
    TLabel *LblCA;
    TEdit *CA;
    TButton *BuscarCA;
    TLabel *LblCert;
    TEdit *Cert;
    TButton *BuscarCert;
    TLabel *LblKey;
    TEdit *Key;
    TButton *BuscarKey;
    TLabel *LblMiHuella;
    TEdit *MiHuella;
    TLabel *LblHuellaRemota;
    TEdit *HuellaRemota;
    TLabel *LblConfirmacion;
    TEdit *Confirmacion;
    TButton *Confirmar;
    TLabel *Estado;
    TLabel *LblChat;
    TLabel *LblEventos;
    TMemo *Chat;
    TMemo *Eventos;
    TEdit *Mensaje;
    TButton *Enviar;
    TLabel *Nota;
    TTimer *Timer;
    TOpenDialog *Dialogo;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall BuscarCAClick(TObject *Sender);
    void __fastcall BuscarCertClick(TObject *Sender);
    void __fastcall BuscarKeyClick(TObject *Sender);
    void __fastcall BuscarMotorClick(TObject *Sender);
    void __fastcall ConectarClick(TObject *Sender);
    void __fastcall ConfirmarClick(TObject *Sender);
    void __fastcall DesconectarClick(TObject *Sender);
    void __fastcall EnviarClick(TObject *Sender);
    void __fastcall MensajeKeyPress(TObject *Sender, System::WideChar &Key);
    void __fastcall ModoPKIClick(TObject *Sender);
    void __fastcall TimerTimer(TObject *Sender);
private:
    Motor motor;
    void actualizar();
    void procesar(const std::string &line);
    bool ready=false, waiting=false, confirming=false, disconnected=false;
    void elegir(TEdit *dest, const UnicodeString &filter);
public:
    __fastcall TFormCliente(TComponent* Owner);
};
extern PACKAGE TFormCliente *FormCliente;
#endif
