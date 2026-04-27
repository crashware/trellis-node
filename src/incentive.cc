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

#include "incentive.h"
#include "identity.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference Incentive::constructor_;

void Incentive::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisIncentive", {
        InstanceMethod<&Incentive::RecordRelay>("recordRelay"),
        InstanceMethod<&Incentive::RecordConsume>("recordConsume"),
        InstanceMethod<&Incentive::AcceptReceipt>("acceptReceipt"),
        InstanceMethod<&Incentive::VerifyReceipt>("verifyReceipt"),
        InstanceMethod<&Incentive::SetLightning>("setLightning"),
        InstanceMethod<&Incentive::Redeem>("redeem"),
        InstanceAccessor<&Incentive::GetTotalRelayed>("totalRelayed"),
        InstanceMethod<&Incentive::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisIncentive", func);
}

Incentive::Incentive(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Incentive>(info), incentive_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (identity)").ThrowAsJavaScriptException();
        return;
    }
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!id || !id->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return;
    }
    identity_ref_ = Napi::Persistent(info[0].As<Napi::Object>());

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    incentive_ = trellis_incentive_new(id->raw(), loop);
    if (!incentive_) {
        Napi::Error::New(env, "failed to create incentive").ThrowAsJavaScriptException();
    }
}

Incentive::~Incentive() {
    if (incentive_) trellis_incentive_free(incentive_);
}

void Incentive::RecordRelay(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!incentive_) {
        Napi::Error::New(env, "incentive destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (peerFp: string, bytes: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    uint64_t bytes = static_cast<uint64_t>(info[1].As<Napi::Number>().Int64Value());
    trellis_incentive_record_relay(incentive_, &fp, bytes);
}

void Incentive::RecordConsume(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!incentive_) {
        Napi::Error::New(env, "incentive destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (relayFp: string, bytes: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    uint64_t bytes = static_cast<uint64_t>(info[1].As<Napi::Number>().Int64Value());
    trellis_incentive_record_consume(incentive_, &fp, bytes);
}

Napi::Value Incentive::AcceptReceipt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!incentive_) {
        Napi::Error::New(env, "incentive destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (receipt: Buffer, payerPk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto receipt = info[0].As<Napi::Buffer<uint8_t>>();
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_incentive_accept_receipt(
        incentive_, receipt.Data(), receipt.Length(), pk.Data());
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Incentive::VerifyReceipt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (receipt: Buffer, payerPk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto receipt = info[0].As<Napi::Buffer<uint8_t>>();
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    uint64_t bytesFwd = 0;
    trellis_fingerprint_t relayFp;
    trellis_err_t err = trellis_incentive_verify_receipt(
        receipt.Data(), receipt.Length(),
        pk.Data(), &bytesFwd, &relayFp);
    if (err != TRELLIS_OK) {
        ThrowIfError(env, err);
        return env.Undefined();
    }
    auto obj = Napi::Object::New(env);
    obj.Set("bytesFwd", Napi::Number::New(env, static_cast<double>(bytesFwd)));
    obj.Set("relayFp", Napi::String::New(env, FingerprintToHex(relayFp)));
    return obj;
}

void Incentive::SetLightning(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!incentive_) {
        Napi::Error::New(env, "incentive destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (url: string, apiKey: string, "
            "lncliPath?: string, satsPerMb?: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    auto url = info[0].As<Napi::String>().Utf8Value();
    auto key = info[1].As<Napi::String>().Utf8Value();
    const char *lncli = nullptr;
    std::string lncli_str;
    if (info.Length() >= 3 && info[2].IsString()) {
        lncli_str = info[2].As<Napi::String>().Utf8Value();
        lncli = lncli_str.c_str();
    }
    uint64_t sats_per_mb = 0;
    if (info.Length() >= 4 && info[3].IsNumber())
        sats_per_mb = static_cast<uint64_t>(info[3].As<Napi::Number>().Int64Value());
    trellis_incentive_set_lightning(incentive_, url.c_str(), key.c_str(),
                                   lncli, sats_per_mb);
}

Napi::Value Incentive::Redeem(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!incentive_) {
        Napi::Error::New(env, "incentive destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_incentive_redeem(incentive_);
    if (err != TRELLIS_OK) {
        ThrowIfError(env, err);
        return env.Undefined();
    }
    return Napi::Boolean::New(env, true);
}

Napi::Value Incentive::GetTotalRelayed(const Napi::CallbackInfo& info) {
    if (!incentive_) {
        return Napi::Number::New(info.Env(), 0);
    }
    uint64_t total = trellis_incentive_total_relayed(incentive_);
    return Napi::Number::New(info.Env(), static_cast<double>(total));
}

void Incentive::Destroy(const Napi::CallbackInfo& info) {
    if (incentive_) {
        trellis_incentive_free(incentive_);
        incentive_ = nullptr;
    }
    identity_ref_.Reset();
}

}  // namespace trellis
