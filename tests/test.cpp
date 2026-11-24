#include "ratchet.hpp"
#include <iostream>
#include <chrono>
#include <stdexcept>
using Clock=std::chrono::steady_clock;
void check(bool v,const std::string& name){if(!v)throw std::runtime_error("FALLO: "+name);std::cout<<"OK: "<<name<<'\n';}
template<class F>void reject(F f,const std::string& name){bool failed=false;try{f();}catch(const std::exception&){failed=true;}check(failed,name);}
int main(){try{
 check(hex(sha256(bytes("abc")))=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad","SHA-256 abc");
 check(hex(sha256({}))=="e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855","SHA-256 vacio");
 check(hex(hmac(Bytes(20,0x0b),bytes("Hi There")))=="b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7","HMAC RFC 4231 caso 1");
 check(hex(hkdf(unhex("000102030405060708090a0b0c"),Bytes(22,0x0b),unhex("f0f1f2f3f4f5f6f7f8f9"),42))=="3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf34007208d5b887185865","HKDF RFC 5869 caso 1");
 check(hex(seal(Bytes(32,0),Bytes(12,0),{},Bytes(16,0)))=="cea7403d4d606b6e074ec5d3baf39d18d0d1c8a799996bf0265b98b5d48ab919","AES-256-GCM vector conocido");
 check(modexp(4,13,497)==445,"exponenciacion modular");
 check(probable_prime(101)&&!probable_prime(1)&&!probable_prime(100)&&!probable_prime(561,32),"Miller-Rabin primos y compuestos");
 auto start=Clock::now();check(probable_prime(prime(),16)&&probable_prime(order(),16),"Miller-Rabin p y q MODP (16 rondas cada uno)");std::cout<<"Tiempo primalidad ms: "<<std::chrono::duration<double,std::milli>(Clock::now()-start).count()<<'\n';
 auto a=keypair(),b=keypair();check(dh(a,b.pub)==dh(b,a.pub),"DH secreto compartido");reject([&]{dh(a,1);},"DH rechaza clave 1");reject([&]{dh(a,prime()-1);},"DH rechaza p-1");
 auto sig=sign(a,bytes("hola"));check(verify(a.pub,bytes("hola"),sig),"firma Schnorr valida");check(!verify(a.pub,bytes("adios"),sig),"firma rechaza mensaje alterado");
 auto idA=keypair(),idB=keypair();auto ha=make_hello(0,idA,a),hb=make_hello(1,idB,b);auto A=parse_hello(ha,0),B=parse_hello(hb,1);ha.back()^=1;reject([&]{parse_hello(ha,0);},"HELLO manipulado");
 auto t0=Clock::now();Ratchet alice(0,std::move(a),A,B),bob(1,std::move(b),B,A);std::cout<<"Tiempo inicializacion ms: "<<std::chrono::duration<double,std::milli>(Clock::now()-t0).count()<<'\n';
 auto initial=bob.encrypt(bytes("Bob primero"));check(alice.decrypt(initial)==bytes("Bob primero"),"envio inicial B antes de A");
 auto before=bob.public_id();auto p1=alice.encrypt(bytes("hola")),p2=alice.encrypt(bytes("hola"));check(p1!=p2,"dos mensajes iguales, cifrados distintos");reject([&]{bob.decrypt(p2);},"fuera de orden rechazado");auto bad=p1;bad.back()^=1;reject([&]{bob.decrypt(bad);},"tag alterado rechazado");bad=p1;bad[261]^=1;reject([&]{bob.decrypt(bad);},"nonce/AAD alterado rechazado");check(bob.decrypt(p1)==bytes("hola"),"estado intacto tras manipulacion");check(bob.public_id()!=before,"rotacion DH en receptor");reject([&]{bob.decrypt(p1);},"replay rechazado");check(bob.decrypt(p2)==bytes("hola"),"cadena simetrica siguiente");
 auto p3=bob.encrypt(bytes("respuesta"));check(alice.decrypt(p3)==bytes("respuesta"),"respuesta y ratchet DH");auto p4=alice.encrypt(bytes("otra"));check(bob.decrypt(p4)==bytes("otra"),"segunda rotacion DH");reject([&]{bob.decrypt(p1);},"replay de epoca antigua");
 auto t=Clock::now();for(int i=0;i<100;++i){auto p=alice.encrypt(Bytes(1024,42));if(bob.decrypt(p)!=Bytes(1024,42))throw std::runtime_error("benchmark");}std::cout<<"100 mensajes de 1024 bytes, cifrar+descifrar ms: "<<std::chrono::duration<double,std::milli>(Clock::now()-t).count()<<'\n';
 t=Clock::now();for(int i=0;i<5;++i){auto p=bob.encrypt(bytes("B"));if(alice.decrypt(p)!=bytes("B"))throw std::runtime_error("benchmark B");p=alice.encrypt(bytes("A"));if(bob.decrypt(p)!=bytes("A"))throw std::runtime_error("benchmark A");}std::cout<<"10 mensajes alternados (con DH) ms: "<<std::chrono::duration<double,std::milli>(Clock::now()-t).count()<<'\n';check(true,"todos los casos unitarios");return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
