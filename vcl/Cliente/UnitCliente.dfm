object FormCliente: TFormCliente
  Left = 0
  Top = 0
  BorderStyle = bsSingle
  Caption = 'ChatRatchet | Cliente seguro E2EE'
  ClientHeight = 716
  ClientWidth = 894
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -13
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poScreenCenter
  OnClose = FormClose
  OnCreate = FormCreate
  TextHeight = 17
  object Titulo: TLabel
    Left = 18
    Top = 12
    Width = 550
    Height = 20
    AutoSize = False
    Caption = 'CHATRATCHET  /  CLIENTE SEGURO'
  end
  object LblMotor: TLabel
    Left = 18
    Top = 42
    Width = 100
    Height = 20
    AutoSize = False
    Caption = 'Motor C++'
  end
  object LblIP: TLabel
    Left = 18
    Top = 80
    Width = 110
    Height = 20
    AutoSize = False
    Caption = 'Servidor / IP'
  end
  object LblPuerto: TLabel
    Left = 315
    Top = 80
    Width = 54
    Height = 20
    AutoSize = False
    Caption = 'Puerto'
  end
  object LblPeer: TLabel
    Left = 460
    Top = 115
    Width = 145
    Height = 20
    AutoSize = False
    Caption = 'Nombre remoto PKI'
  end
  object LblCA: TLabel
    Left = 18
    Top = 149
    Width = 110
    Height = 20
    AutoSize = False
    Caption = 'CA confiable'
  end
  object LblCert: TLabel
    Left = 18
    Top = 182
    Width = 110
    Height = 20
    AutoSize = False
    Caption = 'Mi certificado'
  end
  object LblKey: TLabel
    Left = 18
    Top = 215
    Width = 110
    Height = 20
    AutoSize = False
    Caption = 'Mi clave privada'
  end
  object LblMiHuella: TLabel
    Left = 18
    Top = 251
    Width = 100
    Height = 20
    AutoSize = False
    Caption = 'Mi huella'
  end
  object LblHuellaRemota: TLabel
    Left = 18
    Top = 280
    Width = 100
    Height = 20
    AutoSize = False
    Caption = 'Huella remota'
  end
  object LblConfirmacion: TLabel
    Left = 18
    Top = 310
    Width = 110
    Height = 20
    AutoSize = False
    Caption = 'Huella verificada'
  end
  object Estado: TLabel
    Left = 18
    Top = 340
    Width = 864
    Height = 20
    AutoSize = False
    Caption = 'Estado: desconectado'
  end
  object LblChat: TLabel
    Left = 18
    Top = 368
    Width = 410
    Height = 20
    AutoSize = False
    Caption = 'Conversacion (texto local)'
  end
  object LblEventos: TLabel
    Left = 457
    Top = 368
    Width = 425
    Height = 20
    AutoSize = False
    Caption = 'Eventos criptograficos (sin claves privadas)'
  end
  object Nota: TLabel
    Left = 18
    Top = 690
    Width = 860
    Height = 20
    AutoSize = False
    Caption = 
      'Compara huellas por un canal independiente. No uses datos person' +
      'ales reales.'
  end
  object RutaMotor: TEdit
    Left = 120
    Top = 37
    Width = 660
    Height = 25
    ReadOnly = True
    TabOrder = 0
  end
  object BuscarMotor: TButton
    Left = 790
    Top = 35
    Width = 92
    Height = 29
    Caption = 'Examinar'
    TabOrder = 1
    OnClick = BuscarMotorClick
  end
  object IP: TEdit
    Left = 120
    Top = 75
    Width = 180
    Height = 25
    TabOrder = 2
    Text = '127.0.0.1'
  end
  object Puerto: TEdit
    Left = 373
    Top = 75
    Width = 75
    Height = 25
    TabOrder = 3
    Text = '5050'
  end
  object Conectar: TButton
    Left = 470
    Top = 72
    Width = 125
    Height = 29
    Caption = 'Conectar'
    TabOrder = 4
    OnClick = ConectarClick
  end
  object Desconectar: TButton
    Left = 605
    Top = 72
    Width = 130
    Height = 29
    Caption = 'Desconectar'
    Enabled = False
    TabOrder = 5
    OnClick = DesconectarClick
  end
  object ModoPKI: TCheckBox
    Left = 18
    Top = 112
    Width = 260
    Height = 24
    Caption = 'Autenticacion PKI X.509 (opcional)'
    TabOrder = 6
    OnClick = ModoPKIClick
  end
  object Peer: TEdit
    Left = 610
    Top = 110
    Width = 272
    Height = 25
    TabOrder = 7
    Text = 'bob'
  end
  object CA: TEdit
    Left = 120
    Top = 145
    Width = 660
    Height = 25
    TabOrder = 8
  end
  object BuscarCA: TButton
    Left = 790
    Top = 143
    Width = 92
    Height = 29
    Caption = 'Examinar'
    TabOrder = 9
    OnClick = BuscarCAClick
  end
  object Cert: TEdit
    Left = 120
    Top = 178
    Width = 660
    Height = 25
    TabOrder = 10
  end
  object BuscarCert: TButton
    Left = 790
    Top = 176
    Width = 92
    Height = 29
    Caption = 'Examinar'
    TabOrder = 11
    OnClick = BuscarCertClick
  end
  object Key: TEdit
    Left = 120
    Top = 211
    Width = 660
    Height = 25
    TabOrder = 12
  end
  object BuscarKey: TButton
    Left = 790
    Top = 209
    Width = 92
    Height = 29
    Caption = 'Examinar'
    TabOrder = 13
    OnClick = BuscarKeyClick
  end
  object MiHuella: TEdit
    Left = 120
    Top = 246
    Width = 762
    Height = 25
    ReadOnly = True
    TabOrder = 14
  end
  object HuellaRemota: TEdit
    Left = 120
    Top = 275
    Width = 762
    Height = 25
    ReadOnly = True
    TabOrder = 15
  end
  object Confirmacion: TEdit
    Left = 120
    Top = 305
    Width = 600
    Height = 25
    Enabled = False
    MaxLength = 64
    TabOrder = 16
  end
  object Confirmar: TButton
    Left = 730
    Top = 303
    Width = 152
    Height = 29
    Caption = 'Confirmar identidad'
    Enabled = False
    TabOrder = 17
    OnClick = ConfirmarClick
  end
  object Chat: TMemo
    Left = 18
    Top = 390
    Width = 425
    Height = 246
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 18
  end
  object Eventos: TMemo
    Left = 457
    Top = 390
    Width = 425
    Height = 246
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 19
  end
  object Mensaje: TEdit
    Left = 18
    Top = 649
    Width = 734
    Height = 25
    Enabled = False
    MaxLength = 4096
    TabOrder = 20
    OnKeyPress = MensajeKeyPress
  end
  object Enviar: TButton
    Left = 762
    Top = 647
    Width = 120
    Height = 29
    Caption = 'Enviar'
    Enabled = False
    TabOrder = 21
    OnClick = EnviarClick
  end
  object Timer: TTimer
    Interval = 80
    OnTimer = TimerTimer
    Left = 840
    Top = 680
  end
  object Dialogo: TOpenDialog
    Options = [ofHideReadOnly, ofFileMustExist, ofEnableSizing]
    Left = 800
    Top = 680
  end
end
