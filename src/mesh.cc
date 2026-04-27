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

#include "mesh.h"
#include "identity.h"
#include "helpers.h"
#include <vector>

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference Mesh::constructor_;

void Mesh::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisMesh", {
        InstanceMethod<&Mesh::Bootstrap>("bootstrap"),
        InstanceMethod<&Mesh::Store>("store"),
        InstanceMethod<&Mesh::FindValue>("findValue"),
        InstanceMethod<&Mesh::FindNode>("findNode"),
        InstanceMethod<&Mesh::PeerCount>("peerCount"),
        InstanceMethod<&Mesh::StoreRedundant>("storeRedundant"),
        InstanceMethod<&Mesh::FindValueRedundant>("findValueRedundant"),
        InstanceMethod<&Mesh::SetEclipseCallback>("setEclipseCallback"),
        InstanceMethod<&Mesh::EclipseDetected>("eclipseDetected"),
        InstanceMethod<&Mesh::CheckEclipse>("checkEclipse"),
        InstanceMethod<&Mesh::RefreshBuckets>("refreshBuckets"),
        InstanceMethod<&Mesh::DeaddropCreate>("deaddropCreate"),
        InstanceMethod<&Mesh::DeaddropSend>("deaddropSend"),
        InstanceMethod<&Mesh::DeaddropPoll>("deaddropPoll"),
        InstanceMethod<&Mesh::DeaddropFree>("deaddropFree"),
        InstanceMethod<&Mesh::AddPeer>("addPeer"),
        InstanceMethod<&Mesh::RemovePeer>("removePeer"),
        InstanceMethod<&Mesh::LookupPeer>("lookupPeer"),
        InstanceMethod<&Mesh::LookupAddr>("lookupAddr"),
        InstanceMethod<&Mesh::UpdatePeerSeen>("updatePeerSeen"),
        InstanceMethod<&Mesh::GetPeers>("getPeers"),
        InstanceMethod<&Mesh::FindClosest>("findClosest"),
        InstanceMethod<&Mesh::FindValueSkad>("findValueSkad"),
        InstanceMethod<&Mesh::FindNodeSkad>("findNodeSkad"),
        InstanceMethod<&Mesh::PirFindValue>("pirFindValue"),
        InstanceMethod<&Mesh::PirFindValueSkad>("pirFindValueSkad"),
        InstanceMethod<&Mesh::CanaryDhtKey>("canaryDhtKey"),
        InstanceMethod<&Mesh::CanarySerialize>("canarySerialize"),
        InstanceMethod<&Mesh::CanaryVerify>("canaryVerify"),
        InstanceMethod<&Mesh::CanaryPublish>("canaryPublish"),
        InstanceMethod<&Mesh::CanaryFetch>("canaryFetch"),
        InstanceMethod<&Mesh::CanaryCheckPeer>("canaryCheckPeer"),
        InstanceMethod<&Mesh::CanaryRevoke>("canaryRevoke"),
        InstanceMethod<&Mesh::DhtSetSend>("dhtSetSend"),
        InstanceMethod<&Mesh::DhtOnMessage>("dhtOnMessage"),
        InstanceMethod<&Mesh::CanaryTimerStart>("canaryTimerStart"),
        InstanceMethod<&Mesh::CanaryTimerStop>("canaryTimerStop"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisMesh", func);
}

Mesh::Mesh(const Napi::CallbackInfo &info)
    : Napi::ObjectWrap<Mesh>(info), dht_(nullptr), napi_loop_(nullptr),
      deaddrop_(nullptr), has_send_tsfn_(false), canary_timer_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1) {
        Napi::TypeError::New(env, "Expected (identity)").ThrowAsJavaScriptException();
        return;
    }

    auto idObj = info[0].As<Napi::Object>();
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(idObj);
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return;
    }
    identity_ref_ = Napi::Persistent(idObj);

    napi_loop_ = uv_default_loop();
    dht_ = trellis_dht_new(idWrap->raw(), napi_loop_);
    if (!dht_) {
        Napi::Error::New(env, "Failed to create DHT").ThrowAsJavaScriptException();
    }
}

Mesh::~Mesh() {
    if (canary_timer_) { trellis_canary_timer_stop(canary_timer_); canary_timer_ = nullptr; }
    if (has_send_tsfn_) { dht_send_tsfn_.Release(); has_send_tsfn_ = false; }
    if (deaddrop_) trellis_deaddrop_free(deaddrop_);
    if (dht_) trellis_dht_free(dht_);
    identity_ref_.Reset();
}

