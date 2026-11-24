#pragma once
#include <boost/multiprecision/cpp_int.hpp>
#include <cstdint>
#include <string>
#include <vector>
using Byte = uint8_t;
using Bytes = std::vector<Byte>;
using Int = boost::multiprecision::cpp_int;
Bytes bytes(const std::string& s);
std::string hex(const Bytes& b);
Bytes unhex(const std::string& s);
Bytes concat(std::initializer_list<Bytes> parts);
void wipe(Bytes& b);
Bytes sha256(const Bytes& b);
Bytes hmac(const Bytes& key,const Bytes& msg);
Bytes hkdf(const Bytes& salt,const Bytes& ikm,const Bytes& info,size_t n);
Bytes random_bytes(size_t n);
Int from_bytes(const Bytes& b);
Bytes encode(const Int& n,size_t size=256);
Int modexp(Int base,Int exponent,const Int& mod);
const Int& prime();
const Int& order();
bool probable_prime(const Int& n,unsigned rounds=16);
bool valid_public(const Int& y);
struct KeyPair { Int priv, pub; };
KeyPair keypair();
Bytes dh(const KeyPair& a,const Int& b);
Bytes sign(const KeyPair& key,const Bytes& msg);
bool verify(const Int& pub,const Bytes& msg,const Bytes& signature);
// OpenSSL is used only for AES-GCM, randomness and byte cleansing.
Bytes seal(const Bytes& key,const Bytes& nonce,const Bytes& aad,const Bytes& plain);
Bytes open_gcm(const Bytes& key,const Bytes& nonce,const Bytes& aad,const Bytes& sealed);
