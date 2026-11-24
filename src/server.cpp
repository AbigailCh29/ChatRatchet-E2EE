#include "net.hpp"
#include <atomic>
#include <functional>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <thread>

int main(int argc, char** argv) {
    try {
        if (argc > 4 || (argc == 4 && std::string(argv[3]) != "--demo-tamper")) {
            std::cerr << "Uso: servidor [PUERTO [IP [--demo-tamper]]]\n";
            return 1;
        }
        // Test-only mode: flip one bit in the first encrypted frame.
        std::atomic<bool> tamper{argc == 4};
        Network net;
        auto listener = listen_on(argc > 2 ? argv[2] : "127.0.0.1",
                                  argc > 1 ? argv[1] : "5050");
        std::cout << "SERVIDOR LISTO (esperando 2 clientes)" << std::endl;
        auto a = accept_one(listener);
        std::cout << "Cliente A conectado" << std::endl;
        auto b = accept_one(listener);
        std::cout << "Cliente B conectado" << std::endl;
        send_frame(a, {0});
        send_frame(b, {1});
        std::mutex log;
        // Relay has no dependency on chatcrypto or private keys.
        auto relay = [&](const Socket& in, const Socket& out, const char* dir) {
            try {
                Packet p;
                while (receive_frame(in, p)) {
                    bool encrypted = p[0] == 2 && p.size() > 273;
                    bool altered = encrypted && tamper.exchange(false);
                    if (altered) p.back() ^= 1;
                    {
                        std::lock_guard<std::mutex> lock(log);
                        if (altered) std::cout << "[DEMO] Tag manipulado" << std::endl;
                        std::cout << dir << " | " << p.size() << " bytes | "
                                  << (encrypted ? "CIFRADO" : "CONTROL") << " | hex=";
                        size_t begin = encrypted ? 273 : 0;
                        for (size_t i = begin; i < p.size() && i < begin + 32; ++i)
                            std::cout << std::hex << std::setw(2) << std::setfill('0') << unsigned(p[i]);
                        std::cout << std::dec << std::endl;
                    }
                    send_frame(out, p);
                }
            } catch (const std::exception& e) {
                std::lock_guard<std::mutex> lock(log);
                std::cerr << "Relay: " << e.what() << std::endl;
            }
            in.stop();
            out.stop();
        };
        std::thread t(relay, std::cref(a), std::cref(b), "A -> B");
        relay(b, a, "B -> A");
        t.join();
        std::cout << "Sesion finalizada" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
