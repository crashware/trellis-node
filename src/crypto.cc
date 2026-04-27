/*
===============================================================================
                                Author: cRash
                            Date: April 25th, 2026
                Comments: Special thanks to Kate and everyone 
                who's ever believed in me -- you're the best!
===============================================================================
                                                               :
                                                              ::
                                                             ::
                                                             ::
                                                            ::
                                                            ::
                                              __           ::
                   _..-'/-¯¯--/_          ,.--. ''.     |`\=,..
                -:--.---''-..  /_         |\\_\..  \    `-.=._/
                .-|¯         '.  \         \_ \-`/\ |    ::`
                  /  @  \      \  -_   _..--|-\¯¯``'--.-/_\
                  |   .-'|      \  \\-'\_/     ¯/-.|-.\_\_/
                  \_./` /        \_//-''/    .-'
                       |           '-/'@====/              _.--.
                   __.'             /¯¯'-. \-'.          _/   /¯'
                .''____|   /       |'--\__\/-._        .'    |
                 \ \_. \  |       _| -/        \-.__  /     /
                  \___\ '/   _.  ('-..| /       '_  ''   _.'
                        /  .'     ¯¯¯¯ /        | ``'--''
                       (  / ¯```¯¯¯¯¯|-|        |
                        \ \_.         \ \      /
                         \___\         '.'.   /
                                         /    |
                                        /   .'
                                       /  .' |
                                     .'  / \  \
                                    /___| /___'
===============================================================================
"
                               ==Phrack Inc.==

                    Volume One, Issue 7, Phile 3 of 10

=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
The following was written shortly after my arrest...

                       \/\The Conscience of a Hacker/\/

                                      by

                               +++The Mentor+++

                          Written on January 8, 1986
=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

        Another one got caught today, it's all over the papers.  "Teenager
Arrested in Computer Crime Scandal", "Hacker Arrested after Bank Tampering"...
        Damn kids.  They're all alike.

        But did you, in your three-piece psychology and 1950's technobrain,
ever take a look behind the eyes of the hacker?  Did you ever wonder what
made him tick, what forces shaped him, what may have molded him?
        I am a hacker, enter my world...
        Mine is a world that begins with school... I'm smarter than most of
the other kids, this crap they teach us bores me...
        Damn underachiever.  They're all alike.

        I'm in junior high or high school.  I've listened to teachers explain
for the fifteenth time how to reduce a fraction.  I understand it.  "No, Ms.
Smith, I didn't show my work.  I did it in my head..."
        Damn kid.  Probably copied it.  They're all alike.

        I made a discovery today.  I found a computer.  Wait a second, this is
cool.  It does what I want it to.  If it makes a mistake, it's because I
screwed it up.  Not because it doesn't like me...
                Or feels threatened by me...
                Or thinks I'm a smart ass...
                Or doesn't like teaching and shouldn't be here...
        Damn kid.  All he does is play games.  They're all alike.

        And then it happened... a door opened to a world... rushing through
the phone line like heroin through an addict's veins, an electronic pulse is
sent out, a refuge from the day-to-day incompetencies is sought... a board is
found.
        "This is it... this is where I belong..."
        I know everyone here... even if I've never met them, never talked to
them, may never hear from them again... I know you all...
        Damn kid.  Tying up the phone line again.  They're all alike...

        You bet your ass we're all alike... we've been spoon-fed baby food at
school when we hungered for steak... the bits of meat that you did let slip
through were pre-chewed and tasteless.  We've been dominated by sadists, or
ignored by the apathetic.  The few that had something to teach found us will-
ing pupils, but those few are like drops of water in the desert.

        This is our world now... the world of the electron and the switch, the
beauty of the baud.  We make use of a service already existing without paying
for what could be dirt-cheap if it wasn't run by profiteering gluttons, and
you call us criminals.  We explore... and you call us criminals.  We seek
after knowledge... and you call us criminals.  We exist without skin color,
without nationality, without religious bias... and you call us criminals.
You build atomic bombs, you wage wars, you murder, cheat, and lie to us
and try to make us believe it's for our own good, yet we're the criminals.

        Yes, I am a criminal.  My crime is that of curiosity.  My crime is
that of judging people by what they say and think, not what they look like.
My crime is that of outsmarting you, something that you will never forgive me
for.

        I am a hacker, and this is my manifesto.  You may stop this individual,
but you can't stop us all... after all, we're all alike.

                               +++The Mentor+++
"
===============================================================================
                                 .,ad88888ba,.    
                             .,ad8888888888888a,  
                            d8P"""98888P"""98888b,
                            9b    d8888,    `9888B
                          ,d88aaa8888888b,,,d888P'
                         d8888888888888888888888b 
                        d888888P""98888888888888P 
                        88888P'    9888888888888  
                        `98P'       9888888888P'  
                                     `"9888P"'    
                                        `"'
===============================================================================
*/

