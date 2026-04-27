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

#include "router.h"
#include "mesh.h"
#include "guard.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference Router::constructor_;

void Router::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisRouter", {
        InstanceAccessor<&Router::GetMode>("mode"),
        InstanceMethod<&Router::SetMode>("setMode"),
        InstanceMethod<&Router::SetGuard>("setGuard"),
        InstanceMethod<&Router::ExcludeJurisdictions>("excludeJurisdictions"),
        InstanceMethod<&Router::Send>("send"),
        InstanceMethod<&Router::SendWithFlags>("sendWithFlags"),
        InstanceMethod<&Router::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisRouter", func);
}

Router::Router(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Router>(info), router_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (mesh)").ThrowAsJavaScriptException();
        return;
    }
    auto* mesh = Napi::ObjectWrap<Mesh>::Unwrap(info[0].As<Napi::Object>());
    if (!mesh || !mesh->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh object").ThrowAsJavaScriptException();
        return;
    }
    mesh_ref_ = Napi::Persistent(info[0].As<Napi::Object>());
    router_ = trellis_router_new(mesh->Raw(), nullptr);
    if (!router_) {
        Napi::Error::New(env, "failed to create router").ThrowAsJavaScriptException();
    }
}

Router::~Router() {
    if (router_) trellis_router_free(router_);
}

Napi::Value Router::GetMode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env, trellis_router_mode(router_));
}

void Router::SetMode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (mode: number)").ThrowAsJavaScriptException();
        return;
    }
    auto mode = static_cast<trellis_routing_mode_t>(info[0].As<Napi::Number>().Int32Value());
    trellis_err_t err = trellis_router_set_mode(router_, mode);
    ThrowIfError(env, err);
}

void Router::SetGuard(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected (guard)").ThrowAsJavaScriptException();
        return;
    }
    auto* guard = Napi::ObjectWrap<Guard>::Unwrap(info[0].As<Napi::Object>());
    if (!guard || !guard->raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized guard object").ThrowAsJavaScriptException();
        return;
    }
    trellis_router_set_guard(router_, guard->raw());
}

void Router::ExcludeJurisdictions(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsArray()) {
        Napi::TypeError::New(env, "expected (codes: string[])").ThrowAsJavaScriptException();
        return;
    }
    auto arr = info[0].As<Napi::Array>();
    std::vector<std::string> strs;
    std::vector<const char*> ptrs;
    strs.reserve(arr.Length());
    ptrs.reserve(arr.Length());
    for (uint32_t i = 0; i < arr.Length(); i++) {
        strs.push_back(arr.Get(i).As<Napi::String>().Utf8Value());
        ptrs.push_back(strs.back().c_str());
    }
    ptrs.push_back(nullptr);
    trellis_err_t err = trellis_route_exclude_jurisdictions(
        router_, ptrs.data());
    ThrowIfError(env, err);
}

struct RouterSendCtx {
    Napi::ThreadSafeFunction tsfn;
    trellis_err_t result;
};

static void RouterSendCb(trellis_err_t err, void* ctx) {
    auto* sc = static_cast<RouterSendCtx*>(ctx);
    sc->result = err;
    sc->tsfn.BlockingCall([sc](Napi::Env env, Napi::Function jsCallback) {
        if (sc->result != TRELLIS_OK) {
            jsCallback.Call({Napi::Error::New(env, trellis_err_str(sc->result)).Value()});
        } else {
            jsCallback.Call({env.Null()});
        }
    });
    sc->tsfn.Release();
}

void Router::Send(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (destFp, data, cb?)").ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    auto buf = info[1].As<Napi::Buffer<uint8_t>>();

    if (info.Length() >= 3 && info[2].IsFunction()) {
        auto cb = info[2].As<Napi::Function>();
        auto* ctx = new RouterSendCtx();
        ctx->tsfn = Napi::ThreadSafeFunction::New(env, cb, "router_send", 0, 1,
            [ctx](Napi::Env) { delete ctx; });
        trellis_router_send(router_, &fp, buf.Data(), buf.Length(), RouterSendCb, ctx);
    } else {
        trellis_err_t err = trellis_router_send(router_, &fp, buf.Data(), buf.Length(), nullptr, nullptr);
        ThrowIfError(env, err);
    }
}

void Router::SendWithFlags(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!router_) {
        Napi::Error::New(env, "router has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsBuffer() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "expected (destFp, data, flags, cb?)").ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    auto buf = info[1].As<Napi::Buffer<uint8_t>>();
    auto flags = static_cast<uint8_t>(info[2].As<Napi::Number>().Uint32Value());

    if (info.Length() >= 4 && info[3].IsFunction()) {
        auto cb = info[3].As<Napi::Function>();
        auto* ctx = new RouterSendCtx();
        ctx->tsfn = Napi::ThreadSafeFunction::New(env, cb, "router_send_flags", 0, 1,
            [ctx](Napi::Env) { delete ctx; });
        trellis_router_send_with_flags(router_, &fp, buf.Data(), buf.Length(), flags, RouterSendCb, ctx);
    } else {
        trellis_err_t err = trellis_router_send_with_flags(router_, &fp, buf.Data(), buf.Length(), flags, nullptr, nullptr);
        ThrowIfError(env, err);
    }
}

void Router::Destroy(const Napi::CallbackInfo& info) {
    if (router_) {
        trellis_router_free(router_);
        router_ = nullptr;
    }
    mesh_ref_.Reset();
}

}  // namespace trellis
