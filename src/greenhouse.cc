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

#include "greenhouse.h"
#include "identity.h"
#include "mesh.h"
#include "router.h"
#include "transport.h"
#include "helpers.h"
#include <cstring>
#include <vector>

extern "C" {
#include <uv.h>
}

namespace trellis {

void Greenhouse::Init(Napi::Env env, Napi::Object exports) {
    auto gh = Napi::Object::New(env);

    gh.Set("parseBloomAddr",
           Napi::Function::New(env, ParseBloomAddr, "parseBloomAddr"));
    gh.Set("bloomAddrParse",
           Napi::Function::New(env, ParseBloomAddr, "bloomAddrParse"));
    gh.Set("bloomAddrFromFingerprint",
           Napi::Function::New(env, BloomAddrFromFingerprint, "bloomAddrFromFingerprint"));
    gh.Set("descriptorIsExpired",
           Napi::Function::New(env, DescriptorIsExpired, "descriptorIsExpired"));
    gh.Set("descriptorSerialize",
           Napi::Function::New(env, DescriptorSerialize, "descriptorSerialize"));
    gh.Set("descriptorDeserialize",
           Napi::Function::New(env, DescriptorDeserialize, "descriptorDeserialize"));
    gh.Set("descriptorSign",
           Napi::Function::New(env, DescriptorSign, "descriptorSign"));
    gh.Set("descriptorVerify",
           Napi::Function::New(env, DescriptorVerify, "descriptorVerify"));
    gh.Set("descriptorKey",
           Napi::Function::New(env, DescriptorKey, "descriptorKey"));
    gh.Set("ADDR_PREFIX",
           Napi::String::New(env, TRELLIS_BLOOM_ADDR_PREFIX));
    gh.Set("ONION_DEFAULT_HOPS",
           Napi::Number::New(env, TRELLIS_ONION_DEFAULT_HOPS));
    gh.Set("RENDEZVOUS_COOKIE_LEN",
           Napi::Number::New(env, TRELLIS_RENDEZVOUS_COOKIE_LEN));
    gh.Set("connect",
           Napi::Function::New(env, Connect, "connect"));
    gh.Set("connectWithRouter",
           Napi::Function::New(env, ConnectWithRouter, "connectWithRouter"));
    gh.Set("dispatchMsg",
           Napi::Function::New(env, DispatchMsg, "dispatchMsg"));
    gh.Set("rendezvousConnPair",
           Napi::Function::New(env, RendezvousConnPair, "rendezvousConnPair"));

    exports.Set("greenhouse", gh);

    GreenhouseService::Init(env, exports);
    GreenhouseReverseProxy::Init(env, exports);
    Surb::Init(env, exports);
    Onion::Init(env, exports);
    Rendezvous::Init(env, exports);
}

Napi::Value Greenhouse::ParseBloomAddr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected string URI").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto uri = info[0].As<Napi::String>().Utf8Value();
    trellis_bloom_addr_t addr;