#include "crypto.h"
#include "helpers.h"
#include <vector>

namespace trellis {

void Crypto::Init(Napi::Env env, Napi::Object exports) {
    auto crypto = Napi::Object::New(env);

    crypto.Set("shake256", Napi::Function::New(env, Shake256, "shake256"));
    crypto.Set("hkdfShake256", Napi::Function::New(env, HkdfShake256, "hkdfShake256"));
    crypto.Set("aes256gcmEncrypt", Napi::Function::New(env, Aes256GcmEncrypt, "aes256gcmEncrypt"));
    crypto.Set("aes256gcmDecrypt", Napi::Function::New(env, Aes256GcmDecrypt, "aes256gcmDecrypt"));
    crypto.Set("kmac256", Napi::Function::New(env, Kmac256, "kmac256"));
    crypto.Set("kemKeygen", Napi::Function::New(env, KemKeygen, "kemKeygen"));
    crypto.Set("kemEncaps", Napi::Function::New(env, KemEncaps, "kemEncaps"));
    crypto.Set("kemDecaps", Napi::Function::New(env, KemDecaps, "kemDecaps"));
    crypto.Set("elligator2Keygen", Napi::Function::New(env, Elligator2Keygen, "elligator2Keygen"));
    crypto.Set("elligator2Decode", Napi::Function::New(env, Elligator2Decode, "elligator2Decode"));
    crypto.Set("elligator2Encode", Napi::Function::New(env, Elligator2Encode, "elligator2Encode"));
    crypto.Set("handshakeObfuscate", Napi::Function::New(env, HandshakeObfuscate, "handshakeObfuscate"));
    crypto.Set("handshakeDeobfuscate", Napi::Function::New(env, HandshakeDeobfuscate, "handshakeDeobfuscate"));
    crypto.Set("deriveObfsKey", Napi::Function::New(env, DeriveObfsKey, "deriveObfsKey"));
    crypto.Set("deriveObfsKeyEpoch", Napi::Function::New(env, DeriveObfsKeyEpoch, "deriveObfsKeyEpoch"));
    crypto.Set("errStr", Napi::Function::New(env, ErrStr, "errStr"));
    crypto.Set("nowMs", Napi::Function::New(env, NowMs, "nowMs"));
    crypto.Set("cryptoInit", Napi::Function::New(env, CryptoInitFn, "cryptoInit"));
    crypto.Set("cryptoCleanup", Napi::Function::New(env, CryptoCleanupFn, "cryptoCleanup"));
    crypto.Set("fingerprintEq", Napi::Function::New(env, FingerprintEq, "fingerprintEq"));
    crypto.Set("fingerprintHex", Napi::Function::New(env, FingerprintHex, "fingerprintHex"));

    exports.Set("crypto", crypto);

    trellis_crypto_init();
}

Napi::Value Crypto::Shake256(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (Buffer, number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto input = info[0].As<Napi::Buffer<uint8_t>>();
    auto outLen = info[1].As<Napi::Number>().Uint32Value();

    std::vector<uint8_t> out(outLen);
    trellis_err_t err = trellis_shake256(input.Data(), input.Length(), out.data(), outLen);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("shake256 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, out.data(), outLen);
}

Napi::Value Crypto::HkdfShake256(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsBuffer() || !info[1].IsBuffer() ||
        !info[2].IsBuffer() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "expected (ikm: Buffer, salt: Buffer, info: Buffer, okmLen: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto ikm  = info[0].As<Napi::Buffer<uint8_t>>();
    auto salt = info[1].As<Napi::Buffer<uint8_t>>();
    auto inf  = info[2].As<Napi::Buffer<uint8_t>>();
    auto okmLen = info[3].As<Napi::Number>().Uint32Value();

    std::vector<uint8_t> okm(okmLen);
    trellis_err_t err = trellis_hkdf_shake256(
        ikm.Data(), ikm.Length(),
        salt.Data(), salt.Length(),
        inf.Data(), inf.Length(),
        okm.data(), okmLen);

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("hkdfShake256 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, okm.data(), okmLen);
}

Napi::Value Crypto::Aes256GcmEncrypt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsBuffer()) {
        Napi::TypeError::New(env, "expected (key: Buffer, nonce: Buffer, plaintext: Buffer, ad?: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key   = info[0].As<Napi::Buffer<uint8_t>>();
    auto nonce = info[1].As<Napi::Buffer<uint8_t>>();
    auto pt    = info[2].As<Napi::Buffer<uint8_t>>();

    const uint8_t* ad_ptr = nullptr;
    size_t ad_len = 0;
    if (info.Length() > 3 && info[3].IsBuffer()) {
        auto ad = info[3].As<Napi::Buffer<uint8_t>>();
        ad_ptr = ad.Data();
        ad_len = ad.Length();
    }

    std::vector<uint8_t> ct(pt.Length());
    uint8_t tag[TRELLIS_AES_TAG_LEN];

    trellis_err_t err = trellis_aes256gcm_encrypt(
        key.Data(), nonce.Data(),
        pt.Data(), pt.Length(),
        ad_ptr, ad_len,
        ct.data(), tag);

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("aes256gcm encrypt failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("ciphertext", Napi::Buffer<uint8_t>::Copy(env, ct.data(), ct.size()));
    result.Set("tag", Napi::Buffer<uint8_t>::Copy(env, tag, TRELLIS_AES_TAG_LEN));
    return result;
}

Napi::Value Crypto::Aes256GcmDecrypt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsBuffer() || !info[1].IsBuffer() ||
        !info[2].IsBuffer() || !info[3].IsBuffer()) {
        Napi::TypeError::New(env, "expected (key: Buffer, nonce: Buffer, ciphertext: Buffer, tag: Buffer, ad?: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key   = info[0].As<Napi::Buffer<uint8_t>>();
    auto nonce = info[1].As<Napi::Buffer<uint8_t>>();
    auto ct    = info[2].As<Napi::Buffer<uint8_t>>();
    auto tag   = info[3].As<Napi::Buffer<uint8_t>>();

    const uint8_t* ad_ptr = nullptr;
    size_t ad_len = 0;
    if (info.Length() > 4 && info[4].IsBuffer()) {
        auto ad = info[4].As<Napi::Buffer<uint8_t>>();
        ad_ptr = ad.Data();
        ad_len = ad.Length();
    }

    std::vector<uint8_t> pt(ct.Length());
    trellis_err_t err = trellis_aes256gcm_decrypt(
        key.Data(), nonce.Data(),
        ct.Data(), ct.Length(),
        ad_ptr, ad_len,
        tag.Data(), pt.data());

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("aes256gcm decrypt failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, pt.data(), pt.size());
}

Napi::Value Crypto::Kmac256(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsBuffer() || !info[1].IsBuffer() ||
        !info[2].IsBuffer() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "expected (key: Buffer, data: Buffer, custom: Buffer, outLen: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key    = info[0].As<Napi::Buffer<uint8_t>>();
    auto data   = info[1].As<Napi::Buffer<uint8_t>>();
    auto custom = info[2].As<Napi::Buffer<uint8_t>>();
    auto outLen = info[3].As<Napi::Number>().Uint32Value();

    std::vector<uint8_t> out(outLen);
    trellis_err_t err = trellis_kmac256(
        key.Data(), key.Length(),
        data.Data(), data.Length(),
        custom.Data(), custom.Length(),
        out.data(), outLen);

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("kmac256 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, out.data(), outLen);
}

Napi::Value Crypto::KemKeygen(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_kem_keypair_t kp;
    trellis_err_t err = trellis_kem_keygen(&kp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("kemKeygen failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto obj = Napi::Object::New(env);
    obj.Set("x25519Pk", Napi::Buffer<uint8_t>::Copy(env, kp.x25519_pk, TRELLIS_X25519_PK_LEN));
    obj.Set("x25519Sk", Napi::Buffer<uint8_t>::Copy(env, kp.x25519_sk, TRELLIS_X25519_SK_LEN));
    obj.Set("mlKemPk", Napi::Buffer<uint8_t>::Copy(env, kp.ml_kem_pk, TRELLIS_ML_KEM_1024_PK_LEN));
    obj.Set("mlKemSk", Napi::Buffer<uint8_t>::Copy(env, kp.ml_kem_sk, TRELLIS_ML_KEM_1024_SK_LEN));
    return obj;
}

Napi::Value Crypto::KemEncaps(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (peerX25519Pk: Buffer, peerMlKemPk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pkBuf = info[0].As<Napi::Buffer<uint8_t>>();
    auto mlPkBuf = info[1].As<Napi::Buffer<uint8_t>>();
    if (pkBuf.Length() < TRELLIS_X25519_PK_LEN) {
        Napi::TypeError::New(env, "peerX25519Pk buffer too short (expected at least 32 bytes)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (mlPkBuf.Length() < TRELLIS_ML_KEM_1024_PK_LEN) {
        Napi::TypeError::New(env, "peerMlKemPk buffer too short (expected at least 1568 bytes)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_kem_encaps_result_t result;
    trellis_err_t err = trellis_kem_encaps(pkBuf.Data(), mlPkBuf.Data(), &result);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("kemEncaps failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto obj = Napi::Object::New(env);
    obj.Set("x25519Pk", Napi::Buffer<uint8_t>::Copy(env, result.x25519_pk, TRELLIS_X25519_PK_LEN));
    obj.Set("mlKemCt", Napi::Buffer<uint8_t>::Copy(env, result.ml_kem_ct, TRELLIS_ML_KEM_1024_CT_LEN));
    obj.Set("sharedSecret", Napi::Buffer<uint8_t>::Copy(env, result.shared_secret, TRELLIS_ML_KEM_1024_SS_LEN));
    return obj;
}

Napi::Value Crypto::KemDecaps(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsObject() || !info[1].IsBuffer() || !info[2].IsBuffer()) {
        Napi::TypeError::New(env, "expected (keypair: {x25519Pk,x25519Sk,mlKemPk,mlKemSk}, peerX25519Pk: Buffer, mlKemCt: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto kpObj = info[0].As<Napi::Object>();
    auto peerPk = info[1].As<Napi::Buffer<uint8_t>>();
    auto ct = info[2].As<Napi::Buffer<uint8_t>>();

    if (peerPk.Length() < TRELLIS_X25519_PK_LEN) {
        Napi::TypeError::New(env, "peerX25519Pk buffer too short (expected at least 32 bytes)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (ct.Length() < TRELLIS_ML_KEM_1024_CT_LEN) {
        Napi::TypeError::New(env, "mlKemCt buffer too short (expected at least 1568 bytes)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (!kpObj.Get("x25519Pk").IsBuffer() || !kpObj.Get("x25519Sk").IsBuffer() ||
        !kpObj.Get("mlKemPk").IsBuffer() || !kpObj.Get("mlKemSk").IsBuffer()) {
        Napi::TypeError::New(env, "keypair must have x25519Pk, x25519Sk, mlKemPk, mlKemSk as Buffers")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto x25519Pk = kpObj.Get("x25519Pk").As<Napi::Buffer<uint8_t>>();
    auto x25519Sk = kpObj.Get("x25519Sk").As<Napi::Buffer<uint8_t>>();
    auto mlKemPk = kpObj.Get("mlKemPk").As<Napi::Buffer<uint8_t>>();
    auto mlKemSk = kpObj.Get("mlKemSk").As<Napi::Buffer<uint8_t>>();
    if (x25519Pk.Length() < TRELLIS_X25519_PK_LEN || x25519Sk.Length() < TRELLIS_X25519_SK_LEN ||
        mlKemPk.Length() < TRELLIS_ML_KEM_1024_PK_LEN || mlKemSk.Length() < TRELLIS_ML_KEM_1024_SK_LEN) {
        Napi::TypeError::New(env, "keypair buffer(s) too short (x25519Pk/Sk: 32 bytes, mlKemPk: 1568 bytes, mlKemSk: 3168 bytes)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_kem_keypair_t kp;
    memcpy(kp.x25519_pk, x25519Pk.Data(), TRELLIS_X25519_PK_LEN);
    memcpy(kp.x25519_sk, x25519Sk.Data(), TRELLIS_X25519_SK_LEN);
    memcpy(kp.ml_kem_pk, mlKemPk.Data(), TRELLIS_ML_KEM_1024_PK_LEN);
    memcpy(kp.ml_kem_sk, mlKemSk.Data(), TRELLIS_ML_KEM_1024_SK_LEN);

    uint8_t ss[TRELLIS_ML_KEM_1024_SS_LEN];
    trellis_err_t err = trellis_kem_decaps(&kp, peerPk.Data(), ct.Data(), ss);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("kemDecaps failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, ss, TRELLIS_ML_KEM_1024_SS_LEN);
}

Napi::Value Crypto::Elligator2Keygen(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uint8_t sk[32], pk[32], repr[32];
    trellis_err_t err = trellis_elligator2_keygen(sk, pk, repr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("elligator2Keygen failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto obj = Napi::Object::New(env);
    obj.Set("sk", Napi::Buffer<uint8_t>::Copy(env, sk, 32));
    obj.Set("pk", Napi::Buffer<uint8_t>::Copy(env, pk, 32));
    obj.Set("repr", Napi::Buffer<uint8_t>::Copy(env, repr, 32));
    return obj;
}

Napi::Value Crypto::Elligator2Decode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected repr Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto repr = info[0].As<Napi::Buffer<uint8_t>>();
    uint8_t pk[32];
    trellis_err_t err = trellis_elligator2_decode(repr.Data(), pk);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("elligator2Decode failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, pk, 32);
}

Napi::Value Crypto::Elligator2Encode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected pk Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[0].As<Napi::Buffer<uint8_t>>();
    uint8_t repr[32];
    trellis_err_t err = trellis_elligator2_encode(pk.Data(), repr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("elligator2Encode failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, repr, 32);
}

Napi::Value Crypto::HandshakeObfuscate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (msg: Buffer, obfsKey: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto msg = info[0].As<Napi::Buffer<uint8_t>>();
    auto key = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {0};
    trellis_err_t err = trellis_handshake_obfuscate(msg.Data(), msg.Length(), key.Data(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("handshakeObfuscate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Crypto::HandshakeDeobfuscate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (data: Buffer, obfsKey: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    auto key = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {0};
    trellis_err_t err = trellis_handshake_deobfuscate(data.Data(), data.Length(), key.Data(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("handshakeDeobfuscate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Crypto::DeriveObfsKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected serverPk Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[0].As<Napi::Buffer<uint8_t>>();
    uint8_t key[TRELLIS_OBFS_KEY_LEN];
    trellis_err_t err = trellis_derive_obfs_key(pk.Data(), pk.Length(), key);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deriveObfsKey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, key, TRELLIS_OBFS_KEY_LEN);
}

Napi::Value Crypto::DeriveObfsKeyEpoch(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (serverPk: Buffer, epoch: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[0].As<Napi::Buffer<uint8_t>>();
    uint64_t epoch = static_cast<uint64_t>(info[1].As<Napi::Number>().DoubleValue());
    uint8_t key[TRELLIS_OBFS_KEY_LEN];
    trellis_err_t err = trellis_derive_obfs_key_epoch(pk.Data(), pk.Length(), epoch, key);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deriveObfsKeyEpoch failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, key, TRELLIS_OBFS_KEY_LEN);
}

Napi::Value Crypto::ErrStr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (errCode: number)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto errCode = static_cast<trellis_err_t>(info[0].As<Napi::Number>().Int32Value());
    const char *str = trellis_err_str(errCode);
    return Napi::String::New(env, str ? str : "unknown error");
}

Napi::Value Crypto::NowMs(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), static_cast<double>(trellis_now_ms()));
}

Napi::Value Crypto::CryptoInitFn(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_err_t err = trellis_crypto_init();
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("crypto init failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Crypto::CryptoCleanupFn(const Napi::CallbackInfo& info) {
    trellis_crypto_cleanup();
    return info.Env().Undefined();
}

Napi::Value Crypto::FingerprintEq(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (a: string, b: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t a, b;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), a) ||
        !HexToFingerprint(info[1].As<Napi::String>().Utf8Value(), b)) {
        Napi::TypeError::New(env, "invalid fingerprint hex")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_fingerprint_eq(&a, &b));
}

Napi::Value Crypto::FingerprintHex(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    if (buf.Length() < TRELLIS_FINGERPRINT_LEN) {
        Napi::TypeError::New(env, "fingerprint buffer too short")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    memcpy(fp.bytes, buf.Data(), TRELLIS_FINGERPRINT_LEN);
    char* hex = trellis_fingerprint_hex(&fp);
    if (!hex) return env.Null();
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

}  // namespace trellis
