#include "net.hpp"
#include "ratchet.hpp"
#include "pki.hpp"
#include <atomic>
#include <iostream>
#include <mutex>
#include <thread>
#include <openssl/crypto.h>

int main(int argc, char** argv) {
    try {
        bool demo = argc == 4 && std::string(argv[3]) == "--demo-auto-trust";
        bool pki = argc == 8 && std::string(argv[3]) == "--pki";
        if (argc != 3 && !demo && !pki) {
            std::cerr << "Uso: cliente HOST PUERTO [--demo-auto-trust | --pki CA CERT LLAVE NOMBRE_REMOTO]\n";
            return 1;
        }
        Network net;
        auto s = connect_to(argv[1], argv[2]);
        std::cout << "Conectado. Esperando al otro cliente..." << std::endl;
        Packet p;
        if (!receive_frame(s, p) || p.size() != 1 || p[0] > 1)
            throw std::runtime_error("rol invalido");
        Byte role = p[0];
        auto identity = keypair(), ephemeral = keypair();
        Bytes hello = make_hello(role, identity, ephemeral);
        send_frame(s, hello);
        if (!receive_frame(s, p)) throw std::runtime_error("sin HELLO");
        auto peer = parse_hello(p, 1 - role), own = parse_hello(hello, role);
        std::cout << "Firma del interlocutor: VALIDA\nMI HUELLA: " << fingerprint(identity.pub)
                  << "\nHUELLA REMOTA: " << fingerprint(peer.identity) << std::endl;
        identity.priv = 0;
        // Authenticate the peer independently of the untrusted relay.
        if (pki) {
            send_frame(s, make_pki_proof(argv[5], argv[6], concat({hello, peer.packet})));
            if (!receive_frame(s, p)) throw std::runtime_error("sin prueba PKI");
            verify_pki_proof(p, argv[4], argv[7], concat({peer.packet, hello}));
            std::cout << "PKI X509: VALIDA | identidad " << argv[7] << std::endl;
        } else if (demo) {
            std::cout << "ADVERTENCIA: modo de prueba SIN verificacion de identidad" << std::endl;
        } else {
            std::cout << "Compare ambas huellas por un canal confiable. Escriba la huella remota confirmada (64 caracteres):" << std::endl;
            std::string confirmation;
            if (!std::getline(std::cin, confirmation) || confirmation != fingerprint(peer.identity))
                throw std::runtime_error("identidad no confirmada");
        }
        Ratchet ratchet(role, std::move(ephemeral), own, peer);
        std::mutex state, output;
        std::atomic<bool> running{true}, rejected{false};
        std::cout << "CHAT LISTO. Escriba un mensaje o /salir" << std::endl;

        // Receiver and sender share Ratchet state; transitions are serialized.
        std::thread receiver([&] {
            try {
                Packet packet;
                while (receive_frame(s, packet)) {
                    Bytes plain;
                    std::string id;
                    {
                        std::lock_guard<std::mutex> lock(state);
                        plain = ratchet.decrypt(packet);
                        id = ratchet.public_id();
                    }
                    {
                        std::lock_guard<std::mutex> lock(output);
                        std::cout << "[RECIBIDO] ";
                        for (auto c : plain) {
                            if (c < 32 || c == 127) std::cout << '?';
                            else std::cout << static_cast<char>(c);
                        }
                        std::cout << "\n[RATCHET local] " << id << std::endl;
                    }
                    wipe(plain);
                }
            } catch (const std::exception& e) {
                if (running) {
                    rejected = true;
                    std::lock_guard<std::mutex> lock(output);
                    std::cerr << "[RECHAZADO] " << e.what() << std::endl;
                }
            }
            running = false;
            s.stop();
            std::lock_guard<std::mutex> lock(output);
            std::cout << "Conexion terminada. Presione Enter para salir." << std::endl;
        });
        try {
            std::string line;
            while (running && std::getline(std::cin, line)) {
                if (!running || line == "/salir") break;
                if (line.empty()) continue;
                if (line.size() > 4096) {
                    std::cout << "Maximo 4096 bytes" << std::endl;
                    OPENSSL_cleanse(line.data(), line.size());
                    continue;
                }
                Bytes packet, plain = bytes(line);
                OPENSSL_cleanse(line.data(), line.size());
                std::string id;
                {
                    std::lock_guard<std::mutex> lock(state);
                    packet = ratchet.encrypt(plain);
                    id = ratchet.public_id();
                }
                wipe(plain);
                send_frame(s, packet);
                {
                    std::lock_guard<std::mutex> lock(output);
                    std::cout << "[ENVIADO] " << packet.size() << " bytes | DH local=" << id << std::endl;
                }
            }
        } catch (const std::exception& e) {
            rejected = true;
            std::cerr << "Envio: " << e.what() << std::endl;
        }
        running = false;
        s.stop();
        receiver.join();
        return rejected ? 1 : 0;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }
}
