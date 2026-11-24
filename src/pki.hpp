#pragma once
#include "crypto.hpp"
// Optional X.509 authentication of the Schnorr/DH handshake.
// OpenSSL handles PEM/DER, certificate chain validation and extraction of RSA integers.
// RSA proof of possession uses our modular exponentiation and SHA-256.
Bytes make_pki_proof(const std::string& cert_path,const std::string& key_path,const Bytes& hello);
void verify_pki_proof(const Bytes& packet,const std::string& ca_path,const std::string& expected_peer,const Bytes& hello);
