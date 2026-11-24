object FormServidor: TFormServidor
  Left = 0
  Top = 0
  Caption = 'ChatRatchet | Servidor de retransmision'
  ClientHeight = 580
  ClientWidth = 860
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
    Width = 580
    Height = 20
    Caption = 'CHATRATCHET  /  SERVIDOR E2EE'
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
    Width = 610
    Height = 25
    Text = ''
    ReadOnly = True
  end
  object BuscarMotor: TButton
    Left = 740
    Top = 35
    Width = 100
    Height = 29
    Caption = 'Examinar'
    OnClick = BuscarMotorClick
  end
  object LblIP: TLabel
    Left = 18
    Top = 80
    Width = 100
    Height = 20
    Caption = 'IP escucha'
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
    Width = 55
    Height = 20
    Caption = 'Puerto'
    AutoSize = False
  end
  object Puerto: TEdit
    Left = 373
    Top = 75
    Width = 80
    Height = 25
    Text = '5050'
  end
  object Iniciar: TButton
    Left = 470
    Top = 72
    Width = 115
    Height = 29
    Caption = 'Iniciar'
    OnClick = IniciarClick
  end
  object Detener: TButton
    Left = 595
    Top = 72
    Width = 115
    Height = 29
    Caption = 'Detener'
    OnClick = DetenerClick
    Enabled = False
  end
  object Manipular: TCheckBox
    Left = 18
    Top = 113
    Width = 810
    Height = 24
    Caption = 'DEMO: modificar etiqueta AES-GCM del primer mensaje (solo laboratorio)'
    Checked = False
  end
  object Estado: TLabel
    Left = 18
    Top = 150
    Width = 822
    Height = 20
    Caption = 'Estado: detenido'
    AutoSize = False
  end
  object LblEventos: TLabel
    Left = 18
    Top = 182
    Width = 822
    Height = 20
    Caption = 'Registro de conexiones y tramas cifradas (hexadecimal)'
    AutoSize = False
  end
  object Eventos: TMemo
    Left = 18
    Top = 205
    Width = 822
    Height = 320
    ReadOnly = True
    ScrollBars = ssBoth
    WordWrap = False
  end
  object Nota: TLabel
    Left = 18
    Top = 542
    Width = 822
    Height = 20
    Caption = 'El servidor no recibe claves privadas ni texto plano. Una sesion admite dos clientes.'
    AutoSize = False
  end
  object Timer: TTimer
    Enabled = True
    Interval = 80
    OnTimer = TimerTimer
    Left = 800
    Top = 535
  end
  object Dialogo: TOpenDialog
    Left = 760
    Top = 535
    Options = [ofHideReadOnly, ofFileMustExist, ofEnableSizing]
  end
end
