"""Integration: actual TCP server and two C++ clients; manual fingerprint workflow."""
import subprocess, sys, socket, threading, queue, time
server, client = sys.argv[1:3]
tamper = "--tamper" in sys.argv[3:]
pki_dir = sys.argv[3] if len(sys.argv)>3 and not tamper else None
from pathlib import Path
def args(name, peer, port):
    cmd=[client,"127.0.0.1",port]
    if pki_dir:
        p=Path(pki_dir); cmd += ["--pki",str(p/"ca.crt"),str(p/(name+".crt")),str(p/(name+".key")),peer]
    return cmd
class Process:
    def __init__(self, args):
        self.p = subprocess.Popen(args, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf-8', errors='replace', bufsize=1)
        self.lines=[]; self.q=queue.Queue()
        def read():
            for line in self.p.stdout:
                self.lines.append(line.rstrip()); self.q.put(line.rstrip())
        threading.Thread(target=read, daemon=True).start()
    def wait(self, text):
        deadline=time.monotonic()+20
        while time.monotonic()<deadline:
            for line in self.lines:
                if text in line: return line
            try: self.q.get(timeout=0.1)
            except queue.Empty: pass
            if self.p.poll() is not None: break
        raise RuntimeError(f'No aparecio {text!r}: {self.lines}')
    def send(self, text):
        self.p.stdin.write(text+'\n'); self.p.stdin.flush()
    def close(self):
        if self.p.poll() is None:
            self.p.terminate()
            try: self.p.wait(3)
            except subprocess.TimeoutExpired: self.p.kill(); self.p.wait()
with socket.socket() as sock:
    sock.bind(('127.0.0.1',0)); port=str(sock.getsockname()[1])
procs=[]
try:
    s=Process([server,port]+(["127.0.0.1","--demo-tamper"] if tamper else [])); procs.append(s); s.wait('SERVIDOR LISTO')
    a=Process(args('alice','bob',port)); procs.append(a); a.wait('Conectado')
    b=Process(args('bob','alice',port)); procs.append(b)
    fa=a.wait('MI HUELLA: ').split(': ',1)[1]; fb=b.wait('MI HUELLA: ').split(': ',1)[1]
    assert a.wait('HUELLA REMOTA: ').split(': ',1)[1]==fb
    assert b.wait('HUELLA REMOTA: ').split(': ',1)[1]==fa
    if pki_dir:
        a.wait('PKI X509: VALIDA'); b.wait('PKI X509: VALIDA')
    else:
        a.send(fb); b.send(fa)
    a.wait('CHAT LISTO'); b.wait('CHAT LISTO')
    a.send('mensaje_secreto_A_921')
    if tamper:
        s.wait('[DEMO] Tag manipulado'); b.wait('[RECHAZADO] AES-GCM: etiqueta incorrecta')
        assert not any('[RECIBIDO]' in x for x in b.lines)
        print('OK: manipulacion del tag sobre TCP; receptor rechazo sin mostrar texto.')
        print('\n'.join(s.lines)); print('\n'.join(b.lines))
        sys.exit(0)
    b.wait('[RECIBIDO] mensaje_secreto_A_921')
    a.send('segundo_mensaje_A_922'); b.wait('[RECIBIDO] segundo_mensaje_A_922')
    b.send('respuesta_privada_B_923'); a.wait('[RECIBIDO] respuesta_privada_B_923')
    a.send('tercer_mensaje_A_924'); b.wait('[RECIBIDO] tercer_mensaje_A_924')
    s.wait('CIFRADO'); assert all('mensaje_secreto' not in x and 'respuesta_privada' not in x for x in s.lines)
    a.send('/salir'); a.p.wait(5); b.wait('Conexion terminada'); b.send(''); b.p.wait(5); s.p.wait(5)
    for label, proc in [('SERVIDOR',s),('CLIENTE A',a),('CLIENTE B',b)]:
        print('\n'+label); print('\n'.join(proc.lines))
    print('\nOK: TCP, firmas, huellas cruzadas, mensajes bidireccionales, servidor sin texto plano en log.')
finally:
    for p in reversed(procs): p.close()
