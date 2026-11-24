#include "net.hpp"
#include <stdexcept>
#include <algorithm>
#ifdef _WIN32
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <signal.h>
#endif
Network::Network(){
#ifdef _WIN32
 WSADATA d;if(WSAStartup(MAKEWORD(2,2),&d)!=0)throw std::runtime_error("WSAStartup fallo");
#else
 signal(SIGPIPE,SIG_IGN);
#endif
}
Network::~Network(){
#ifdef _WIN32
 WSACleanup();
#endif
}
Socket::~Socket(){if(fd!=BAD){
#ifdef _WIN32
 closesocket(fd);
#else
 close(fd);
#endif
}}
void Socket::stop()const{if(fd!=BAD){
#ifdef _WIN32
 shutdown(fd,SD_BOTH);
#else
 shutdown(fd,SHUT_RDWR);
#endif
}}
static Socket endpoint(const std::string& host,const std::string& port,bool server){addrinfo hints{},*list=nullptr;hints.ai_family=AF_INET;hints.ai_socktype=SOCK_STREAM;if(getaddrinfo(host.c_str(),port.c_str(),&hints,&list)!=0)throw std::runtime_error("direccion invalida");for(auto p=list;p;p=p->ai_next){Socket s(socket(p->ai_family,p->ai_socktype,p->ai_protocol));if(s.fd==BAD)continue;if(server){int one=1;
#ifndef _WIN32
 setsockopt(s.fd,SOL_SOCKET,SO_REUSEADDR,reinterpret_cast<const char*>(&one),sizeof(one));
#endif
 if(bind(s.fd,p->ai_addr,static_cast<int>(p->ai_addrlen))==0&&listen(s.fd,2)==0){freeaddrinfo(list);return s;}}
 else if(connect(s.fd,p->ai_addr,static_cast<int>(p->ai_addrlen))==0){freeaddrinfo(list);return s;}}freeaddrinfo(list);throw std::runtime_error(server?"no se pudo escuchar":"no se pudo conectar");}
Socket listen_on(const std::string& h,const std::string& p){return endpoint(h,p,true);}
Socket connect_to(const std::string& h,const std::string& p){return endpoint(h,p,false);}
Socket accept_one(const Socket& s){Sock fd=accept(s.fd,nullptr,nullptr);if(fd==BAD)throw std::runtime_error("accept fallo");return Socket(fd);}
static void send_all(const Socket& s,const uint8_t* p,size_t n){while(n){auto r=send(s.fd,reinterpret_cast<const char*>(p),static_cast<int>(n),0);if(r<=0)throw std::runtime_error("conexion cerrada al enviar");p+=r;n-=r;}}
static bool recv_all(const Socket& s,uint8_t* p,size_t n){size_t done=0;while(done<n){auto r=recv(s.fd,reinterpret_cast<char*>(p+done),static_cast<int>(n-done),0);if(r<=0){if(done==0&&r==0)return false;throw std::runtime_error("conexion truncada");}done+=r;}return true;}
void send_frame(const Socket& s,const Packet& b){if(b.empty()||b.size()>8192)throw std::runtime_error("trama invalida");uint32_t n=static_cast<uint32_t>(b.size());uint8_t h[]={uint8_t(n>>24),uint8_t(n>>16),uint8_t(n>>8),uint8_t(n)};send_all(s,h,4);send_all(s,b.data(),b.size());}
bool receive_frame(const Socket& s,Packet& b){uint8_t h[4];if(!recv_all(s,h,4))return false;uint32_t n=(uint32_t(h[0])<<24)|(uint32_t(h[1])<<16)|(uint32_t(h[2])<<8)|h[3];if(!n||n>8192)throw std::runtime_error("longitud invalida");b.resize(n);if(!recv_all(s,b.data(),n))throw std::runtime_error("trama truncada");return true;}
