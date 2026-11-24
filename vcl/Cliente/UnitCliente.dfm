object FormCliente: TFormCliente
  Left = 0
  Top = 0
  Caption = 'ChatRatchet | Cliente seguro E2EE'
  ClientHeight = 725
  ClientWidth = 900
  Font.Name = 'Segoe UI'
  Font.Height = -13
  Font.Color = clWindowText
  Position = poScreenCenter
  BorderStyle = bsSingle
  OnCreate = FormCreate
  OnClose = FormClose
  PixelsPerInch = 96
  object Titulo: TLabel
    Left = 18
    Top = 12
    Width = 550
    Height = 20
    Caption = 'CHATRATCHET  /  CLIENTE SEGURO'
    AutoSize = False
  end
  object LblMotor: TLabel
    Left = 18
    Top = 42
    Width = 100
    Height = 20
    Caption = 'Motor C++'
    AutoSize = False
  end
  object RutaMotor: TEdit
    Left = 120
    Top = 37
    Width = 660
    Height = 25
    Text = ''
    ReadOnly = True
  end
  object BuscarMotor: TButton
    Left = 790
    Top = 35
    Width = 92
    Height = 29
    Caption = 'Examinar'
    OnClick = BuscarMotorClick
  end
  object LblIP: TLabel
    Left = 18
    Top = 80
    Width = 110
    Height = 20
    Caption = 'Servidor / IP'
    AutoSize = False
  end
  object IP: TEdit
    Left = 120
    Top = 75
    Width = 180
    Height = 25
    Text = '127.0.0.1'
  end
  object LblPuerto: TLabel
    Left = 315
    Top = 80
    Width = 54
    Height = 20
    Caption = 'Puerto'
    AutoSize = False
  end
  object Puerto: TEdit
    Left = 373
    Top = 75
    Width = 75
    Height = 25
    Text = '5050'
  end
  object Conectar: TButton
    Left = 470
    Top = 72
    Width = 125
    Height = 29
    Caption = 'Conectar'
    OnClick = ConectarClick
  end
  object Desconectar: TButton
    Left = 605
    Top = 72
    Width = 130
    Height = 29
    Caption = 'Desconectar'
    OnClick = DesconectarClick
    Enabled = False
  end
  object ModoPKI: TCheckBox
    Left = 18
    Top = 112
    Width = 260
    Height = 24
    Caption = 'Autenticacion PKI X.509 (opcional)'
    OnClick = ModoPKIClick
  end
  object LblPeer: TLabel
    Left = 460
    Top = 115
    Width = 145
    Height = 20
    Caption = 'Nombre remoto PKI'
    AutoSize = False
  end
  object Peer: TEdit
    Left = 610
    Top = 110
    Width = 272
    Height = 25
    Text = 'bob'
  end
  object LblCA: TLabel
    Left = 18
    Top = 149
    Width = 110
    Height = 20
    Caption = 'CA confiable'
    AutoSize = False
  end
  object CA: TEdit
    Left = 120
    Top = 145
    Width = 660
    Height = 25
    Text = ''
  end
  object BuscarCA: TButton
    Left = 790
    Top = 143
    Width = 92
    Height = 29
    Caption = 'Examinar'
    OnClick = BuscarCAClick
  end
  object LblCert: TLabel
    Left = 18
    Top = 182
    Width = 110
    Height = 20
    Caption = 'Mi certificado'
    AutoSize = False
  end
  object Cert: TEdit
    Left = 120
    Top = 178
    Width = 660
    Height = 25
    Text = ''
  end
  object BuscarCert: TButton
    Left = 790
    Top = 176
    Width = 92
    Height = 29
    Caption = 'Examinar'
    OnClick = BuscarCertClick
  end
  object LblKey: TLabel
    Left = 18
    Top = 215
    Width = 110
    Height = 20
    Caption = 'Mi clave privada'
    AutoSize = False
  end
  object Key: TEdit
    Left = 120
    Top = 211
    Width = 660
    Height = 25
    Text = ''
  end
  object BuscarKey: TButton
    Left = 790
    Top = 209
    Width = 92
    Height = 29
    Caption = 'Examinar'
    OnClick = BuscarKeyClick
  end
  object LblMiHuella: TLabel
    Left = 18
    Top = 251
    Width = 100
    Height = 20
    Caption = 'Mi huella'
    AutoSize = False
  end
  object MiHuella: TEdit
    Left = 120
    Top = 246
    Width = 762
    Height = 25
    Text = ''
    ReadOnly = True
  end
  object LblHuellaRemota: TLabel
    Left = 18
    Top = 280
    Width = 100
    Height = 20
    Caption = 'Huella remota'
    AutoSize = False
  end
  object HuellaRemota: TEdit
    Left = 120
    Top = 275
    Width = 762
    Height = 25
    Text = ''
    ReadOnly = True
  end
  object LblConfirmacion: TLabel
    Left = 18
    Top = 310
    Width = 110
    Height = 20
    Caption = 'Huella verificada'
    AutoSize = False
  end
  object Confirmacion: TEdit
    Left = 120
    Top = 305
    Width = 600
    Height = 25
    Text = ''
    Enabled = False
    MaxLength = 64
  end
  object Confirmar: TButton
    Left = 730
    Top = 303
    Width = 152
    Height = 29
    Caption = 'Confirmar identidad'
    OnClick = ConfirmarClick
    Enabled = False
  end
  object Estado: TLabel
    Left = 18
    Top = 340
    Width = 864
    Height = 20
    Caption = 'Estado: desconectado'
    AutoSize = False
  end
  object LblChat: TLabel
    Left = 18
    Top = 368
    Width = 410
    Height = 20
    Caption = 'Conversacion (texto local)'
    AutoSize = False
  end
  object LblEventos: TLabel
    Left = 457
    Top = 368
    Width = 425
    Height = 20
    Caption = 'Eventos criptograficos (sin claves privadas)'
    AutoSize = False
  end
  object Chat: TMemo
    Left = 18
    Top = 390
    Width = 425
    Height = 246
    ReadOnly = True
    ScrollBars = ssVertical
    WordWrap = True
  end
  object Eventos: TMemo
    Left = 457
    Top = 390
    Width = 425
    Height = 246
    ReadOnly = True
    ScrollBars = ssVertical
    WordWrap = True
  end
  object Mensaje: TEdit
    Left = 18
    Top = 649
    Width = 734
    Height = 25
    Text = ''
    Enabled = False
    MaxLength = 4096
    OnKeyPress = MensajeKeyPress
  end
  object Enviar: TButton
    Left = 762
    Top = 647
    Width = 120
    Height = 29
    Caption = 'Enviar'
    OnClick = EnviarClick
    Enabled = False
  end
  object Nota: TLabel
    Left = 18
    Top = 690
    Width = 860
    Height = 20
    Caption = 'Compara huellas por un canal independiente. No uses datos personales reales.'
    AutoSize = False
  end
  object Timer: TTimer
    Enabled = True
    Interval = 80
    OnTimer = TimerTimer
    Left = 840
    Top = 680
  end
  object Dialogo: TOpenDialog
    Left = 800
    Top = 680
    Options = [ofHideReadOnly, ofFileMustExist, ofEnableSizing]
  end
end
