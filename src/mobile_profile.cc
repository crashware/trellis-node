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

#include "mobile_profile.h"
#include "client.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference MobileProfile::constructor_;

void MobileProfile::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisMobileProfile", {
        InstanceMethod<&MobileProfile::Apply>("apply"),
        InstanceMethod<&MobileProfile::SetBattery>("setBattery"),
        InstanceAccessor<&MobileProfile::GetEffectiveCoverRate>("effectiveCoverRate"),
        InstanceMethod<&MobileProfile::PerfBegin>("perfBegin"),
        InstanceMethod<&MobileProfile::PerfEnd>("perfEnd"),
        InstanceMethod<&MobileProfile::PerfBytes>("perfBytes"),
        InstanceMethod<&MobileProfile::PerfReport>("perfReport"),
        InstanceMethod<&MobileProfile::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisMobileProfile", func);
}

MobileProfile::MobileProfile(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<MobileProfile>(info), profile_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (client)").ThrowAsJavaScriptException();
        return;
    }
    auto* client = Napi::ObjectWrap<Client>::Unwrap(info[0].As<Napi::Object>());
    if (!client || !client->Raw()) {
        Napi::TypeError::New(env, "invalid client object").ThrowAsJavaScriptException();
        return;
    }
    client_ref_ = Napi::Persistent(info[0].As<Napi::Object>());

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    profile_ = trellis_mobile_profile_new(client->Raw(), loop);
    if (!profile_) {
        Napi::Error::New(env, "failed to create mobile profile").ThrowAsJavaScriptException();
    }
}

MobileProfile::~MobileProfile() {
    if (profile_) trellis_mobile_profile_free(profile_);
}

void MobileProfile::Apply(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsBoolean() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (consumeOnly: boolean, coverBudget: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    bool consume_only = info[0].As<Napi::Boolean>().Value();
    uint32_t cover_budget = info[1].As<Napi::Number>().Uint32Value();
    trellis_err_t err = trellis_mobile_profile_apply(
        profile_, consume_only, cover_budget, nullptr, nullptr);
    ThrowIfError(env, err);
}

void MobileProfile::SetBattery(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsBoolean() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (charging: boolean, capacityPct: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    bool charging = info[0].As<Napi::Boolean>().Value();
    int capacity_pct = info[1].As<Napi::Number>().Int32Value();
    trellis_mobile_set_battery(profile_, charging, capacity_pct);
}

Napi::Value MobileProfile::GetEffectiveCoverRate(const Napi::CallbackInfo& info) {
    if (!profile_) {
        return Napi::Number::New(info.Env(), 0);
    }
    return Napi::Number::New(info.Env(), trellis_mobile_effective_cover_rate(profile_));
}

Napi::Value MobileProfile::PerfBegin(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (label: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto label = info[0].As<Napi::String>().Utf8Value();
    int token = trellis_mobile_perf_begin(profile_, label.c_str());
    return Napi::Number::New(env, token);
}

void MobileProfile::PerfEnd(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsNumber() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (token: number, bytes: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    int token = info[0].As<Napi::Number>().Int32Value();
    size_t bytes = static_cast<size_t>(info[1].As<Napi::Number>().Int64Value());
    trellis_mobile_perf_end(profile_, token, bytes);
}

void MobileProfile::PerfBytes(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsBoolean() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (tx: boolean, bytes: number)")
            .ThrowAsJavaScriptException();
        return;
    }
    bool tx = info[0].As<Napi::Boolean>().Value();
    size_t bytes = static_cast<size_t>(info[1].As<Napi::Number>().Int64Value());
    trellis_mobile_perf_bytes(profile_, tx, bytes);
}

Napi::Value MobileProfile::PerfReport(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!profile_) {
        Napi::Error::New(env, "profile destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    constexpr size_t kBufCap = 65536;
    std::vector<char> buf(kBufCap);
    size_t len = trellis_mobile_perf_report(profile_, buf.data(), kBufCap);
    return Napi::String::New(env, buf.data(), len);
}

void MobileProfile::Destroy(const Napi::CallbackInfo& info) {
    if (profile_) {
        trellis_mobile_profile_free(profile_);
        profile_ = nullptr;
    }
    client_ref_.Reset();
}

}  // namespace trellis
