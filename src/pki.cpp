#include "pki.hpp"
#include <openssl/pem.h>
#include <openssl/x509v3.h>
#include <openssl/core_names.h>
#include <memory>
#include <cstdio>
#include <stdexcept>
using Cert = std::unique_ptr<X509,decltype(&X509_free)>;
using PKey = std::unique_ptr<EVP_PKEY,decltype(&EVP_PKEY_free)>;
using File = std::unique_ptr<FILE,decltype(&fclose)>;
static void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
static Cert read_cert(const std::string& path){
    File f(fopen(path.c_str(),"rb"),fclose);
    require(bool(f),"No se pudo abrir certificado");
    Cert cert(PEM_read_X509(f.get(),nullptr,nullptr,nullptr),X509_free);
    require(bool(cert),"Certificado PEM invalido");
    return cert;
}
static Int rsa_param(EVP_PKEY* key,const char* name){
    BIGNUM* raw=nullptr;
    require(EVP_PKEY_is_a(key,"RSA") && EVP_PKEY_get_bn_param(key,name,&raw)==1,"Clave RSA invalida");
    std::unique_ptr<BIGNUM,decltype(&BN_clear_free)> bn(raw,BN_clear_free);
    Bytes b(BN_num_bytes(bn.get())); BN_bn2bin(bn.get(),b.data());
    Int value=from_bytes(b); wipe(b); return value;
}
// RFC 8017 EMSA-PKCS1-v1_5 encoding with SHA-256 DigestInfo.
static Bytes emsa(const Bytes& hello,size_t k){
    auto digest=sha256(concat({bytes("ChatRatchet-PKI-v1"),hello}));
    Bytes di=concat({unhex("3031300d060960864801650304020105000420"),digest});
    require(k>=di.size()+11,"RSA demasiado pequena");
    Bytes em{0,1};em.insert(em.end(),k-di.size()-3,0xff);em.push_back(0);em.insert(em.end(),di.begin(),di.end());return em;
}
static size_t rsa_size(const Int& n){unsigned bits=boost::multiprecision::msb(n)+1;require(bits>=2048&&bits<=4096,"RSA debe tener 2048-4096 bits");return (bits+7)/8;}
Bytes make_pki_proof(const std::string& cert_path,const std::string& key_path,const Bytes& hello){
    auto cert=read_cert(cert_path);File f(fopen(key_path.c_str(),"rb"),fclose);require(bool(f),"No se pudo abrir llave privada PEM");
    // The demonstration script creates unencrypted local PEM files. Keep these private.
    PKey key(PEM_read_PrivateKey(f.get(),nullptr,nullptr,nullptr),EVP_PKEY_free);require(bool(key)&&X509_check_private_key(cert.get(),key.get())==1,"Certificado y llave no coinciden");
    Int n=rsa_param(key.get(),OSSL_PKEY_PARAM_RSA_N),d=rsa_param(key.get(),OSSL_PKEY_PARAM_RSA_D);size_t k=rsa_size(n);
    Bytes sig=encode(modexp(from_bytes(emsa(hello,k)),d,n),k);d=0;
    int len=i2d_X509(cert.get(),nullptr);require(len>0&&len<=4096,"Tamano certificado invalido");Bytes der(len);unsigned char* ptr=der.data();require(i2d_X509(cert.get(),&ptr)==len,"DER fallo");
    return concat({Bytes{3,Byte(len>>8),Byte(len)},der,sig});
}
void verify_pki_proof(const Bytes& packet,const std::string& ca_path,const std::string& peer,const Bytes& hello){
    require(packet.size()>=4&&packet[0]==3,"Prueba PKI invalida");size_t len=(size_t(packet[1])<<8)|packet[2];require(len>0&&len<=4096&&packet.size()>3+len,"Longitud PKI invalida");
    const unsigned char* ptr=packet.data()+3;Cert cert(d2i_X509(nullptr,&ptr,long(len)),X509_free);require(bool(cert)&&ptr==packet.data()+3+len,"DER invalido");
    std::unique_ptr<X509_STORE,decltype(&X509_STORE_free)> store(X509_STORE_new(),X509_STORE_free);require(bool(store)&&X509_STORE_load_locations(store.get(),ca_path.c_str(),nullptr)==1,"CA invalida");
    std::unique_ptr<X509_STORE_CTX,decltype(&X509_STORE_CTX_free)> ctx(X509_STORE_CTX_new(),X509_STORE_CTX_free);require(bool(ctx)&&X509_STORE_CTX_init(ctx.get(),store.get(),cert.get(),nullptr)==1,"Contexto X509 invalido");
    require(X509_verify_cert(ctx.get())==1,"Certificado no confiable o vencido");
    require(X509_check_ca(cert.get())==0,"El certificado del usuario no debe ser CA");
    require(X509_check_host(cert.get(),peer.c_str(),peer.size(),X509_CHECK_FLAG_NO_WILDCARDS|X509_CHECK_FLAG_NEVER_CHECK_SUBJECT,nullptr)==1,"Identidad X509 incorrecta (SAN)");
    PKey key(X509_get_pubkey(cert.get()),EVP_PKEY_free);require(bool(key),"Llave publica X509 ausente");Int n=rsa_param(key.get(),OSSL_PKEY_PARAM_RSA_N),e=rsa_param(key.get(),OSSL_PKEY_PARAM_RSA_E);size_t k=rsa_size(n);
    require(packet.size()==3+len+k,"Longitud firma RSA invalida");Int sig=from_bytes(Bytes(packet.begin()+3+len,packet.end()));require(sig<n&&sig>0,"Firma RSA fuera de rango");
    require(encode(modexp(sig,e,n),k)==emsa(hello,k),"Firma RSA del HELLO incorrecta");
}
