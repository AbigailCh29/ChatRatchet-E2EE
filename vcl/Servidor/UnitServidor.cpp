#include <vcl.h>
#pragma hdrstop
#include "UnitServidor.h"
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormServidor *FormServidor;
__fastcall TFormServidor::TFormServidor(TComponent* Owner): TForm(Owner) {}
void __fastcall TFormServidor::FormCreate(TObject*) {
	RutaMotor->Text=findMotor(L"servidor.exe");
	actualizar();
}
void __fastcall TFormServidor::FormClose(TObject*, TCloseAction &Action) {
	Timer->Enabled=false;
	motor.stop();
	Action=caFree;
}
void TFormServidor::actualizar() {
	bool active = motor.active();
    Iniciar->Enabled = !active;
    IP->Enabled = !active;
    Puerto->Enabled = !active;
    BuscarMotor->Enabled = !active;
    Manipular->Enabled = !active;
    RutaMotor->Enabled = !active;
	Detener->Enabled = active;
}
void __fastcall TFormServidor::BuscarMotorClick(TObject*){
	Dialogo->Filter=L"Motor C++ (*.exe)|*.exe";
		if(Dialogo->Execute())
			RutaMotor->Text=Dialogo->FileName;
}
void __fastcall TFormServidor::IniciarClick(TObject*) {
    try {
		if(IP->Text.Trim().IsEmpty() || !validPort(Puerto->Text))
			throw Exception(L"IP o puerto invalido.");
		std::vector<UnicodeString> args={
			Puerto->Text,IP->Text.Trim()
		};
		if(Manipular->Checked)
			args.push_back(L"--demo-tamper");
		Eventos->Clear();
		motor.start(ExpandFileName(RutaMotor->Text),args);
		Estado->Caption=L"Estado: iniciando servidor";
		actualizar();
	}
	catch(Exception &e) { ShowMessage(e.Message);
	}
}
void __fastcall TFormServidor::DetenerClick(TObject*) {
	motor.stop();
	Estado->Caption=L"Estado: detenido";
	actualizar();
}
void TFormServidor::procesar(const std::string &line) {
    Eventos->Lines->Add(utf8Line(line));
	if(line.find("SERVIDOR LISTO")==0)
		Estado->Caption=L"Estado: escuchando | esperando dos clientes";
	else if(line.find("Cliente A conectado")==0)
		Estado->Caption=L"Estado: un cliente conectado";
	else if(line.find("Cliente B conectado")==0)
		Estado->Caption=L"Estado: dos clientes conectados";
	else if(line.find("Sesion finalizada")==0)
		Estado->Caption=L"Estado: sesion finalizada";
}
void __fastcall TFormServidor::TimerTimer(TObject*) {
	if(!motor.active())
		return;
	for(const auto &line:motor.poll())
		procesar(line);
	if(!motor.running()) {
		for(const auto &line:motor.poll())
		procesar(line); auto code=motor.exitCode();
		motor.stop();
		Estado->Caption=UnicodeString(L"Estado: servidor finalizado | codigo ")+IntToStr((int)code);
	}
    actualizar();
}