Napi::Value Mesh::Bootstrap(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected seed address string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string addr = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_dht_bootstrap(dht_, addr.c_str());
    ThrowIfError(env, err);
    return env.Undefined();
}

struct SyncCtx {
    Napi::Env env;
    Napi::Function cb;
    bool called;
    SyncCtx(Napi::Env e, Napi::Function f) : env(e), cb(f), called(false) {}
};

static void DhtStoreCb(trellis_err_t err, void *ctx) {
    auto *sc = static_cast<SyncCtx *>(ctx);
    sc->called = true;
    if (err != TRELLIS_OK) {
        sc->cb.Call({Napi::Error::New(sc->env, trellis_err_str(err)).Value()});
    } else {
        sc->cb.Call({sc->env.Null()});
    }
    delete sc;
}

Napi::Value Mesh::Store(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 3 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, value: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto value = info[1].As<Napi::Buffer<uint8_t>>();
    auto cb = info[2].As<Napi::Function>();

    auto *ctx = new SyncCtx(env, cb);
    trellis_err_t err = trellis_dht_store(dht_,
        key.Data(), key.Length(),
        value.Data(), value.Length(),
        DhtStoreCb, ctx);

    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

struct SyncFindCtx {
    Napi::Env env;
    Napi::Function cb;
    bool called;
    SyncFindCtx(Napi::Env e, Napi::Function f) : env(e), cb(f), called(false) {}
};

static void DhtFindCb(const uint8_t *value, size_t len, trellis_err_t err, void *ctx) {
    auto *fc = static_cast<SyncFindCtx *>(ctx);
    fc->called = true;
    if (err != TRELLIS_OK) {
        fc->cb.Call({Napi::Error::New(fc->env, trellis_err_str(err)).Value(), fc->env.Null()});
    } else if (value && len > 0) {
        fc->cb.Call({fc->env.Null(),
                     Napi::Buffer<uint8_t>::Copy(fc->env, value, len)});
    } else {
        fc->cb.Call({fc->env.Null(), fc->env.Null()});
    }
    delete fc;
}

Napi::Value Mesh::FindValue(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto cb = info[1].As<Napi::Function>();

    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_dht_find_value(dht_, key.Data(), key.Length(), DhtFindCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

struct SyncFindNodeCtx {
    Napi::Env env;
    Napi::Function cb;
    bool called;
    SyncFindNodeCtx(Napi::Env e, Napi::Function f) : env(e), cb(f), called(false) {}
};

static void DhtFindNodeCb(const trellis_peer_info_t *peers, size_t count,
                           trellis_err_t err, void *ctx) {
    auto *fc = static_cast<SyncFindNodeCtx *>(ctx);
    fc->called = true;
    if (err != TRELLIS_OK) {
        fc->cb.Call({Napi::Error::New(fc->env, trellis_err_str(err)).Value(), fc->env.Null()});
        delete fc;
        return;
    }
    auto arr = Napi::Array::New(fc->env, count);
    if (peers && count > 0) {
        for (size_t i = 0; i < count; i++) {
            auto obj = Napi::Object::New(fc->env);
            char *hex = trellis_fingerprint_hex(&peers[i].fingerprint);
            if (hex) {
                obj.Set("fingerprint", Napi::String::New(fc->env, hex));
                free(hex);
            }
            obj.Set("addr", Napi::String::New(fc->env, peers[i].addr));
            obj.Set("latencyMs", Napi::Number::New(fc->env, peers[i].latency_ms));
            obj.Set("bandwidth", Napi::Number::New(fc->env, peers[i].bandwidth));
            obj.Set("reliability", Napi::Number::New(fc->env, peers[i].reliability));
            arr.Set(static_cast<uint32_t>(i), obj);
        }
    }
    fc->cb.Call({fc->env.Null(), arr});
    delete fc;
}

Napi::Value Mesh::FindNode(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    std::string hexFp = info[0].As<Napi::String>().Utf8Value();
    auto cb = info[1].As<Napi::Function>();

    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hexFp, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *ctx = new SyncFindNodeCtx(env, cb);
    trellis_err_t err = trellis_dht_find_node(dht_, &fp, DhtFindNodeCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::PeerCount(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
        static_cast<double>(trellis_dht_peer_count(dht_)));
}

Napi::Value Mesh::StoreRedundant(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 3 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, value: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto value = info[1].As<Napi::Buffer<uint8_t>>();
    auto cb = info[2].As<Napi::Function>();

    auto *ctx = new SyncCtx(env, cb);
    trellis_err_t err = trellis_dht_store_redundant(dht_,
        key.Data(), key.Length(),
        value.Data(), value.Length(),
        NULL, DhtStoreCb, ctx);

    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::FindValueRedundant(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto cb = info[1].As<Napi::Function>();

    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_dht_find_value_redundant(dht_,
        key.Data(), key.Length(), DhtFindCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

void NodeEclipseCb(trellis_dht_t * /*dht*/, void *ctx) {
    auto *mesh = static_cast<Mesh *>(ctx);
    if (mesh && !mesh->eclipse_cb_.IsEmpty())
        mesh->eclipse_cb_.Call({});
}

Napi::Value Mesh::SetEclipseCallback(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "Expected callback function").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    eclipse_cb_ = Napi::Persistent(info[0].As<Napi::Function>());
    trellis_dht_set_eclipse_cb(dht_, NodeEclipseCb, this);
    return env.Undefined();
}

Napi::Value Mesh::EclipseDetected(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_dht_eclipse_detected(dht_));
}

Napi::Value Mesh::CheckEclipse(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_dht_check_eclipse(dht_);
    return env.Undefined();
}

Napi::Value Mesh::RefreshBuckets(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_dht_refresh_buckets(dht_);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Mesh::DeaddropCreate(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "Expected (ratchetHandle: Buffer, sharedSecret: Buffer, [epochMs])")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    /* The ratchet pointer is packed into a Buffer as an opaque 8-byte pointer
     * by the companion Ratchet N-API binding. */
    auto ratchet_buf = info[0].As<Napi::Buffer<uint8_t>>();
    if (ratchet_buf.Length() != sizeof(void *)) {
        Napi::TypeError::New(env, "ratchetHandle must be a pointer-sized buffer")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_ratchet_t *ratchet = nullptr;
    memcpy(&ratchet, ratchet_buf.Data(), sizeof(void *));
    if (!ratchet) {
        Napi::Error::New(env, "ratchetHandle is null").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto secret = info[1].As<Napi::Buffer<uint8_t>>();
    uint64_t epoch_ms = 0;
    if (info.Length() > 2 && info[2].IsNumber())
        epoch_ms = static_cast<uint64_t>(info[2].As<Napi::Number>().Int64Value());

    if (deaddrop_) trellis_deaddrop_free(deaddrop_);
    deaddrop_ = trellis_deaddrop_new(ratchet, secret.Data(), secret.Length(), epoch_ms);
    if (!deaddrop_) {
        Napi::Error::New(env, "Failed to create deaddrop").ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Mesh::DeaddropSend(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (!deaddrop_) {
        Napi::Error::New(env, "No deaddrop created").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "Expected (plaintext: Buffer)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_deaddrop_send(deaddrop_, dht_, data.Data(), data.Length());
    ThrowIfError(env, err);
    return env.Undefined();
}

static void NodeDeaddropPollCb(const uint8_t *plaintext, size_t len,
                                trellis_err_t err, void *ctx) {
    auto *fc = static_cast<SyncFindCtx *>(ctx);
    fc->called = true;
    if (err != TRELLIS_OK || !plaintext) {
        fc->cb.Call({Napi::Error::New(fc->env, trellis_err_str(err)).Value(), fc->env.Null()});
    } else {
        fc->cb.Call({fc->env.Null(),
                     Napi::Buffer<uint8_t>::Copy(fc->env, plaintext, len)});
    }
    delete fc;
}

Napi::Value Mesh::DeaddropPoll(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (!deaddrop_) {
        Napi::Error::New(env, "No deaddrop created").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "Expected (callback: Function)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto cb = info[0].As<Napi::Function>();
    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_deaddrop_poll(deaddrop_, dht_, NodeDeaddropPollCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::DeaddropFree(const Napi::CallbackInfo &info) {
    if (deaddrop_) {
        trellis_deaddrop_free(deaddrop_);
        deaddrop_ = nullptr;
    }
    return info.Env().Undefined();
}

static Napi::Object PeerInfoToObject(Napi::Env env, const trellis_peer_info_t *p) {
    auto obj = Napi::Object::New(env);
    obj.Set("fingerprint", Napi::String::New(env, FingerprintToHex(p->fingerprint)));
    obj.Set("addr", Napi::String::New(env, p->addr));
    obj.Set("latencyMs", Napi::Number::New(env, p->latency_ms));
    obj.Set("bandwidth", Napi::Number::New(env, p->bandwidth));
    obj.Set("reliability", Napi::Number::New(env, p->reliability));
    obj.Set("lastSeen", Napi::Number::New(env, static_cast<double>(p->last_seen)));
    obj.Set("firstSeen", Napi::Number::New(env, static_cast<double>(p->first_seen)));
    obj.Set("quarantined", Napi::Boolean::New(env, p->quarantined));
    obj.Set("greenhouseCapable", Napi::Boolean::New(env, p->greenhouse_capable));
    obj.Set("exitCapable", Napi::Boolean::New(env, p->exit_capable));
    obj.Set("jurisdiction", Napi::String::New(env, p->jurisdiction));

    uint8_t idBuf[4320];
    size_t idLen = trellis_identity_public_serialize(&p->identity, idBuf, sizeof(idBuf));
    if (idLen > 0) {
        obj.Set("identity", Napi::Buffer<uint8_t>::Copy(env, idBuf, idLen));
    }

    return obj;
}

static void ObjectToPeerInfo(Napi::Env env, Napi::Object obj, trellis_peer_info_t &out) {
    memset(&out, 0, sizeof(out));

    if (obj.Has("fingerprint")) {
        std::string hex = obj.Get("fingerprint").As<Napi::String>().Utf8Value();
        HexToFingerprint(hex, out.fingerprint);
    }
    if (obj.Has("addr")) {
        std::string addr = obj.Get("addr").As<Napi::String>().Utf8Value();
        strncpy(out.addr, addr.c_str(), sizeof(out.addr) - 1);
    }
    if (obj.Has("latencyMs"))
        out.latency_ms = obj.Get("latencyMs").As<Napi::Number>().DoubleValue();
    if (obj.Has("bandwidth"))
        out.bandwidth = obj.Get("bandwidth").As<Napi::Number>().DoubleValue();
    if (obj.Has("reliability"))
        out.reliability = obj.Get("reliability").As<Napi::Number>().DoubleValue();
    if (obj.Has("lastSeen"))
        out.last_seen = static_cast<uint64_t>(obj.Get("lastSeen").As<Napi::Number>().Int64Value());
    if (obj.Has("firstSeen"))
        out.first_seen = static_cast<uint64_t>(obj.Get("firstSeen").As<Napi::Number>().Int64Value());
    if (obj.Has("quarantined"))
        out.quarantined = obj.Get("quarantined").As<Napi::Boolean>().Value();
    if (obj.Has("greenhouseCapable"))
        out.greenhouse_capable = obj.Get("greenhouseCapable").As<Napi::Boolean>().Value();
    if (obj.Has("exitCapable"))
        out.exit_capable = obj.Get("exitCapable").As<Napi::Boolean>().Value();
    if (obj.Has("jurisdiction")) {
        std::string j = obj.Get("jurisdiction").As<Napi::String>().Utf8Value();
        strncpy(out.jurisdiction, j.c_str(), sizeof(out.jurisdiction) - 1);
    }
    if (obj.Has("identity") && obj.Get("identity").IsBuffer()) {
        auto idBuf = obj.Get("identity").As<Napi::Buffer<uint8_t>>();
        trellis_identity_public_deserialize(idBuf.Data(), idBuf.Length(), &out.identity);
    }
}

Napi::Value Mesh::AddPeer(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "Expected (peer: object)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_peer_info_t peer;
    ObjectToPeerInfo(env, info[0].As<Napi::Object>(), peer);
    trellis_err_t err = trellis_dht_add_peer(dht_, &peer);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Mesh::RemovePeer(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_dht_remove_peer(dht_, &fp);
    return env.Undefined();
}

Napi::Value Mesh::LookupPeer(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const trellis_peer_info_t *p = trellis_dht_lookup_peer(dht_, &fp);
    if (!p) return env.Null();
    return PeerInfoToObject(env, p);
}

Napi::Value Mesh::LookupAddr(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const char *addr = trellis_dht_lookup_addr(dht_, &fp);
    if (!addr) return env.Null();
    return Napi::String::New(env, addr);
}

Napi::Value Mesh::UpdatePeerSeen(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_dht_update_peer_seen(dht_, &fp);
    return env.Undefined();
}

Napi::Value Mesh::GetPeers(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    size_t max_out = 128;
    if (info.Length() >= 1 && info[0].IsNumber())
        max_out = static_cast<size_t>(info[0].As<Napi::Number>().Uint32Value());

    std::vector<trellis_peer_info_t> buf(max_out);
    size_t count = trellis_dht_get_peers(dht_, buf.data(), max_out);
    auto arr = Napi::Array::New(env, count);
    for (size_t i = 0; i < count; i++)
        arr.Set(static_cast<uint32_t>(i), PeerInfoToObject(env, &buf[i]));
    return arr;
}

Napi::Value Mesh::FindClosest(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string, [maxOut: number])")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    size_t max_out = 20;
    if (info.Length() >= 2 && info[1].IsNumber())
        max_out = static_cast<size_t>(info[1].As<Napi::Number>().Uint32Value());

    std::vector<trellis_peer_info_t> buf(max_out);
    size_t count = trellis_dht_find_closest(dht_, &fp, buf.data(), max_out);
    auto arr = Napi::Array::New(env, count);
    for (size_t i = 0; i < count; i++)
        arr.Set(static_cast<uint32_t>(i), PeerInfoToObject(env, &buf[i]));
    return arr;
}

Napi::Value Mesh::FindValueSkad(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto cb = info[1].As<Napi::Function>();

    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_dht_find_value_skad(dht_, key.Data(), key.Length(), DhtFindCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::FindNodeSkad(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    auto cb = info[1].As<Napi::Function>();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *ctx = new SyncFindNodeCtx(env, cb);
    trellis_err_t err = trellis_dht_find_node_skad(dht_, &fp, DhtFindNodeCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::PirFindValue(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto cb = info[1].As<Napi::Function>();

    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_pir_find_value(dht_, key.Data(), key.Length(), DhtFindCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::PirFindValueSkad(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "Expected (key: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    auto cb = info[1].As<Napi::Function>();

    auto *ctx = new SyncFindCtx(env, cb);
    trellis_err_t err = trellis_pir_find_value_skad(dht_, key.Data(), key.Length(), DhtFindCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::CanaryDhtKey(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t key[32];
    trellis_canary_dht_key(&fp, key);
    return Napi::Buffer<uint8_t>::Copy(env, key, 32);
}

Napi::Value Mesh::CanarySerialize(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "Expected (identity: TrellisIdentity, statement: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string statement = info[1].As<Napi::String>().Utf8Value();

    uint8_t buf[4096];
    size_t len = trellis_canary_serialize(idWrap->raw(), statement.c_str(), buf, sizeof(buf));
    if (len == 0) {
        Napi::Error::New(env, "Canary serialization failed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, buf, len);
}

Napi::Value Mesh::CanaryVerify(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "Expected (data: Buffer, issuerPubkey: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    auto pubkey = info[1].As<Napi::Buffer<uint8_t>>();

    trellis_fingerprint_t expected_fp = {};
    if (info.Length() >= 3 && info[2].IsString()) {
        HexToFingerprint(info[2].As<Napi::String>().Utf8Value(), expected_fp);
    }
    uint64_t issued_at_ms = 0;
    trellis_err_t err = trellis_canary_verify(
        data.Data(), data.Length(), pubkey.Data(), &expected_fp, &issued_at_ms);

    auto result = Napi::Object::New(env);
    result.Set("valid", Napi::Boolean::New(env, err == TRELLIS_OK));
    result.Set("issuedAtMs", Napi::Number::New(env, static_cast<double>(issued_at_ms)));
    if (err != TRELLIS_OK)
        result.Set("error", Napi::String::New(env, trellis_err_str(err)));
    return result;
}

Napi::Value Mesh::CanaryPublish(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "Expected (identity: TrellisIdentity, statement: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string statement = info[1].As<Napi::String>().Utf8Value();

    trellis_err_t err = trellis_canary_publish(dht_, idWrap->raw(), statement.c_str());
    ThrowIfError(env, err);
    return env.Undefined();
}

struct SyncCanaryCbCtx {
    Napi::Env env;
    Napi::Function cb;
    bool called;
    SyncCanaryCbCtx(Napi::Env e, Napi::Function f) : env(e), cb(f), called(false) {}
};

static void NodeCanaryCb(const trellis_fingerprint_t *fp, bool is_fresh, void *ctx) {
    auto *cc = static_cast<SyncCanaryCbCtx *>(ctx);
    cc->called = true;
    std::string hex;
    if (fp) hex = FingerprintToHex(*fp);
    cc->cb.Call({
        fp ? Napi::String::New(cc->env, hex)
           : static_cast<Napi::Value>(cc->env.Null()),
        Napi::Boolean::New(cc->env, is_fresh)
    });
    delete cc;
}

Napi::Value Mesh::CanaryFetch(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsBuffer() || !info[2].IsFunction()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string, nodePubkey: Buffer, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    auto pubkey = info[1].As<Napi::Buffer<uint8_t>>();
    auto cb = info[2].As<Napi::Function>();

    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *ctx = new SyncCanaryCbCtx(env, cb);
    trellis_err_t err = trellis_canary_fetch(dht_, &fp, pubkey.Data(), NodeCanaryCb, ctx);
    if (!ctx->called && err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Mesh::CanaryCheckPeer(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_canary_check_peer(&fp);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Mesh::CanaryRevoke(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "Expected (fingerprint: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_canary_revoke(&fp);
    return env.Undefined();
}

// --- DhtSetSend / DhtOnMessage ---
struct DhtSendPayload {
    trellis_fingerprint_t target;
    std::vector<uint8_t> data;
};

static void DhtSendCallJs(napi_env raw_env, napi_value raw_cb,
                           void* /*context*/, void* raw_data) {
    auto *payload = static_cast<DhtSendPayload*>(raw_data);
    if (!raw_env || !raw_data) { delete payload; return; }
    Napi::Env env(raw_env);
    Napi::HandleScope scope(env);
    Napi::Function cb(env, raw_cb);
    cb.Call({
        Napi::String::New(env, FingerprintToHex(payload->target)),
        Napi::Buffer<uint8_t>::Copy(env, payload->data.data(), payload->data.size())
    });
    delete payload;
}

void DhtSendBridge(void *client, const trellis_fingerprint_t *target,
                   const uint8_t *data, size_t len) {
    auto *mesh = static_cast<Mesh*>(client);
    if (!mesh->has_send_tsfn_) return;
    auto *payload = new DhtSendPayload{*target, {data, data + len}};
    napi_call_threadsafe_function(mesh->dht_send_tsfn_, payload, napi_tsfn_nonblocking);
}

Napi::Value Mesh::DhtSetSend(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "Expected callback function").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (has_send_tsfn_) {
        dht_send_tsfn_.Release();
        has_send_tsfn_ = false;
    }

    napi_threadsafe_function raw_tsfn;
    napi_value res_name;
    napi_create_string_utf8(env, "dhtSendCb", NAPI_AUTO_LENGTH, &res_name);
    napi_status st = napi_create_threadsafe_function(
        env, info[0], nullptr, res_name, 0, 1,
        nullptr, nullptr, nullptr, DhtSendCallJs, &raw_tsfn);
    if (st != napi_ok) {
        Napi::Error::New(env, "Failed to create ThreadSafeFunction").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    dht_send_tsfn_ = Napi::ThreadSafeFunction(raw_tsfn);
    has_send_tsfn_ = true;

    trellis_dht_set_send(dht_, DhtSendBridge, this);
    return env.Undefined();
}

Napi::Value Mesh::DhtOnMessage(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "Expected (fromFp: string, data: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string hex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hex, fp)) {
        Napi::TypeError::New(env, "Invalid fingerprint hex").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_dht_on_message(dht_, &fp, buf.Data(), buf.Length());
    ThrowIfError(env, err);
    return env.Undefined();
}

// --- CanaryTimer ---
Napi::Value Mesh::CanaryTimerStart(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (!dht_) {
        Napi::Error::New(env, "mesh not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "Expected (identity: TrellisIdentity, statement: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string statement = info[1].As<Napi::String>().Utf8Value();

    if (canary_timer_) {
        trellis_canary_timer_stop(canary_timer_);
        canary_timer_ = nullptr;
    }

    canary_timer_ = trellis_canary_timer_start(napi_loop_, dht_,
                                                idWrap->raw(), statement.c_str());
    if (!canary_timer_) {
        Napi::Error::New(env, "Failed to start canary timer").ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Mesh::CanaryTimerStop(const Napi::CallbackInfo &info) {
    if (canary_timer_) {
        trellis_canary_timer_stop(canary_timer_);
        canary_timer_ = nullptr;
    }
    return info.Env().Undefined();
}

}  // namespace trellis
