#pragma once
#include "crypto.hpp"
struct Hello { Byte role; Int identity, ephemeral; Bytes packet; };
Bytes make_hello(Byte role,const KeyPair& identity,const KeyPair& ephemeral);
Hello parse_hello(const Bytes& packet,Byte expected_role);
std::string fingerprint(const Int& pub);
class Ratchet {
 Bytes root_,send_,recv_,session_;
 KeyPair local_; Int remote_;
 uint32_t ns_=0,nr_=0;
 void rotate_send();
public:
 Ratchet(Byte role,KeyPair local,const Hello& own,const Hello& peer);
 ~Ratchet();
 Ratchet(const Ratchet&)=delete;
 Ratchet& operator=(const Ratchet&)=delete;
 Bytes encrypt(const Bytes& plaintext);
 Bytes decrypt(const Bytes& packet);
 // Public diagnostics only (no secrets).
 std::string public_id() const;
};
