"""Generate temporary CA and certificates, exercise PKI over TCP and reject wrong SAN."""
import os
import pathlib
import socket
import subprocess
import sys
import tempfile

server, client = sys.argv[1:3]
root = pathlib.Path(__file__).resolve().parents[1]

with tempfile.TemporaryDirectory() as tmp:
    p = pathlib.Path(tmp) / 'pki'
    bash = os.environ.get('CHATRATCHET_BASH', 'bash')

    subprocess.run(
        [bash, (root / 'scripts/generar_pki.sh').as_posix(), p.as_posix()],
        check=True,
    )
    subprocess.run(
        [sys.executable, str(root / 'tests/integration.py'), server, client, str(p)],
        check=True,
    )

    with socket.socket() as sock:
        sock.bind(('127.0.0.1', 0))
        port = str(sock.getsockname()[1])

    procs = []
    try:
        s = subprocess.Popen(
            [server, port],
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
        )
        procs.append(s)
        assert 'SERVIDOR LISTO' in s.stdout.readline()

        def launch(name, peer):
            proc = subprocess.Popen(
                [
                    client, '127.0.0.1', port, '--pki',
                    str(p / 'ca.crt'),
                    str(p / (name + '.crt')),
                    str(p / (name + '.key')),
                    peer,
                ],
                stdin=subprocess.PIPE,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                text=True,
            )
            procs.append(proc)
            return proc

        a = launch('alice', 'intruso')
        assert 'Conectado' in a.stdout.readline()
        b = launch('bob', 'alice')
        out, _ = a.communicate(timeout=20)
        assert a.returncode != 0 and 'Identidad X509 incorrecta' in out, out
        print('OK: certificado valido para Bob, pero SAN esperado incorrecto: rechazado.')
    finally:
        for proc in reversed(procs):
            if proc.poll() is None:
                proc.terminate()
                proc.wait(timeout=5)