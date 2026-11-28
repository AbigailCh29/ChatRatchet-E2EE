#include <vcl.h>
#pragma hdrstop
#include "UnitCliente.h"
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormCliente *FormCliente;
__fastcall TFormCliente::TFormCliente(TComponent* Owner): TForm(Owner) {}
void __fastcall TFormCliente::FormCreate(TObject*) {
	RutaMotor->Text=findMotor(L"cliente.exe");
	actualizar();
}
void __fastcall TFormCliente::FormClose(TObject*, TCloseAction &Action) {
	Timer->Enabled=false;
	motor.stop();
	Action=caFree;
}
void TFormCliente::actualizar()
{
    bool active = motor.active();
	bool pki = ModoPKI->Checked;

	Conectar->Enabled = !active;
    Desconectar->Enabled = active;

    IP->Enabled = !active;
    Puerto->Enabled = !active;
    BuscarMotor->Enabled = !active;
    RutaMotor->Enabled = !active;
    ModoPKI->Enabled = !active;

    CA->Enabled = !active && pki;
    Cert->Enabled = !active && pki;
    Key->Enabled = !active && pki;
    Peer->Enabled = !active && pki;
    BuscarCA->Enabled = !active && pki;
    BuscarCert->Enabled = !active && pki;
    BuscarKey->Enabled = !active && pki;

    Confirmacion->Enabled = active && confirming && !pki;
    Confirmar->Enabled = active && confirming && !pki;

    Mensaje->Enabled = active && ready && !waiting;
    Enviar->Enabled = active && ready && !waiting;
}
void TFormCliente::elegir(TEdit *dest,const UnicodeString &filter) {
	Dialogo->Filter=filter;
	Dialogo->FileName=dest->Text;
	if(Dialogo->Execute())
		dest->Text=Dialogo->FileName;
}
void __fastcall TFormCliente::BuscarMotorClick(TObject*) {
	elegir(RutaMotor,L"Motor C++ (*.exe)|*.exe");
}
void __fastcall TFormCliente::BuscarCAClick(TObject*) {
	elegir(CA,L"Certificados (*.crt;*.pem)|*.crt;*.pem|Todos (*.*)|*.*");
}
void __fastcall TFormCliente::BuscarCertClick(TObject*) {
	elegir(Cert,L"Certificados (*.crt;*.pem)|*.crt;*.pem|Todos (*.*)|*.*");
}
void __fastcall TFormCliente::BuscarKeyClick(TObject*) {
	elegir(Key,L"Claves (*.key;*.pem)|*.key;*.pem|Todos (*.*)|*.*");
}
void __fastcall TFormCliente::ModoPKIClick(TObject*) {
	actualizar();
}
void __fastcall TFormCliente::ConectarClick(TObject*) {
    try {
		if(IP->Text.Trim().IsEmpty() || !validPort(Puerto->Text))
			throw Exception(L"IP o puerto invalido.");
		std::vector<UnicodeString> args={
			IP->Text.Trim(),Puerto->Text
		};
        if(ModoPKI->Checked) {
			if(!FileExists(CA->Text)||!FileExists(Cert->Text)||!FileExists(Key->Text)||Peer->Text.Trim().IsEmpty())
				throw Exception(L"Complete los archivos PKI y el nombre remoto.");
				args.insert(args.end(),{L"--pki",ExpandFileName(CA->Text),ExpandFileName(Cert->Text),ExpandFileName(Key->Text),Peer->Text.Trim()});
		}
		Chat->Clear();
		Eventos->Clear();
		MiHuella->Clear();
		HuellaRemota->Clear();
		Confirmacion->Clear();
		Mensaje->Clear();
		ready=waiting=confirming=disconnected=false;
		motor.start(ExpandFileName(RutaMotor->Text),args);
		Estado->Caption=L"Estado: conectando / esperando autenticacion";
        actualizar();
	} catch(Exception &e) {
		ShowMessage(e.Message);
	}
}
void __fastcall TFormCliente::DesconectarClick(TObject*) {

	ready=confirming=waiting=false;
	motor.stop();
	Estado->Caption=L"Estado: desconectado";
	actualizar();
}
void __fastcall TFormCliente::ConfirmarClick(TObject*) {
	auto s=Confirmacion->Text.Trim().LowerCase();
	if(s.Length()!=64 || s!=HuellaRemota->Text) {
		ShowMessage(L"La huella no coincide. Verifique con el otro usuario por un canal confiable.");
		return;
	}
	if(!motor.send(s)) {
		ShowMessage(L"No se pudo confirmar la identidad.");
		return;
	}
    confirming=false; Confirmacion->Clear(); actualizar();
}
void __fastcall TFormCliente::EnviarClick(TObject*) {
    if(!ready||waiting) return;
	auto s=Mensaje->Text;
	if(s.IsEmpty())
		return;
	if(s==L"/salir") {
		DesconectarClick(this);
		return;
	}
	if(!motor.send(s)) {
		ShowMessage(L"No se pudo enviar: maximo 4096 bytes UTF-8 y una linea.");
		return;
	}
	Chat->Lines->Add(UnicodeString(L"Tu (en proceso): ")+s);
	Mensaje->Clear();
	waiting=true;
	actualizar();
}
void __fastcall TFormCliente::MensajeKeyPress(TObject*, System::WideChar &Key) {
	if(Key==13) {
		Key=0;
		EnviarClick(this);
	}
}
void TFormCliente::procesar(const std::string &line) {
    auto text=utf8Line(line);
	if(line.compare(0,11,"[RECIBIDO] ")==0) {
		Chat->Lines->Add(UnicodeString(L"Remoto: ")+utf8Line(line.substr(11)));
		return;
	}
    Eventos->Lines->Add(text);
	if(line.compare(0,11,"MI HUELLA: ")==0)
		MiHuella->Text=utf8Line(line.substr(11));
	else if(line.compare(0,15,"HUELLA REMOTA: ")==0)
		HuellaRemota->Text=utf8Line(line.substr(15));
	else if(line.find("Compare ambas huellas")==0) {
		confirming=true;
		Estado->Caption=L"Estado: verifique la identidad remota";
	}
	else if(line.find("CHAT LISTO")==0) {
		ready=true;
		confirming=false;
		Estado->Caption=L"Estado: conectado | E2EE autenticado";
	}
	else if(line.find("[ENVIADO]")==0)
		waiting=false;
	else if(line.find("[RECHAZADO]")==0) {
		ready=confirming=waiting=false;
		Estado->Caption=L"Estado: mensaje rechazado por seguridad";
	}
	else if(line.find("Conexion terminada")==0) {
		ready=confirming=waiting=false;
		disconnected=true;
		motor.closeInput();
	}
}
void __fastcall TFormCliente::TimerTimer(TObject*) {
if(!motor.active())
	return;
for(const auto &line:motor.poll()) procesar(line);

	if(!motor.running()) {
		for(const auto &line:motor.poll())
			procesar(line);
		auto code=motor.exitCode();
		motor.stop();
		ready=confirming=waiting=false;
		Estado->Caption=UnicodeString(L"Estado: sesion finalizada | codigo ")+IntToStr((int)code);
	}
	actualizar();
}
