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

#include "identity.h"
#include "helpers.h"
#include <vector>

namespace trellis {

Napi::FunctionReference Identity::constructor_;

void Identity::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisIdentity", {
        StaticMethod<&Identity::Generate>("generate"),
        StaticMethod<&Identity::Save>("save"),
        StaticMethod<&Identity::Load>("load"),
        StaticMethod<&Identity::DefaultPath>("defaultPath"),
        InstanceAccessor<&Identity::GetFingerprint>("fingerprint"),
        InstanceAccessor<&Identity::GetPublicBundle>("publicBundle"),
        InstanceMethod<&Identity::Sign>("sign"),
        InstanceMethod<&Identity::Verify>("verify"),
        InstanceMethod<&Identity::Destroy>("destroy"),
        InstanceMethod<&Identity::BackupSign>("backupSign"),
        InstanceMethod<&Identity::BackupVerify>("backupVerify"),
        InstanceMethod<&Identity::Export>("exportIdentity"),
        StaticMethod<&Identity::Import>("importIdentity"),
        StaticMethod<&Identity::SplitSecret>("splitSecret"),
        StaticMethod<&Identity::ReconstructSecret>("reconstructSecret"),
        InstanceMethod<&Identity::KemKeypair>("kemKeypair"),
        InstanceMethod<&Identity::EmergencyRekey>("emergencyRekey"),
        StaticMethod<&Identity::VerifyRekey>("verifyRekey"),
        InstanceMethod<&Identity::PublicSerialize>("publicSerialize"),
        StaticMethod<&Identity::PublicDeserialize>("publicDeserialize"),
        StaticMethod<&Identity::FingerprintFromPublic>("fingerprintFromPublic"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisIdentity", func);
}

Napi::Object Identity::NewInstance(Napi::Env env, const trellis_identity_t* src) {
    auto obj = constructor_.New({});
    auto* self = Napi::ObjectWrap<Identity>::Unwrap(obj);
    if (!self) {
        Napi::Error::New(env, "failed to unwrap identity").ThrowAsJavaScriptException();
        return obj;
    }
    if (src) {
        memcpy(&self->id_, src, sizeof(trellis_identity_t));
        self->owned_ = false;
    }
    return obj;
}

Identity::Identity(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Identity>(info), id_{}, owned_(false) {}

Identity::~Identity() {
    if (owned_) {
        trellis_identity_destroy(&id_);
    }
}

Napi::Value Identity::Generate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    auto obj = constructor_.New({});
    auto* self = Napi::ObjectWrap<Identity>::Unwrap(obj);
    if (!self) {
        Napi::Error::New(env, "failed to unwrap identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_identity_generate(&self->id_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("identity generate failed: ") +
                         trellis_err_str(err)).ThrowAsJavaScriptException();
        return env.Undefined();
    }
    self->owned_ = true;
    return obj;
}

Napi::Value Identity::Save(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (identity: TrellisIdentity, path: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!id) {
        Napi::TypeError::New(env, "argument is not a TrellisIdentity")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto path = info[1].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_identity_save(id->raw(), path.c_str());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("identity save failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Identity::Load(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected path string")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto path = info[0].As<Napi::String>().Utf8Value();
    auto obj = constructor_.New({});
    auto* self = Napi::ObjectWrap<Identity>::Unwrap(obj);
    if (!self) {
        Napi::Error::New(env, "failed to unwrap identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_identity_load(path.c_str(), &self->id_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("identity load failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    self->owned_ = true;
    return obj;
}

Napi::Value Identity::DefaultPath(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    char* path = trellis_identity_default_path();
    if (!path) {
        return env.Null();
    }
    auto result = Napi::String::New(env, path);
    free(path);
    return result;
}

Napi::Value Identity::GetFingerprint(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    char* hex = trellis_fingerprint_hex(&id_.fingerprint);
    if (!hex) {
        return env.Null();
    }
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

Napi::Value Identity::GetPublicBundle(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_identity_public_t pub;
    trellis_identity_public_from(&id_, &pub);

    uint8_t buf[8192];
    size_t len = trellis_identity_public_serialize(&pub, buf, sizeof(buf));
    if (len == 0) {
        Napi::Error::New(env, "failed to serialize public bundle")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, buf, len);
}

Napi::Value Identity::Sign(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer argument")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_signature_t sig;

    trellis_err_t err = trellis_identity_sign(&id_, buf.Data(), buf.Length(), &sig);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("sign failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("ed25519",
               Napi::Buffer<uint8_t>::Copy(env, sig.ed25519_sig, TRELLIS_ED25519_SIG_LEN));
    result.Set("mlDsa",
               Napi::Buffer<uint8_t>::Copy(env, sig.ml_dsa_sig, TRELLIS_ML_DSA_87_SIG_LEN));
    return result;
}

Napi::Value Identity::Verify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (Buffer, { ed25519: Buffer, mlDsa: Buffer })")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    auto sigObj = info[1].As<Napi::Object>();

    if (!sigObj.Has("ed25519") || !sigObj.Has("mlDsa")) {
        Napi::TypeError::New(env, "signature must have ed25519 and mlDsa fields")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto ed = sigObj.Get("ed25519").As<Napi::Buffer<uint8_t>>();
    auto ml = sigObj.Get("mlDsa").As<Napi::Buffer<uint8_t>>();

    trellis_signature_t sig;
    memcpy(sig.ed25519_sig, ed.Data(),
           std::min(ed.Length(), (size_t)TRELLIS_ED25519_SIG_LEN));
    memcpy(sig.ml_dsa_sig, ml.Data(),
           std::min(ml.Length(), (size_t)TRELLIS_ML_DSA_87_SIG_LEN));

    trellis_identity_public_t pub;
    trellis_identity_public_from(&id_, &pub);

    trellis_err_t err = trellis_identity_verify(&pub, data.Data(), data.Length(), &sig);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

void Identity::Destroy(const Napi::CallbackInfo&) {
    if (owned_) {
        trellis_identity_destroy(&id_);
        owned_ = false;
    }
}

Napi::Value Identity::BackupSign(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer argument").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    uint8_t sig[TRELLIS_SLH_DSA_SIG_LEN];
    size_t sig_len = sizeof(sig);
    trellis_err_t err = trellis_identity_backup_sign(&id_, data.Data(), data.Length(), sig, &sig_len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("backupSign failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, sig, sig_len);
}

Napi::Value Identity::BackupVerify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (data: Buffer, signature: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    auto sig = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_identity_public_from(&id_, &pub);
    trellis_err_t err = trellis_identity_backup_verify(&pub, data.Data(), data.Length(),
                                                        sig.Data(), sig.Length());
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Identity::Export(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected password string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto password = info[0].As<Napi::String>().Utf8Value();
    uint8_t *blob = nullptr;
    size_t blob_len = 0;
    trellis_err_t err = trellis_identity_export(&id_, password.c_str(), password.size(),
                                                 &blob, &blob_len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("export failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, blob, blob_len);
    free(blob);
    return result;
}

Napi::Value Identity::Import(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (blob: Buffer, password: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto blob = info[0].As<Napi::Buffer<uint8_t>>();
    auto password = info[1].As<Napi::String>().Utf8Value();

    auto obj = constructor_.New({});
    auto *self = Napi::ObjectWrap<Identity>::Unwrap(obj);
    if (!self) {
        Napi::Error::New(env, "failed to unwrap identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_identity_import(blob.Data(), blob.Length(),
                                                 password.c_str(), password.size(),
                                                 &self->id_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("import failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    self->owned_ = true;
    return obj;
}

Napi::Value Identity::SplitSecret(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsBuffer() || !info[1].IsNumber() ||
        !info[2].IsNumber() || !info[3].IsString()) {
        Napi::TypeError::New(env, "expected (secret: Buffer, k: number, n: number, fingerprint: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto secret = info[0].As<Napi::Buffer<uint8_t>>();
    int k = info[1].As<Napi::Number>().Int32Value();
    int n = info[2].As<Napi::Number>().Int32Value();
    auto fpHex = info[3].As<Napi::String>().Utf8Value();

    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    std::vector<uint8_t*> sharePtrs(n, nullptr);
    std::vector<size_t> shareLens(n, 0);
    trellis_err_t err = trellis_identity_split_secret(secret.Data(), secret.Length(),
                                                       k, n, &fp,
                                                       sharePtrs.data(), shareLens.data());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("splitSecret failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto arr = Napi::Array::New(env, n);
    for (int i = 0; i < n; i++) {
        arr.Set(static_cast<uint32_t>(i),
                Napi::Buffer<uint8_t>::Copy(env, sharePtrs[i], shareLens[i]));
        free(sharePtrs[i]);
    }
    return arr;
}

Napi::Value Identity::ReconstructSecret(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsArray() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (shares: Buffer[], secretLen: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto sharesArr = info[0].As<Napi::Array>();
    size_t secretLen = static_cast<size_t>(info[1].As<Napi::Number>().Uint32Value());
    uint32_t k = sharesArr.Length();

    std::vector<const uint8_t*> sharesPtrs(k);
    std::vector<size_t> shareLens(k);
    for (uint32_t i = 0; i < k; i++) {
        if (!sharesArr.Get(i).IsBuffer()) {
            Napi::TypeError::New(env, "shares array must contain only Buffers").ThrowAsJavaScriptException();
            return env.Undefined();
        }
        auto buf = sharesArr.Get(i).As<Napi::Buffer<uint8_t>>();
        sharesPtrs[i] = buf.Data();
        shareLens[i] = buf.Length();
    }

    auto out = std::vector<uint8_t>(secretLen);
    trellis_err_t err = trellis_identity_reconstruct_secret(
        sharesPtrs.data(), shareLens.data(), static_cast<int>(k),
        out.data(), secretLen);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("reconstructSecret failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, out.data(), secretLen);
}

Napi::Value Identity::KemKeypair(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uint8_t pk[4096];
    uint8_t sk[4096];

    trellis_err_t err = trellis_identity_kem_keypair(&id_, pk, sizeof(pk), sk, sizeof(sk));
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("kemKeypair failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    size_t pk_len = TRELLIS_X25519_PK_LEN + TRELLIS_ML_KEM_1024_PK_LEN;
    size_t sk_len = TRELLIS_X25519_SK_LEN + TRELLIS_ML_KEM_1024_SK_LEN;

    auto result = Napi::Object::New(env);
    result.Set("pk", Napi::Buffer<uint8_t>::Copy(env, pk, pk_len));
    result.Set("sk", Napi::Buffer<uint8_t>::Copy(env, sk, sk_len));
    return result;
}

Napi::Value Identity::EmergencyRekey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected new TrellisIdentity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *newId = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!newId) {
        Napi::TypeError::New(env, "argument is not a TrellisIdentity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t *record = nullptr;
    size_t record_len = 0;
    trellis_err_t err = trellis_identity_emergency_rekey(&id_, newId->raw(), &record, &record_len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("emergencyRekey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, record, record_len);
    free(record);
    return result;
}

Napi::Value Identity::VerifyRekey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (record: Buffer, slhDsaPk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto record = info[0].As<Napi::Buffer<uint8_t>>();
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    if (pk.Length() < TRELLIS_SLH_DSA_PK_LEN) {
        Napi::TypeError::New(env, "slhDsaPk must be at least 64 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t newFp;
    trellis_err_t err = trellis_identity_verify_rekey(record.Data(), record.Length(),
                                                       pk.Data(), &newFp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("verifyRekey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    char *hex = trellis_fingerprint_hex(&newFp);
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

Napi::Value Identity::PublicSerialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_identity_public_t pub;
    trellis_identity_public_from(&id_, &pub);
    uint8_t buf[8192];
    size_t len = trellis_identity_public_serialize(&pub, buf, sizeof(buf));
    if (len == 0) {
        Napi::Error::New(env, "publicSerialize failed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, buf, len);
}

Napi::Value Identity::PublicDeserialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(buf.Data(), buf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("publicDeserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t outBuf[8192];
    size_t outLen = trellis_identity_public_serialize(&pub, outBuf, sizeof(outBuf));
    return Napi::Buffer<uint8_t>::Copy(env, outBuf, outLen);
}

Napi::Value Identity::FingerprintFromPublic(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected public bundle Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(buf.Data(), buf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("invalid public bundle: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    err = trellis_identity_fingerprint(&pub, &fp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("fingerprint failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    char *hex = trellis_fingerprint_hex(&fp);
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

// --- Handshake ---
Napi::FunctionReference Handshake::constructor_;

void Handshake::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisHandshake", {
        InstanceMethod<&Handshake::CreateMsg1>("createMsg1"),
        InstanceMethod<&Handshake::ProcessMsg1>("processMsg1"),
        InstanceMethod<&Handshake::ProcessMsg2>("processMsg2"),
        InstanceMethod<&Handshake::ProcessMsg3>("processMsg3"),
        InstanceAccessor<&Handshake::GetState>("state"),
        InstanceMethod<&Handshake::SessionKey>("sessionKey"),
        InstanceMethod<&Handshake::RemoteIdentity>("remoteIdentity"),
        InstanceMethod<&Handshake::RemoteEphKem>("remoteEphKem"),
        InstanceMethod<&Handshake::LocalEphKem>("localEphKem"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisHandshake", func);
}

Handshake::Handshake(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Handshake>(info), hs_(nullptr) {
    auto env = info.Env();

    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (TrellisIdentity, role)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto* identity = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!identity) {
        Napi::TypeError::New(env, "argument is not a TrellisIdentity").ThrowAsJavaScriptException();
        return;
    }
    auto role = static_cast<trellis_handshake_role_t>(info[1].As<Napi::Number>().Int32Value());

    hs_ = trellis_handshake_new(identity->raw(), role);
    if (!hs_) {
        Napi::Error::New(env, "failed to create handshake").ThrowAsJavaScriptException();
    }
}

Handshake::~Handshake() {
    if (hs_) {
        trellis_handshake_free(hs_);
    }
}

Napi::Value Handshake::CreateMsg1(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {};

    trellis_err_t err = trellis_handshake_create_msg1(hs_, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("createMsg1 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value Handshake::ProcessMsg1(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto msg = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};

    trellis_err_t err = trellis_handshake_process_msg1(hs_, msg.Data(), msg.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("processMsg1 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value Handshake::ProcessMsg2(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto msg = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};

    trellis_err_t err = trellis_handshake_process_msg2(hs_, msg.Data(), msg.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("processMsg2 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value Handshake::ProcessMsg3(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto msg = info[0].As<Napi::Buffer<uint8_t>>();

    trellis_err_t err = trellis_handshake_process_msg3(hs_, msg.Data(), msg.Length());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("processMsg3 failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return env.Undefined();
}

Napi::Value Handshake::GetState(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
                             static_cast<int>(trellis_handshake_state(hs_)));
}

Napi::Value Handshake::SessionKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t key[TRELLIS_AES_KEY_LEN];

    trellis_err_t err = trellis_handshake_session_key(hs_, key);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("sessionKey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, key, TRELLIS_AES_KEY_LEN);
}

Napi::Value Handshake::RemoteIdentity(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_identity_public_t pub;

    trellis_err_t err = trellis_handshake_remote_identity(hs_, &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("remoteIdentity failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    size_t needed = trellis_identity_public_serialize(&pub, NULL, 0);
    if (needed == 0) {
        Napi::Error::New(env, "failed to serialize remote identity")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = new uint8_t[needed];
    size_t len = trellis_identity_public_serialize(&pub, buf, needed);
    auto result = Napi::Buffer<uint8_t>::Copy(env, buf, len);
    delete[] buf;
    return result;
}

Napi::Value Handshake::RemoteEphKem(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t x25519_pk[TRELLIS_X25519_PK_LEN];
    uint8_t ml_kem_pk[TRELLIS_ML_KEM_1024_PK_LEN];

    trellis_err_t err = trellis_handshake_remote_eph_kem(hs_, x25519_pk, ml_kem_pk);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("remoteEphKem failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("x25519Pk", Napi::Buffer<uint8_t>::Copy(env, x25519_pk, TRELLIS_X25519_PK_LEN));
    result.Set("mlKemPk", Napi::Buffer<uint8_t>::Copy(env, ml_kem_pk, TRELLIS_ML_KEM_1024_PK_LEN));
    return result;
}

Napi::Value Handshake::LocalEphKem(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!hs_) {
        Napi::Error::New(env, "handshake has been destroyed or failed to initialize").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_kem_keypair_t kp;

    trellis_err_t err = trellis_handshake_local_eph_kem(hs_, &kp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("localEphKem failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("x25519Pk", Napi::Buffer<uint8_t>::Copy(env, kp.x25519_pk, TRELLIS_X25519_PK_LEN));
    result.Set("x25519Sk", Napi::Buffer<uint8_t>::Copy(env, kp.x25519_sk, TRELLIS_X25519_SK_LEN));
    result.Set("mlKemPk", Napi::Buffer<uint8_t>::Copy(env, kp.ml_kem_pk, TRELLIS_ML_KEM_1024_PK_LEN));
    result.Set("mlKemSk", Napi::Buffer<uint8_t>::Copy(env, kp.ml_kem_sk, TRELLIS_ML_KEM_1024_SK_LEN));
    return result;
}

}  // namespace trellis
