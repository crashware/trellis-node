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

#include "mimicry.h"
#include "morph.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference MimicryProbe::constructor_;

void MimicryProbe::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisMimicryProbe", {
        InstanceMethod<&MimicryProbe::Start>("start"),
        InstanceMethod<&MimicryProbe::Stop>("stop"),
        InstanceMethod<&MimicryProbe::OnFailure>("onFailure"),
        InstanceAccessor<&MimicryProbe::GetSelected>("selected"),
        InstanceMethod<&MimicryProbe::AddEndpoint>("addEndpoint"),
        InstanceMethod<&MimicryProbe::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisMimicryProbe", func);
}

MimicryProbe::MimicryProbe(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<MimicryProbe>(info), probe_(nullptr) {
    auto env = info.Env();

    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (morph)").ThrowAsJavaScriptException();
        return;
    }

    auto* morph = Napi::ObjectWrap<MorphEngine>::Unwrap(info[0].As<Napi::Object>());
    if (!morph || !morph->Raw()) {
        Napi::TypeError::New(env, "invalid morph object").ThrowAsJavaScriptException();
        return;
    }

    morph_ref_ = Napi::Persistent(info[0].As<Napi::Object>());

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);

    probe_ = trellis_mimicry_probe_new(loop, morph->Raw());
    if (!probe_) {
        Napi::Error::New(env, "failed to create mimicry probe").ThrowAsJavaScriptException();
    }
}

MimicryProbe::~MimicryProbe() {
    stopped_ = true;
    if (tsfn_) tsfn_.Release();
    if (probe_) trellis_mimicry_probe_free(probe_);
}

void MimicryProbe::SelectCallback(trellis_timing_profile_t profile, void* ctx) {
    auto* self = static_cast<MimicryProbe*>(ctx);
    if (self->stopped_.load(std::memory_order_acquire)) return;
    auto* val = new int(static_cast<int>(profile));
    self->tsfn_.BlockingCall(val, [](Napi::Env env, Napi::Function jsCb, int* p) {
        jsCb.Call({ Napi::Number::New(env, *p) });
        delete p;
    });
}

Napi::Value MimicryProbe::Start(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!probe_) {
        Napi::Error::New(env, "probe destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (info.Length() >= 1 && info[0].IsFunction()) {
        stopped_ = false;
        tsfn_ = Napi::ThreadSafeFunction::New(
            env, info[0].As<Napi::Function>(), "mimicry_select_cb", 0, 1);

        trellis_err_t err = trellis_mimicry_probe_start(
            probe_,
            reinterpret_cast<trellis_mimicry_select_cb>(SelectCallback),
            this);
        if (err != TRELLIS_OK) {
            tsfn_.Release();
            tsfn_ = {};
            Napi::Error::New(env, std::string("start failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    } else {
        trellis_err_t err = trellis_mimicry_probe_start(probe_, nullptr, nullptr);
        if (err != TRELLIS_OK) {
            Napi::Error::New(env, std::string("start failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    }
    return env.Undefined();
}

void MimicryProbe::Stop(const Napi::CallbackInfo& info) {
    stopped_ = true;
    if (probe_) {
        trellis_mimicry_probe_stop(probe_);
    }
    if (tsfn_) {
        tsfn_.Release();
        tsfn_ = {};
    }
}

void MimicryProbe::OnFailure(const Napi::CallbackInfo& info) {
    if (probe_) {
        trellis_mimicry_probe_on_failure(probe_);
    }
}

Napi::Value MimicryProbe::GetSelected(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!probe_) {
        Napi::Error::New(env, "probe destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
        static_cast<int>(trellis_mimicry_probe_selected(probe_)));
}

Napi::Value MimicryProbe::AddEndpoint(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!probe_) {
        Napi::Error::New(env, "probe destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 3 || !info[0].IsNumber() || !info[1].IsString() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "expected (profile, ip, port)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto profile = static_cast<trellis_timing_profile_t>(
        info[0].As<Napi::Number>().Uint32Value());
    std::string ip = info[1].As<Napi::String>().Utf8Value();
    uint16_t port = static_cast<uint16_t>(info[2].As<Napi::Number>().Uint32Value());

    trellis_err_t err = trellis_mimicry_probe_add_endpoint(probe_, profile, ip.c_str(), port);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("addEndpoint failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void MimicryProbe::Destroy(const Napi::CallbackInfo& info) {
    stopped_ = true;
    if (tsfn_) {
        tsfn_.Release();
        tsfn_ = {};
    }
    if (probe_) {
        trellis_mimicry_probe_free(probe_);
        probe_ = nullptr;
    }
    morph_ref_.Reset();
}

}  // namespace trellis