    trellis_err_t err = trellis_bloom_addr_parse(uri.c_str(), &addr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("parseBloomAddr failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("uri", Napi::String::New(env, addr.uri));

    char* hex = trellis_fingerprint_hex(&addr.fingerprint);
    if (hex) {
        result.Set("fingerprint", Napi::String::New(env, hex));
        free(hex);
    }

    return result;
}

Napi::Value Greenhouse::BloomAddrFromFingerprint(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected hex fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto hexStr = info[0].As<Napi::String>().Utf8Value();
    if (hexStr.length() != TRELLIS_FINGERPRINT_LEN * 2) {
        Napi::TypeError::New(env, "fingerprint must be 64 hex characters")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_fingerprint_t fp;
    for (size_t i = 0; i < TRELLIS_FINGERPRINT_LEN; i++) {
        unsigned int byte;
        sscanf(hexStr.c_str() + i * 2, "%02x", &byte);
        fp.bytes[i] = static_cast<uint8_t>(byte);
    }

    trellis_bloom_addr_t addr;
    trellis_err_t err = trellis_bloom_addr_from_fingerprint(&fp, &addr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("bloomAddrFromFingerprint failed: ") +
                         trellis_err_str(err)).ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("uri", Napi::String::New(env, addr.uri));
    result.Set("fingerprint", Napi::String::New(env, hexStr));
    return result;
}

Napi::Value Greenhouse::DescriptorIsExpired(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected expiry timestamp (number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_service_descriptor_t desc;
    memset(&desc, 0, sizeof(desc));
    desc.expires_at = static_cast<uint64_t>(info[0].As<Napi::Number>().Int64Value());

    return Napi::Boolean::New(env, trellis_descriptor_is_expired(&desc));
}

Napi::Value Greenhouse::DescriptorSerialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected descriptor Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_service_descriptor_t desc;
    trellis_err_t err = trellis_descriptor_deserialize(buf.Data(), buf.Length(), &desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("descriptor deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {0};
    err = trellis_descriptor_serialize(&desc, &out);
    trellis_descriptor_free(&desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("descriptor serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Greenhouse::DescriptorDeserialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_service_descriptor_t desc;
    trellis_err_t err = trellis_descriptor_deserialize(buf.Data(), buf.Length(), &desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {0};
    err = trellis_descriptor_serialize(&desc, &out);
    trellis_descriptor_free(&desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("re-serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Greenhouse::DescriptorSign(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (descriptorBuf, identity)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[1].As<Napi::Object>());
    if (!id) {
        Napi::TypeError::New(env, "invalid identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_service_descriptor_t desc;
    trellis_err_t err = trellis_descriptor_deserialize(buf.Data(), buf.Length(), &desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    err = trellis_descriptor_sign(&desc, id->raw());
    if (err != TRELLIS_OK) {
        trellis_descriptor_free(&desc);
        Napi::Error::New(env, std::string("sign failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {0};
    err = trellis_descriptor_serialize(&desc, &out);
    trellis_descriptor_free(&desc);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Greenhouse::DescriptorVerify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected descriptor Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_service_descriptor_t desc;
    trellis_err_t err = trellis_descriptor_deserialize(buf.Data(), buf.Length(), &desc);
    if (err != TRELLIS_OK) return Napi::Boolean::New(env, false);
    err = trellis_descriptor_verify(&desc);
    trellis_descriptor_free(&desc);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Greenhouse::DescriptorKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t key[32];
    trellis_err_t err = trellis_bloom_addr_descriptor_key(&fp, key);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("descriptorKey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, key, 32);
}

// --- GreenhouseService ---
Napi::FunctionReference GreenhouseService::constructor_;

void GreenhouseService::Init(Napi::Env env, Napi::Object exports) {
    auto func = Napi::ObjectWrap<GreenhouseService>::DefineClass(env, "TrellisGreenhouse", {
        InstanceMethod<&GreenhouseService::Start>("start"),
        InstanceMethod<&GreenhouseService::StartWithLoop>("startWithLoop"),
        InstanceMethod<&GreenhouseService::Stop>("stop"),
        InstanceMethod<&GreenhouseService::GetAddress>("address"),
        InstanceMethod<&GreenhouseService::AclAdd>("aclAdd"),
        InstanceMethod<&GreenhouseService::AclRemove>("aclRemove"),
        InstanceMethod<&GreenhouseService::SetFederation>("setFederation"),
        InstanceMethod<&GreenhouseService::SetRouter>("setRouter"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisGreenhouse", func);
}

GreenhouseService::GreenhouseService(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<GreenhouseService>(info), gh_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 2) {
        Napi::TypeError::New(env, "Expected (identity, mesh)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto idObj = info[0].As<Napi::Object>();
    auto meshObj = info[1].As<Napi::Object>();
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(idObj);
    auto *meshWrap = Napi::ObjectWrap<trellis::Mesh>::Unwrap(meshObj);
    if (!idWrap || !idWrap->raw() || !meshWrap || !meshWrap->Raw()) {
        Napi::TypeError::New(env, "invalid identity or mesh object").ThrowAsJavaScriptException();
        return;
    }

    identity_ref_ = Napi::Persistent(idObj);
    mesh_ref_ = Napi::Persistent(meshObj);

    gh_ = trellis_greenhouse_new(idWrap->raw(),
                                  TRELLIS_GH_PERSISTENT,
                                  meshWrap->Raw());
    if (!gh_) {
        Napi::Error::New(env, "Failed to create Greenhouse")
            .ThrowAsJavaScriptException();
    }
}

GreenhouseService::~GreenhouseService() {
    if (gh_) trellis_greenhouse_free(gh_);
    identity_ref_.Reset();
    mesh_ref_.Reset();
}

void GreenhouseService::OnConnection(trellis_conn_t* conn,
                                      const trellis_fingerprint_t* client,
                                      void* ctx) {
    (void)conn;
    (void)client;
    (void)ctx;
}

Napi::Value GreenhouseService::Start(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) {
        Napi::Error::New(env, "Greenhouse not initialized")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_greenhouse_start(gh_, OnConnection, this);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value GreenhouseService::StartWithLoop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) {
        Napi::Error::New(env, "Greenhouse not initialized")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv event loop")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_greenhouse_start_with_loop(gh_, OnConnection, this, loop);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value GreenhouseService::Stop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (gh_) {
        trellis_err_t err = trellis_greenhouse_stop(gh_);
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value GreenhouseService::GetAddress(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) return env.Undefined();

    auto idObj = identity_ref_.Value().As<Napi::Object>();
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(idObj);
    if (!idWrap || !idWrap->raw()) return env.Undefined();

    char *hex = trellis_fingerprint_hex(&idWrap->raw()->fingerprint);
    if (!hex) return env.Undefined();

    std::string addr = std::string("bloom:") + hex;
    free(hex);
    return Napi::String::New(env, addr);
}

Napi::Value GreenhouseService::AclAdd(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) { Napi::Error::New(env, "greenhouse not initialized").ThrowAsJavaScriptException(); return env.Undefined(); }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_greenhouse_acl_add(gh_, &fp);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value GreenhouseService::AclRemove(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) { Napi::Error::New(env, "greenhouse not initialized").ThrowAsJavaScriptException(); return env.Undefined(); }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_greenhouse_acl_remove(gh_, &fp);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value GreenhouseService::SetFederation(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) { Napi::Error::New(env, "greenhouse not initialized").ThrowAsJavaScriptException(); return env.Undefined(); }
    if (info.Length() < 5 || !info[0].IsBuffer() || !info[1].IsNumber() ||
        !info[2].IsNumber() || !info[3].IsNumber() || !info[4].IsArray()) {
        Napi::TypeError::New(env, "expected (share, shareIdx, threshold, total, peerFps[])")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto share = info[0].As<Napi::Buffer<uint8_t>>();
    int shareIdx = info[1].As<Napi::Number>().Int32Value();
    int threshold = info[2].As<Napi::Number>().Int32Value();
    int total = info[3].As<Napi::Number>().Int32Value();
    auto peerArr = info[4].As<Napi::Array>();
    std::vector<trellis_fingerprint_t> fps(peerArr.Length());
    for (uint32_t i = 0; i < peerArr.Length(); i++) {
        if (!HexToFingerprint(peerArr.Get(i).As<Napi::String>().Utf8Value(), fps[i])) {
            Napi::TypeError::New(env, "invalid peer fingerprint").ThrowAsJavaScriptException();
            return env.Undefined();
        }
    }
    trellis_err_t err = trellis_greenhouse_set_federation(
        gh_, share.Data(), share.Length(), shareIdx, threshold, total,
        fps.data(), fps.size());
    ThrowIfError(env, err);
    return env.Undefined();
}

// --- GreenhouseReverseProxy ---
Napi::FunctionReference GreenhouseReverseProxy::constructor_;

void GreenhouseReverseProxy::Init(Napi::Env env, Napi::Object exports) {
    auto func = Napi::ObjectWrap<GreenhouseReverseProxy>::DefineClass(
        env, "TrellisReverseProxy", {
            InstanceMethod<&GreenhouseReverseProxy::Start>("start"),
            InstanceMethod<&GreenhouseReverseProxy::Stop>("stop"),
        });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisReverseProxy", func);
}

GreenhouseReverseProxy::GreenhouseReverseProxy(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<GreenhouseReverseProxy>(info), rp_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 2) {
        Napi::TypeError::New(env, "Expected (greenhouse, backendAddr)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto ghObj = info[0].As<Napi::Object>();
    auto *ghWrap = Napi::ObjectWrap<GreenhouseService>::Unwrap(ghObj);
    if (!ghWrap || !ghWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized greenhouse object").ThrowAsJavaScriptException();
        return;
    }
    gh_ref_ = Napi::Persistent(ghObj);

    std::string backend = info[1].As<Napi::String>().Utf8Value();

    rp_ = trellis_reverse_proxy_new(ghWrap->Raw(),
                                     uv_default_loop(),
                                     backend.c_str());
    if (!rp_) {
        Napi::Error::New(env, "Failed to create ReverseProxy")
            .ThrowAsJavaScriptException();
    }
}

GreenhouseReverseProxy::~GreenhouseReverseProxy() {
    if (rp_) trellis_reverse_proxy_free(rp_);
    gh_ref_.Reset();
}

Napi::Value GreenhouseReverseProxy::Start(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!rp_) {
        Napi::Error::New(env, "ReverseProxy not initialized")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_reverse_proxy_start(rp_);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value GreenhouseReverseProxy::Stop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (rp_) {
        trellis_err_t err = trellis_reverse_proxy_stop(rp_);
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

// --- SURB ---
Napi::FunctionReference Surb::constructor_;

void Surb::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisSurb", {
        StaticMethod<&Surb::Build>("build"),
        InstanceMethod<&Surb::Serialize>("serialize"),
        InstanceMethod<&Surb::Reply>("reply"),
        InstanceMethod<&Surb::DecryptReply>("decryptReply"),
        InstanceAccessor<&Surb::IsUsed>("isUsed"),
        InstanceAccessor<&Surb::EntryHop>("entryHop"),
        InstanceAccessor<&Surb::RvFingerprint>("rvFingerprint"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisSurb", func);
}

Surb::Surb(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Surb>(info), surb_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected serialized SURB buffer")
            .ThrowAsJavaScriptException();
        return;
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_surb_deserialize(buf.Data(), buf.Length(), &surb_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("SURB deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Surb::~Surb() {
    if (surb_) trellis_surb_free(surb_);
}

Napi::Value Surb::Serialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!surb_) {
        Napi::Error::New(env, "SURB not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {};
    trellis_err_t err = trellis_surb_serialize(surb_, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("SURB serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return result;
}

Napi::Value Surb::Reply(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!surb_) {
        Napi::Error::New(env, "SURB not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected reply data buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};
    trellis_err_t err = trellis_surb_reply(surb_, data.Data(), data.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("SURB reply failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return result;
}

Napi::Value Surb::DecryptReply(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!surb_) {
        Napi::Error::New(env, "SURB not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected sealed reply buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto sealed = info[0].As<Napi::Buffer<uint8_t>>();
    uint8_t *reply = nullptr;
    size_t reply_len = 0;
    trellis_err_t err = trellis_surb_decrypt_reply(surb_, sealed.Data(), sealed.Length(),
                                                    &reply, &reply_len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("SURB decryptReply failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, reply, reply_len);
    free(reply);
    return result;
}

Napi::Value Surb::IsUsed(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), surb_ ? trellis_surb_is_used(surb_) : true);
}

Napi::Value Surb::EntryHop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!surb_) return env.Undefined();
    const trellis_fingerprint_t *fp = trellis_surb_entry_hop(surb_);
    if (!fp) return env.Undefined();
    char *hex = trellis_fingerprint_hex(fp);
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

Napi::Value Surb::RvFingerprint(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!surb_) return env.Undefined();
    const trellis_fingerprint_t *fp = trellis_surb_rv_fingerprint(surb_);
    if (!fp) return env.Undefined();
    char *hex = trellis_fingerprint_hex(fp);
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

Napi::FunctionReference Rendezvous::constructor_;

void Rendezvous::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisRendezvous", {
        InstanceMethod<&Rendezvous::Establish>("establish"),
        InstanceMethod<&Rendezvous::Join>("join"),
        InstanceMethod<&Rendezvous::Bridge>("bridge"),
        InstanceMethod<&Rendezvous::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisRendezvous", func);
}

Rendezvous::Rendezvous(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Rendezvous>(info), rv_(nullptr) {
    rv_ = trellis_rendezvous_new();
    if (!rv_)
        Napi::Error::New(info.Env(), "rendezvous creation failed").ThrowAsJavaScriptException();
}

Rendezvous::~Rendezvous() {
    if (rv_) { trellis_rendezvous_free(rv_); rv_ = nullptr; }
}

Napi::Value Rendezvous::Establish(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!rv_) { Napi::Error::New(env, "rendezvous destroyed").ThrowAsJavaScriptException(); return env.Undefined(); }
    uint8_t cookie[TRELLIS_RENDEZVOUS_COOKIE_LEN];
    trellis_err_t err = trellis_rendezvous_establish(rv_, cookie);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("establish failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, cookie, TRELLIS_RENDEZVOUS_COOKIE_LEN);
}

Napi::Value Rendezvous::Join(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!rv_) { Napi::Error::New(env, "rendezvous destroyed").ThrowAsJavaScriptException(); return env.Undefined(); }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected cookie Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto cookie = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_rendezvous_join(rv_, cookie.Data());
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Rendezvous::Bridge(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!rv_) { Napi::Error::New(env, "rendezvous destroyed").ThrowAsJavaScriptException(); return env.Undefined(); }
    trellis_err_t err = trellis_rendezvous_bridge(rv_);
    ThrowIfError(env, err);
    return env.Undefined();
}

void Rendezvous::Destroy(const Napi::CallbackInfo&) {
    if (rv_) { trellis_rendezvous_free(rv_); rv_ = nullptr; }
}

Napi::Value GreenhouseService::SetRouter(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!gh_) {
        Napi::Error::New(env, "greenhouse not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected router object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *rWrap = Napi::ObjectWrap<trellis::Router>::Unwrap(info[0].As<Napi::Object>());
    if (!rWrap || !rWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized router object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_greenhouse_set_router(gh_, rWrap->Raw());
    return env.Undefined();
}

// --- Greenhouse::Connect / ConnectWithRouter / DispatchMsg ---
struct GhConnectCtx {
    Napi::FunctionReference cb;
    GhConnectCtx(Napi::Function fn) : cb(Napi::Persistent(fn)) {}
};

static void GhConnectCb(trellis_conn_t *conn, trellis_err_t err, void *ctx) {
    if (!ctx) return;
    auto *cc = static_cast<GhConnectCtx*>(ctx);
    auto env = cc->cb.Env();
    Napi::HandleScope scope(env);
    if (err != TRELLIS_OK) {
        cc->cb.Call({Napi::Error::New(env, trellis_err_str(err)).Value(), env.Null()});
    } else {
        auto buf = Napi::Buffer<uint8_t>::New(env, sizeof(void*));
        memcpy(buf.Data(), &conn, sizeof(void*));
        cc->cb.Call({env.Null(), buf});
    }
    delete cc;
}

Napi::Value Greenhouse::Connect(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsObject() || !info[1].IsString() || !info[2].IsFunction()) {
        Napi::TypeError::New(env, "expected (mesh, bloomUri: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *meshWrap = Napi::ObjectWrap<trellis::Mesh>::Unwrap(info[0].As<Napi::Object>());
    if (!meshWrap || !meshWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string uri = info[1].As<Napi::String>().Utf8Value();

    trellis_bloom_addr_t addr;
    trellis_err_t err = trellis_bloom_addr_parse(uri.c_str(), &addr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("invalid bloom address: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *ctx = new GhConnectCtx(info[2].As<Napi::Function>());
    err = trellis_greenhouse_connect(meshWrap->Raw(), &addr, GhConnectCb, ctx);
    if (err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Greenhouse::ConnectWithRouter(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsObject() || !info[1].IsObject() ||
        !info[2].IsString() || !info[3].IsFunction()) {
        Napi::TypeError::New(env, "expected (mesh, router, bloomUri: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *meshWrap = Napi::ObjectWrap<trellis::Mesh>::Unwrap(info[0].As<Napi::Object>());
    auto *routerWrap = Napi::ObjectWrap<trellis::Router>::Unwrap(info[1].As<Napi::Object>());
    if (!meshWrap || !meshWrap->Raw() || !routerWrap || !routerWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh/router object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    std::string uri = info[2].As<Napi::String>().Utf8Value();

    trellis_bloom_addr_t addr;
    trellis_err_t err = trellis_bloom_addr_parse(uri.c_str(), &addr);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("invalid bloom address: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *ctx = new GhConnectCtx(info[3].As<Napi::Function>());
    err = trellis_greenhouse_connect_with_router(
        meshWrap->Raw(), routerWrap->Raw(), &addr, GhConnectCb, ctx);
    if (err != TRELLIS_OK) {
        delete ctx;
        ThrowIfError(env, err);
    }
    return env.Undefined();
}

Napi::Value Greenhouse::DispatchMsg(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected serialized message Buffer")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_message_t msg;
    trellis_err_t err = trellis_message_deserialize(buf.Data(), buf.Length(), &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("message deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_greenhouse_dispatch_msg(&msg);
    trellis_message_free(&msg);
    return env.Undefined();
}

Napi::Value Greenhouse::RendezvousConnPair(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_conn_t *a = nullptr;
    trellis_conn_t *b = nullptr;
    trellis_err_t err = trellis_rendezvous_conn_pair(&a, &b);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("rendezvousConnPair failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Object::New(env);
    result.Set("a", TrellisConnection::NewInstance(env, a));
    result.Set("b", TrellisConnection::NewInstance(env, b));
    return result;
}

// --- Surb::Build ---
Napi::Value Surb::Build(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsBuffer() || !info[2].IsArray()) {
        Napi::TypeError::New(env,
            "expected (rvFingerprint: string, rvIdentityBuf: Buffer, hops: PeerInfo[])")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    std::string rvHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t rv_fp;
    if (!HexToFingerprint(rvHex, rv_fp)) {
        Napi::TypeError::New(env, "invalid rv fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto idBuf = info[1].As<Napi::Buffer<uint8_t>>();
    if (idBuf.Length() < sizeof(trellis_identity_public_t)) {
        Napi::TypeError::New(env, "rvIdentityBuf too small").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_identity_public_t rv_identity;
    memcpy(&rv_identity, idBuf.Data(), sizeof(trellis_identity_public_t));

    auto hopsArr = info[2].As<Napi::Array>();
    size_t hop_count = hopsArr.Length();
    std::vector<trellis_peer_info_t> hop_storage(hop_count);
    std::vector<const trellis_peer_info_t*> hop_ptrs(hop_count);
    for (size_t i = 0; i < hop_count; i++) {
        auto obj = hopsArr.Get(static_cast<uint32_t>(i)).As<Napi::Object>();
        memset(&hop_storage[i], 0, sizeof(trellis_peer_info_t));
        if (obj.Has("fingerprint")) {
            std::string hex = obj.Get("fingerprint").As<Napi::String>().Utf8Value();
            HexToFingerprint(hex, hop_storage[i].fingerprint);
        }
        if (obj.Has("addr")) {
            std::string a = obj.Get("addr").As<Napi::String>().Utf8Value();
            strncpy(hop_storage[i].addr, a.c_str(), sizeof(hop_storage[i].addr) - 1);
        }
        hop_ptrs[i] = &hop_storage[i];
    }

    trellis_surb_t *raw = trellis_surb_build(
        &rv_fp, &rv_identity, hop_ptrs.data(), hop_count, nullptr, 0);
    if (!raw) {
        Napi::Error::New(env, "surb_build failed").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_buf_t out = {};
    trellis_err_t err = trellis_surb_serialize(raw, &out);
    if (err != TRELLIS_OK) {
        trellis_surb_free(raw);
        Napi::Error::New(env, std::string("surb serialize after build failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    trellis_surb_free(raw);
    return constructor_.New({result});
}

Napi::Object Surb::WrapRaw(Napi::Env env, trellis_surb_t *raw) {
    trellis_buf_t out = {};
    trellis_err_t err = trellis_surb_serialize(raw, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "surb serialize failed").ThrowAsJavaScriptException();
        return Napi::Object::New(env);
    }
    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return constructor_.New({buf});
}

// --- Onion ---
Napi::FunctionReference Onion::constructor_;

void Onion::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisOnion", {
        InstanceMethod<&Onion::AddHop>("addHop"),
        InstanceMethod<&Onion::Wrap>("wrap"),
        StaticMethod<&Onion::Peel>("peel"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisOnion", func);
}

Onion::Onion(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Onion>(info), circuit_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (hopCount: number)").ThrowAsJavaScriptException();
        return;
    }
    size_t hop_count = static_cast<size_t>(info[0].As<Napi::Number>().Uint32Value());
    circuit_ = trellis_onion_new(hop_count);
    if (!circuit_) {
        Napi::Error::New(env, "onion circuit creation failed").ThrowAsJavaScriptException();
    }
}

Onion::~Onion() {
    if (circuit_) trellis_onion_free(circuit_);
}

Napi::Value Onion::AddHop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!circuit_) {
        Napi::Error::New(env, "circuit not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsBuffer() || !info[2].IsBuffer()) {
        Napi::TypeError::New(env,
            "expected (relayFp: string, x25519Pk: Buffer, mlKemPk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto x25519 = info[1].As<Napi::Buffer<uint8_t>>();
    auto mlKem  = info[2].As<Napi::Buffer<uint8_t>>();
    if (x25519.Length() < TRELLIS_X25519_PK_LEN || mlKem.Length() < TRELLIS_ML_KEM_1024_PK_LEN) {
        Napi::TypeError::New(env, "invalid public key buffer sizes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_onion_add_hop(circuit_, &fp, x25519.Data(), mlKem.Data());
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Onion::Wrap(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!circuit_) {
        Napi::Error::New(env, "circuit not initialized").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (data: Buffer)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};
    trellis_err_t err = trellis_onion_wrap(circuit_, data.Data(), data.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("onion wrap failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return result;
}

Napi::Value Onion::Peel(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env,
            "expected (keypair: { x25519Pk, x25519Sk, mlKemPk, mlKemSk }, data: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto kpObj = info[0].As<Napi::Object>();
    auto data  = info[1].As<Napi::Buffer<uint8_t>>();

    trellis_kem_keypair_t kp;
    auto x25519Pk = kpObj.Get("x25519Pk").As<Napi::Buffer<uint8_t>>();
    auto x25519Sk = kpObj.Get("x25519Sk").As<Napi::Buffer<uint8_t>>();
    auto mlKemPk  = kpObj.Get("mlKemPk").As<Napi::Buffer<uint8_t>>();
    auto mlKemSk  = kpObj.Get("mlKemSk").As<Napi::Buffer<uint8_t>>();
    if (x25519Pk.Length() < TRELLIS_X25519_PK_LEN || x25519Sk.Length() < TRELLIS_X25519_SK_LEN ||
        mlKemPk.Length() < TRELLIS_ML_KEM_1024_PK_LEN || mlKemSk.Length() < TRELLIS_ML_KEM_1024_SK_LEN) {
        Napi::TypeError::New(env, "invalid keypair buffer sizes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    memcpy(kp.x25519_pk, x25519Pk.Data(), TRELLIS_X25519_PK_LEN);
    memcpy(kp.x25519_sk, x25519Sk.Data(), TRELLIS_X25519_SK_LEN);
    memcpy(kp.ml_kem_pk, mlKemPk.Data(), TRELLIS_ML_KEM_1024_PK_LEN);
    memcpy(kp.ml_kem_sk, mlKemSk.Data(), TRELLIS_ML_KEM_1024_SK_LEN);

    trellis_buf_t out = {};
    trellis_fingerprint_t next_hop;
    trellis_err_t err = trellis_onion_peel(&kp, data.Data(), data.Length(), &out, &next_hop);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("onion peel failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("data", Napi::Buffer<uint8_t>::Copy(env, out.data, out.len));
    result.Set("nextHop", Napi::String::New(env, FingerprintToHex(next_hop)));
    trellis_buf_free(&out);
    return result;
}

}  // namespace trellis
