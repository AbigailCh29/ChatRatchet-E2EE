object FormServidor: TFormServidor
  Left = 0
  Top = 0
  BorderStyle = bsSingle
  Caption = 'ChatRatchet | Servidor de retransmision'
  ClientHeight = 571
  ClientWidth = 854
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
    Width = 580
    Height = 20
    AutoSize = False
    Caption = 'CHATRATCHET  /  SERVIDOR E2EE'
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
    Width = 100
    Height = 20
    AutoSize = False
    Caption = 'IP escucha'
  end
  object LblPuerto: TLabel
    Left = 315
    Top = 80
    Width = 55
    Height = 20
    AutoSize = False
    Caption = 'Puerto'
  end
  object Estado: TLabel
    Left = 18
    Top = 150
    Width = 822
    Height = 20
    AutoSize = False
    Caption = 'Estado: detenido'
  end
  object LblEventos: TLabel
    Left = 18
    Top = 182
    Width = 822
    Height = 20
    AutoSize = False
    Caption = 'Registro de conexiones y tramas cifradas (hexadecimal)'
  end
  object Nota: TLabel
    Left = 18
    Top = 542
    Width = 822
    Height = 20
    AutoSize = False
    Caption = 
      'El servidor no recibe claves privadas ni texto plano. Una sesion' +
      ' admite dos clientes.'
  end
  object RutaMotor: TEdit
    Left = 120
    Top = 37
    Width = 610
    Height = 25
    ReadOnly = True
    TabOrder = 0
  end
  object BuscarMotor: TButton
    Left = 740
    Top = 35
    Width = 100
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
    Width = 80
    Height = 25
    TabOrder = 3
    Text = '5050'
  end
  object Iniciar: TButton
    Left = 470
    Top = 72
    Width = 115
    Height = 29
    Caption = 'Iniciar'
    TabOrder = 4
    OnClick = IniciarClick
  end
  object Detener: TButton
    Left = 595
    Top = 72
    Width = 115
    Height = 29
    Caption = 'Detener'
    Enabled = False
    TabOrder = 5
    OnClick = DetenerClick
  end
  object Manipular: TCheckBox
    Left = 18
    Top = 113
    Width = 810
    Height = 24
    Caption = 
      'DEMO: modificar etiqueta AES-GCM del primer mensaje (solo labora' +
      'torio)'
    TabOrder = 6
  end
  object Eventos: TMemo
    Left = 18
    Top = 205
    Width = 822
    Height = 320
    ReadOnly = True
    ScrollBars = ssBoth
    TabOrder = 7
    WordWrap = False
  end
  object Timer: TTimer
    Interval = 80
    OnTimer = TimerTimer
    Left = 800
    Top = 535
  end
  object Dialogo: TOpenDialog
    Options = [ofHideReadOnly, ofFileMustExist, ofEnableSizing]
    Left = 760
    Top = 535
  end
end
