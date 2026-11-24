#pragma once
#include <cstdint>
#include <string>
#include <vector>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
using Sock=SOCKET;
constexpr Sock BAD=INVALID_SOCKET;
#else
using Sock=int;
constexpr Sock BAD=-1;
#endif
using Packet=std::vector<uint8_t>;
struct Network { Network(); ~Network(); };
struct Socket { Sock fd=BAD; Socket()=default; explicit Socket(Sock s):fd(s){} ~Socket(); Socket(const Socket&)=delete; Socket& operator=(const Socket&)=delete; Socket(Socket&& s)noexcept:fd(s.fd){s.fd=BAD;} void stop()const; };
Socket listen_on(const std::string& address,const std::string& port);
Socket accept_one(const Socket& s);
Socket connect_to(const std::string& address,const std::string& port);
void send_frame(const Socket& s,const Packet& b);
bool receive_frame(const Socket& s,Packet& b);
