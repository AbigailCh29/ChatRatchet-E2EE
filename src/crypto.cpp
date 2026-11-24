#include "crypto.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <iomanip>
Bytes bytes(const std::string& s){return Bytes(s.begin(),s.end());}
std::string hex(const Bytes& b){std::ostringstream s; for(auto c:b)s<<std::hex<<std::setw(2)<<std::setfill('0')<<unsigned(c);return s.str();}
Bytes unhex(const std::string& s){if(s.size()%2)throw std::runtime_error("hex invalido");Bytes b;for(size_t i=0;i<s.size();i+=2)b.push_back(static_cast<Byte>(std::stoul(s.substr(i,2),nullptr,16)));return b;}
Bytes concat(std::initializer_list<Bytes> parts){Bytes b;for(const auto& p:parts)b.insert(b.end(),p.begin(),p.end());return b;}
void wipe(Bytes& b){if(!b.empty())OPENSSL_cleanse(b.data(),b.size());b.clear();}
static uint32_t rotr(uint32_t x,unsigned n){return (x>>n)|(x<<(32-n));}
// FIPS 180-4: padding, schedule, 64 compression rounds, big-endian output.
Bytes sha256(const Bytes& input){
 static constexpr uint32_t K[64]={0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
 uint32_t h[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
 Bytes data=input;uint64_t bits=uint64_t(data.size())*8;data.push_back(0x80);while(data.size()%64!=56)data.push_back(0);for(int i=7;i>=0;--i)data.push_back(Byte(bits>>(8*i)));
 for(size_t off=0;off<data.size();off+=64){uint32_t w[64];for(unsigned i=0;i<16;++i){w[i]=0;for(unsigned j=0;j<4;++j)w[i]=(w[i]<<8)|data[off+i*4+j];}for(unsigned i=16;i<64;++i){auto a=w[i-15],b=w[i-2];w[i]=(rotr(a,7)^rotr(a,18)^(a>>3))+w[i-16]+(rotr(b,17)^rotr(b,19)^(b>>10))+w[i-7];}
 uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],z=h[7];for(unsigned i=0;i<64;++i){uint32_t t1=z+(rotr(e,6)^rotr(e,11)^rotr(e,25))+((e&f)^(~e&g))+K[i]+w[i],t2=(rotr(a,2)^rotr(a,13)^rotr(a,22))+((a&b)^(a&c)^(b&c));z=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}uint32_t v[]={a,b,c,d,e,f,g,z};for(unsigned i=0;i<8;++i)h[i]+=v[i];OPENSSL_cleanse(w,sizeof w);OPENSSL_cleanse(v,sizeof v);}
 Bytes out;for(auto v:h)for(int i=3;i>=0;--i)out.push_back(Byte(v>>(i*8)));wipe(data);OPENSSL_cleanse(h,sizeof h);return out;
}
Bytes hmac(const Bytes& key,const Bytes& msg){Bytes k=key.size()>64?sha256(key):key;k.resize(64,0);Bytes i=k,o=k;for(auto& b:i)b^=0x36;for(auto& b:o)b^=0x5c;i.insert(i.end(),msg.begin(),msg.end());Bytes inner=sha256(i);o.insert(o.end(),inner.begin(),inner.end());Bytes out=sha256(o);wipe(k);wipe(i);wipe(o);wipe(inner);return out;}
Bytes hkdf(const Bytes& salt,const Bytes& ikm,const Bytes& info,size_t n){if(n>255*32)throw std::runtime_error("HKDF largo");Bytes prk=hmac(salt.empty()?Bytes(32,0):salt,ikm),t,out;for(unsigned j=1;out.size()<n;++j){Bytes m=concat({t,info,Bytes{Byte(j)}});wipe(t);t=hmac(prk,m);wipe(m);out.insert(out.end(),t.begin(),t.end());}out.resize(n);wipe(prk);wipe(t);return out;}
Bytes random_bytes(size_t n){Bytes b(n);if(n && RAND_bytes(b.data(),static_cast<int>(n))!=1)throw std::runtime_error("CSPRNG fallo");return b;}
Int from_bytes(const Bytes& b){Int x=0;for(auto c:b){x<<=8;x+=c;}return x;}
Bytes encode(const Int& n,size_t size){if(n<0)throw std::runtime_error("entero negativo");Int x=n;Bytes b(size);for(size_t i=size;i>0;--i){b[i-1]=static_cast<Byte>((x&255).convert_to<unsigned>());x>>=8;}if(x!=0)throw std::runtime_error("entero demasiado grande");return b;}
// Square-and-multiply, not Boost powm. Educational; not constant-time.
Int modexp(Int base,Int exponent,const Int& mod){if(mod<=0||exponent<0)throw std::runtime_error("modexp invalida");Int r=1%mod;base%=mod;while(exponent>0){if((exponent&1)!=0)r=(r*base)%mod;exponent>>=1;if(exponent>0)base=(base*base)%mod;}return r;}
const Int& prime(){static const Int p("0xFFFFFFFFFFFFFFFFC90FDAA22168C234C4C6628B80DC1CD129024E088A67CC74020BBEA63B139B22514A08798E3404DDEF9519B3CD3A431B302B0A6DF25F14374FE1356D6D51C245E485B576625E7EC6F44C42E9A637ED6B0BFF5CB6F406B7EDEE386BFB5A899FA5AE9F24117C4B1FE649286651ECE45B3DC2007CB8A163BF0598DA48361C55D39A69163FA8FD24CF5F83655D23DCA3AD961C62F356208552BB9ED529077096966D670C354E4ABC9804F1746C08CA18217C32905E462E36CE3BE39E772C180E86039B2783A2EC07A28FB5C55DF06F4C52C9DE2BCBF6955817183995497CEA956AE515D2261898FA051015728E5A8AACAA68FFFFFFFFFFFFFFFF");return p;}
const Int& order(){static const Int q=(prime()-1)/2;return q;}
static Int uniform(const Int& limit){if(limit<=0)throw std::runtime_error("limite invalido");if(limit==1)return 0;unsigned bits=boost::multiprecision::msb(limit-1)+1;while(true){Bytes b=random_bytes((bits+7)/8);b[0]&=Byte(255>>(b.size()*8-bits));Int n=from_bytes(b);wipe(b);if(n<limit)return n;}}
bool probable_prime(const Int& n,unsigned rounds){if(n<2)return false;if(n==2||n==3)return true;if((n&1)==0||rounds==0)return false;Int d=n-1;unsigned s=0;while((d&1)==0){d>>=1;++s;}for(unsigned k=0;k<rounds;++k){Int a=2+uniform(n-3),x=modexp(a,d,n);if(x==1||x==n-1)continue;bool ok=false;for(unsigned r=1;r<s;++r){x=(x*x)%n;if(x==n-1){ok=true;break;}if(x==1)break;}if(!ok)return false;}return true;}
bool valid_public(const Int& y){return y>=2&&y<=prime()-2&&modexp(y,order(),prime())==1;}
KeyPair keypair(){Int x=2+uniform((Int(1)<<256)-2);return {x,modexp(2,x,prime())};}
Bytes dh(const KeyPair& a,const Int& b){if(!valid_public(b))throw std::runtime_error("clave DH invalida");return encode(modexp(b,a.priv,prime()));}
static Int challenge(const Int& pub,const Int& r,const Bytes& msg){return from_bytes(sha256(concat({bytes("ChatRatchet-Schnorr-v1"),encode(pub),encode(r),msg})))%order();}
// Schnorr signature: independent identity key; fresh random nonce for each signature.
Bytes sign(const KeyPair& key,const Bytes& msg){Int k=1+uniform(order()-1),r=modexp(2,k,prime()),e=challenge(key.pub,r,msg),s=(k+e*key.priv)%order();return concat({encode(r),encode(s)});}
bool verify(const Int& pub,const Bytes& msg,const Bytes& signature){if(signature.size()!=512||!valid_public(pub))return false;Int r=from_bytes(Bytes(signature.begin(),signature.begin()+256)),s=from_bytes(Bytes(signature.begin()+256,signature.end()));if(!valid_public(r)||s>=order())return false;Int e=challenge(pub,r,msg);return modexp(2,s,prime())==(r*modexp(pub,e,prime()))%prime();}
using Ctx=std::unique_ptr<EVP_CIPHER_CTX,decltype(&EVP_CIPHER_CTX_free)>;
static void check(int ok){if(ok!=1)throw std::runtime_error("AES-GCM: autenticacion u operacion fallida");}
Bytes seal(const Bytes& k,const Bytes& n,const Bytes& a,const Bytes& p){if(k.size()!=32||n.size()!=12)throw std::runtime_error("clave/nonce invalidos");Ctx c(EVP_CIPHER_CTX_new(),EVP_CIPHER_CTX_free);if(!c)throw std::runtime_error("EVP ctx");check(EVP_EncryptInit_ex(c.get(),EVP_aes_256_gcm(),nullptr,k.data(),n.data()));int len=0,total=0;check(EVP_EncryptUpdate(c.get(),nullptr,&len,a.data(),int(a.size())));Bytes out(p.size()+16);check(EVP_EncryptUpdate(c.get(),out.data(),&len,p.data(),int(p.size())));total=len;check(EVP_EncryptFinal_ex(c.get(),out.data()+total,&len));total+=len;out.resize(total+16);check(EVP_CIPHER_CTX_ctrl(c.get(),EVP_CTRL_GCM_GET_TAG,16,out.data()+total));return out;}
Bytes open_gcm(const Bytes& k,const Bytes& n,const Bytes& a,const Bytes& s){if(k.size()!=32||n.size()!=12||s.size()<16)throw std::runtime_error("paquete invalido");Ctx c(EVP_CIPHER_CTX_new(),EVP_CIPHER_CTX_free);if(!c)throw std::runtime_error("EVP ctx");check(EVP_DecryptInit_ex(c.get(),EVP_aes_256_gcm(),nullptr,k.data(),n.data()));int len=0,total=0;check(EVP_DecryptUpdate(c.get(),nullptr,&len,a.data(),int(a.size())));Bytes p(s.size());check(EVP_DecryptUpdate(c.get(),p.data(),&len,s.data(),int(s.size()-16)));total=len;check(EVP_CIPHER_CTX_ctrl(c.get(),EVP_CTRL_GCM_SET_TAG,16,const_cast<Byte*>(s.data()+s.size()-16)));if(EVP_DecryptFinal_ex(c.get(),p.data()+total,&len)!=1){wipe(p);throw std::runtime_error("AES-GCM: etiqueta incorrecta");}p.resize(total+len);return p;}
