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

#include "sybil.h"
#include "identity.h"
#include "mesh.h"
#include "gossip.h"
#include "helpers.h"
#include <cstring>
#include <vector>

namespace trellis {

Napi::FunctionReference SybilManager::constructor_;

void SybilManager::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisSybilManager", {
        InstanceMethod<&SybilManager::CheckAdmission>("checkAdmission"),
        InstanceMethod<&SybilManager::CompositeScore>("compositeScore"),
        InstanceMethod<&SybilManager::TrustObserve>("trustObserve"),
        InstanceMethod<&SybilManager::TrustScore>("trustScore"),
        InstanceMethod<&SybilManager::TrustRecompute>("trustRecompute"),
        InstanceMethod<&SybilManager::BehaviorRecordCircuit>("behaviorRecordCircuit"),
        InstanceMethod<&SybilManager::BehaviorRecordBandwidth>("behaviorRecordBandwidth"),
        InstanceMethod<&SybilManager::BehaviorScore>("behaviorScore"),
        InstanceMethod<&SybilManager::TrustAddVouch>("trustAddVouch"),
        InstanceMethod<&SybilManager::BehaviorRecordSeen>("behaviorRecordSeen"),
        InstanceMethod<&SybilManager::SelectHops>("selectHops"),
        InstanceMethod<&SybilManager::PublishVouch>("publishVouch"),
        InstanceMethod<&SybilManager::SubscribeVouches>("subscribeVouches"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisSybilManager", func);
}

SybilManager::SybilManager(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<SybilManager>(info), sybil_(nullptr) {
    sybil_ = trellis_sybil_new();
    if (!sybil_) {
        Napi::Error::New(info.Env(), "failed to create sybil manager")
            .ThrowAsJavaScriptException();
    }
}

SybilManager::~SybilManager() {
    if (sybil_) trellis_sybil_free(sybil_);
}

Napi::Value SybilManager::CheckAdmission(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, publicBundle: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pubBuf = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid public bundle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    err = trellis_sybil_check_admission(sybil_, &fp, nullptr, &pub);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value SybilManager::CompositeScore(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsString() || !info[1].IsNumber() ||
        !info[2].IsNumber() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "expected (fingerprint, latencyMs, bandwidth, reliability)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    double latency = info[1].As<Napi::Number>().DoubleValue();
    double bw = info[2].As<Napi::Number>().DoubleValue();
    double rel = info[3].As<Napi::Number>().DoubleValue();
    double score = trellis_sybil_composite_score(sybil_, &fp, latency, bw, rel, nullptr);
    return Napi::Number::New(env, score);
}

Napi::Value SybilManager::TrustObserve(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (fingerprint, delta)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    double delta = info[1].As<Napi::Number>().DoubleValue();
    trellis_err_t err = trellis_trust_observe(trellis_sybil_trust(sybil_), &fp, delta);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value SybilManager::TrustScore(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    double score = trellis_trust_score(trellis_sybil_trust(sybil_), &fp);
    return Napi::Number::New(env, score);
}

Napi::Value SybilManager::TrustRecompute(const Napi::CallbackInfo& info) {
    trellis_trust_recompute(trellis_sybil_trust(sybil_));
    return info.Env().Undefined();
}

Napi::Value SybilManager::BehaviorRecordCircuit(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBoolean()) {
        Napi::TypeError::New(env, "expected (fingerprint, completed)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    bool completed = info[1].As<Napi::Boolean>().Value();
    trellis_err_t err = trellis_behavior_record_circuit(
        trellis_sybil_behavior(sybil_), &fp, completed);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value SybilManager::BehaviorRecordBandwidth(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsNumber() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "expected (fingerprint, claimed, measured)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    double claimed = info[1].As<Napi::Number>().DoubleValue();
    double measured = info[2].As<Napi::Number>().DoubleValue();
    trellis_err_t err = trellis_behavior_record_bandwidth(
        trellis_sybil_behavior(sybil_), &fp, claimed, measured);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value SybilManager::BehaviorScore(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    double score = trellis_behavior_score(trellis_sybil_behavior(sybil_), &fp);
    return Napi::Number::New(env, score);
}

Napi::Value SybilManager::TrustAddVouch(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (vouchBuf: Buffer, voucherPublicBundle: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto vouchBuf = info[0].As<Napi::Buffer<uint8_t>>();
    if (vouchBuf.Length() != sizeof(trellis_vouch_t)) {
        Napi::TypeError::New(env, "invalid vouch buffer size").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const auto *vouch = reinterpret_cast<const trellis_vouch_t*>(vouchBuf.Data());

    auto pubBuf = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid public bundle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    err = trellis_trust_add_vouch(trellis_sybil_trust(sybil_), vouch, &pub);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value SybilManager::BehaviorRecordSeen(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, addr: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto addr = info[1].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_behavior_record_seen(
        trellis_sybil_behavior(sybil_), &fp, addr.c_str());
    ThrowIfError(env, err);
    return env.Undefined();
}

// --- Static sybil functions ---
void Sybil::Init(Napi::Env env, Napi::Object exports) {
    SybilManager::Init(env, exports);

    auto sybil = Napi::Object::New(env);
    sybil.Set("vdfCompute", Napi::Function::New(env, VdfCompute, "vdfCompute"));
    sybil.Set("vdfVerify", Napi::Function::New(env, VdfVerify, "vdfVerify"));
    sybil.Set("vdfAgeScore", Napi::Function::New(env, VdfAgeScore, "vdfAgeScore"));
    sybil.Set("popPresent", Napi::Function::New(env, PopPresent, "popPresent"));
    sybil.Set("popVerify", Napi::Function::New(env, PopVerify, "popVerify"));
    sybil.Set("popHasCredential", Napi::Function::New(env, PopHasCredential, "popHasCredential"));
    sybil.Set("vouchCreate", Napi::Function::New(env, VouchCreate, "vouchCreate"));
    sybil.Set("popStoreCredential", Napi::Function::New(env, PopStoreCredential, "popStoreCredential"));
    sybil.Set("popRegisterPeerPubkey", Napi::Function::New(env, PopRegisterPeerPubkey, "popRegisterPeerPubkey"));
    sybil.Set("popRegisterIssuer", Napi::Function::New(env, PopRegisterIssuer, "popRegisterIssuer"));
    sybil.Set("popIssuePartial", Napi::Function::New(env, PopIssuePartial, "popIssuePartial"));
    sybil.Set("popAggregate", Napi::Function::New(env, PopAggregate, "popAggregate"));
    sybil.Set("popCreatePresentation", Napi::Function::New(env, PopCreatePresentation, "popCreatePresentation"));

    sybil.Set("hcoIssue", Napi::Function::New(env, HcoIssue, "hcoIssue"));
    sybil.Set("hcoVerify", Napi::Function::New(env, HcoVerify, "hcoVerify"));
    sybil.Set("hcoIsCurrent", Napi::Function::New(env, HcoIsCurrent, "hcoIsCurrent"));
    sybil.Set("hcoFreshness", Napi::Function::New(env, HcoFreshness, "hcoFreshness"));

    sybil.Set("VDF_DEFAULT_ITERS", Napi::Number::New(env, TRELLIS_VDF_DEFAULT_ITERS));
    sybil.Set("VDF_MIN_AGE_MS", Napi::Number::New(env, static_cast<double>(TRELLIS_VDF_MIN_AGE_MS)));

    exports.Set("sybil", sybil);
}

Napi::Value Sybil::VdfCompute(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsNumber() || !info[2].IsObject()) {
        Napi::TypeError::New(env, "expected (fingerprint, iterations, identity)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint64_t iters = static_cast<uint64_t>(info[1].As<Napi::Number>().Int64Value());
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[2].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_vdf_proof_t proof;
    trellis_err_t err = trellis_vdf_compute(&fp, iters, idWrap->raw(), &proof);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("vdfCompute failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, reinterpret_cast<uint8_t*>(&proof), sizeof(proof));
}

Napi::Value Sybil::VdfVerify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsBuffer() || !info[2].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint, proofBuf, publicBundle)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto proofBuf = info[1].As<Napi::Buffer<uint8_t>>();
    if (proofBuf.Length() != sizeof(trellis_vdf_proof_t)) {
        Napi::TypeError::New(env, "invalid proof buffer size").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pubBuf = info[2].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid public bundle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const auto *proof = reinterpret_cast<const trellis_vdf_proof_t*>(proofBuf.Data());
    err = trellis_vdf_verify(&fp, proof, &pub);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Sybil::VdfAgeScore(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected proof buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto proofBuf = info[0].As<Napi::Buffer<uint8_t>>();
    if (proofBuf.Length() != sizeof(trellis_vdf_proof_t)) {
        Napi::TypeError::New(env, "invalid proof buffer size").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const auto *proof = reinterpret_cast<const trellis_vdf_proof_t*>(proofBuf.Data());
    return Napi::Number::New(env, trellis_vdf_age_score(proof));
}

Napi::Value Sybil::PopPresent(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (identity, verifierFingerprint)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto vfpHex = info[1].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t vfp;
    if (!HexToFingerprint(vfpHex, vfp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t *cred = nullptr;
    size_t cred_len = 0;
    trellis_err_t err = trellis_pop_present(idWrap->raw(), &vfp, &cred, &cred_len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("popPresent failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, cred, cred_len);
    free(cred);
    return result;
}

Napi::Value Sybil::PopVerify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint, credential)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto cred = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_pop_verify(&fp, cred.Data(), cred.Length());
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Sybil::PopHasCredential(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_pop_has_credential(&fp));
}

Napi::Value Sybil::VouchCreate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (identity, voucheeFingerprint)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto voucheeHex = info[1].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t vouchee;
    if (!HexToFingerprint(voucheeHex, vouchee)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_vouch_t vouch;
    trellis_err_t err = trellis_vouch_create(idWrap->raw(), &vouchee, &vouch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("vouchCreate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, reinterpret_cast<uint8_t*>(&vouch), sizeof(vouch));
}

Napi::Value Sybil::PopStoreCredential(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, credential: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto cred = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_pop_store_credential(&fp, cred.Data(), cred.Length());
    return env.Undefined();
}

Napi::Value Sybil::PopRegisterPeerPubkey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, ed25519Pk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    if (pk.Length() < TRELLIS_ED25519_PK_LEN) {
        Napi::TypeError::New(env, "ed25519 pk too short").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_pop_register_peer_pubkey(&fp, pk.Data());
    return env.Undefined();
}

Napi::Value Sybil::PopRegisterIssuer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (issuerFp: string, pubkey: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_pop_register_issuer(&fp, pk.Data(), pk.Length());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("popRegisterIssuer failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Sybil::PopIssuePartial(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (identity: TrellisIdentity, blindedCommitment: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!id) {
        Napi::TypeError::New(env, "invalid identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto commitment = info[1].As<Napi::Buffer<uint8_t>>();
    uint8_t* sigOut = nullptr;
    size_t sigLen = 0;
    trellis_err_t err = trellis_pop_issue_partial(id->raw(), commitment.Data(), commitment.Length(), &sigOut, &sigLen);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("popIssuePartial failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, sigOut, sigLen);
    free(sigOut);
    return result;
}

Napi::Value Sybil::PopAggregate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 6 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsBuffer() ||
        !info[3].IsArray() || !info[4].IsArray() || !info[5].IsObject()) {
        Napi::TypeError::New(env, "expected (blindedCommitment, rScalar, skScalar, partialSigs[], issuerPubkeys[], holderIdentity)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto commitment = info[0].As<Napi::Buffer<uint8_t>>();
    auto rScalar = info[1].As<Napi::Buffer<uint8_t>>();
    auto skScalar = info[2].As<Napi::Buffer<uint8_t>>();
    auto sigsArr = info[3].As<Napi::Array>();
    auto pksArr = info[4].As<Napi::Array>();
    auto* holder = Napi::ObjectWrap<Identity>::Unwrap(info[5].As<Napi::Object>());
    if (!holder) {
        Napi::TypeError::New(env, "invalid holder identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    size_t count = sigsArr.Length();
    std::vector<const uint8_t*> sigPtrs(count);
    std::vector<size_t> sigLens(count);
    std::vector<Napi::Buffer<uint8_t>> sigBufs(count);
    for (uint32_t i = 0; i < count; i++) {
        sigBufs[i] = sigsArr.Get(i).As<Napi::Buffer<uint8_t>>();
        sigPtrs[i] = sigBufs[i].Data();
        sigLens[i] = sigBufs[i].Length();
    }

    std::vector<const uint8_t*> pkPtrs(count);
    std::vector<Napi::Buffer<uint8_t>> pkBufs(count);
    for (uint32_t i = 0; i < count; i++) {
        pkBufs[i] = pksArr.Get(i).As<Napi::Buffer<uint8_t>>();
        pkPtrs[i] = pkBufs[i].Data();
    }

    uint8_t credOut[129];
    trellis_err_t err = trellis_pop_aggregate(
        commitment.Data(), rScalar.Data(), skScalar.Data(),
        sigPtrs.data(), sigLens.data(), pkPtrs.data(), count,
        holder->raw(), credOut);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("popAggregate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, credOut, 129);
}

Napi::Value Sybil::PopCreatePresentation(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 5 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsBuffer() ||
        !info[3].IsObject() || !info[4].IsString()) {
        Napi::TypeError::New(env, "expected (cred, rScalar, skScalar, holderId, verifierFp)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto cred = info[0].As<Napi::Buffer<uint8_t>>();
    auto rScalar = info[1].As<Napi::Buffer<uint8_t>>();
    auto skScalar = info[2].As<Napi::Buffer<uint8_t>>();
    auto* holder = Napi::ObjectWrap<Identity>::Unwrap(info[3].As<Napi::Object>());
    if (!holder) {
        Napi::TypeError::New(env, "invalid holder identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t vfp;
    if (!HexToFingerprint(info[4].As<Napi::String>().Utf8Value(), vfp)) {
        Napi::TypeError::New(env, "invalid verifier fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t proofOut[224];
    trellis_err_t err = trellis_pop_create_presentation(
        cred.Data(), rScalar.Data(), skScalar.Data(), holder->raw(), &vfp, proofOut);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("popCreatePresentation failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, proofOut, 224);
}

// --- SybilManager instance methods: SelectHops, PublishVouch, SubscribeVouches ---
Napi::Value SybilManager::SelectHops(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsObject() || !info[1].IsString() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "expected (mesh: TrellisMesh, excludeFp: string, hopsWanted: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *mesh = Napi::ObjectWrap<Mesh>::Unwrap(info[0].As<Napi::Object>());
    if (!mesh || !mesh->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto excludeHex = info[1].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t excludeFp;
    if (!HexToFingerprint(excludeHex, excludeFp)) {
        Napi::TypeError::New(env, "invalid exclude fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    size_t hopsWanted = static_cast<size_t>(info[2].As<Napi::Number>().Uint32Value());

    const size_t maxPeers = 256;
    std::vector<trellis_peer_info_t> peers(maxPeers);
    size_t peer_count = trellis_dht_get_peers(mesh->Raw(), peers.data(), maxPeers);

    std::vector<struct trellis_peer_info*> candidatePtrs(peer_count);
    for (size_t i = 0; i < peer_count; i++) {
        candidatePtrs[i] = &peers[i];
    }

    std::vector<struct trellis_peer_info*> hopsOut(hopsWanted);
    size_t selected = trellis_sybil_select_hops(
        sybil_, candidatePtrs.data(), peer_count,
        &excludeFp, hopsOut.data(), hopsWanted);

    auto result = Napi::Array::New(env, selected);
    for (size_t i = 0; i < selected; i++) {
        result.Set(static_cast<uint32_t>(i),
            Napi::String::New(env, FingerprintToHex(hopsOut[i]->fingerprint)));
    }

    return result;
}

Napi::Value SybilManager::PublishVouch(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsObject() || !info[1].IsString() ||
        !info[2].IsString() || !info[3].IsBuffer()) {
        Napi::TypeError::New(env,
            "expected (gossip: TrellisGossip, voucherFp: string, voucheeFp: string, voucherPublicBundle: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *gossip = Napi::ObjectWrap<Gossip>::Unwrap(info[0].As<Napi::Object>());
    if (!gossip || !gossip->raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized gossip object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto voucherHex = info[1].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t voucherFp;
    if (!HexToFingerprint(voucherHex, voucherFp)) {
        Napi::TypeError::New(env, "invalid voucher fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto voucheeHex = info[2].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t voucheeFp;
    if (!HexToFingerprint(voucheeHex, voucheeFp)) {
        Napi::TypeError::New(env, "invalid vouchee fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto pubBuf = info[3].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    trellis_err_t err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &pub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid voucher public bundle").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_vouch_t vouch;
    memset(&vouch, 0, sizeof(vouch));
    memcpy(&vouch.voucher, &voucherFp, sizeof(trellis_fingerprint_t));
    memcpy(&vouch.vouchee, &voucheeFp, sizeof(trellis_fingerprint_t));

    err = trellis_sybil_publish_vouch(sybil_, gossip->raw(), &vouch, &pub);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value SybilManager::SubscribeVouches(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (gossip: TrellisGossip)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto *gossip = Napi::ObjectWrap<Gossip>::Unwrap(info[0].As<Napi::Object>());
    if (!gossip || !gossip->raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized gossip object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_sybil_subscribe_vouches(sybil_, gossip->raw());
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value Sybil::HcoIssue(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_hco_challenge_t challenge;
    memset(&challenge, 0, sizeof(challenge));

    trellis_err_t err = trellis_hco_issue(&challenge);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("hcoIssue failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto obj = Napi::Object::New(env);
    obj.Set("challengeId", Napi::Buffer<uint8_t>::Copy(env, challenge.challenge_id, 16));
    obj.Set("issuedAt", Napi::Number::New(env, static_cast<double>(challenge.issued_at)));
    obj.Set("expiresAt", Napi::Number::New(env, static_cast<double>(challenge.expires_at)));
    obj.Set("payload", Napi::Buffer<uint8_t>::Copy(env, challenge.payload, challenge.payload_len));
    return obj;
}

Napi::Value Sybil::HcoVerify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (challenge: HcoChallenge, response: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto challengeObj = info[0].As<Napi::Object>();
    trellis_hco_challenge_t challenge;
    memset(&challenge, 0, sizeof(challenge));

    auto cidBuf = challengeObj.Get("challengeId").As<Napi::Buffer<uint8_t>>();
    if (cidBuf.Length() < 16) {
        Napi::TypeError::New(env, "challengeId must be 16 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    memcpy(challenge.challenge_id, cidBuf.Data(), 16);
    challenge.issued_at = static_cast<uint64_t>(
        challengeObj.Get("issuedAt").As<Napi::Number>().Int64Value());
    challenge.expires_at = static_cast<uint64_t>(
        challengeObj.Get("expiresAt").As<Napi::Number>().Int64Value());

    auto payloadBuf = challengeObj.Get("payload").As<Napi::Buffer<uint8_t>>();
    size_t plen = payloadBuf.Length();
    if (plen > 256) plen = 256;
    memcpy(challenge.payload, payloadBuf.Data(), plen);
    challenge.payload_len = plen;

    auto resp = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_hco_verify(&challenge, resp.Data(), resp.Length());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("hcoVerify failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Sybil::HcoIsCurrent(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_hco_is_current(&fp));
}

Napi::Value Sybil::HcoFreshness(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env, trellis_hco_freshness(&fp));
}

}  // namespace trellis
