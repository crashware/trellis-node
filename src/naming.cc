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

#include "naming.h"
#include "mesh.h"
#include "identity.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference Naming::constructor_;

void Naming::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisNaming", {
        InstanceMethod<&Naming::Register>("register_"),
        InstanceMethod<&Naming::Resolve>("resolve"),
        InstanceMethod<&Naming::VerifyRecord>("verifyRecord"),
        InstanceMethod<&Naming::SetPetname>("setPetname"),
        InstanceMethod<&Naming::GetPetname>("getPetname"),
        InstanceMethod<&Naming::RemovePetname>("removePetname"),
        InstanceMethod<&Naming::ImportDnsTxt>("importDnsTxt"),
        InstanceMethod<&Naming::ExportDnsTxt>("exportDnsTxt"),
        InstanceMethod<&Naming::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisNaming", func);
}

Naming::Naming(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Naming>(info), naming_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (mesh, identity)")
            .ThrowAsJavaScriptException();
        return;
    }
    auto* mesh = Napi::ObjectWrap<Mesh>::Unwrap(info[0].As<Napi::Object>());
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[1].As<Napi::Object>());
    if (!mesh || !mesh->Raw() || !id || !id->raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh/identity object").ThrowAsJavaScriptException();
        return;
    }
    mesh_ref_ = Napi::Persistent(info[0].As<Napi::Object>());
    identity_ref_ = Napi::Persistent(info[1].As<Napi::Object>());

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    naming_ = trellis_naming_new(mesh->Raw(), const_cast<trellis_identity_t*>(id->raw()), loop);
    if (!naming_) {
        Napi::Error::New(env, "failed to create naming").ThrowAsJavaScriptException();
    }
}

Naming::~Naming() {
    if (naming_) trellis_naming_free(naming_);
}

void Naming::Register(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (alias: string)").ThrowAsJavaScriptException();
        return;
    }
    auto alias = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_naming_register(naming_, alias.c_str());
    ThrowIfError(env, err);
}

struct ResolveCtx {
    Napi::ThreadSafeFunction tsfn;
};

static void ResolveCb(const char* alias, const trellis_fingerprint_t* fp,
                      trellis_err_t err, void* ctx) {
    auto* rc = static_cast<ResolveCtx*>(ctx);
    trellis_err_t capturedErr = err;
    trellis_fingerprint_t capturedFp;
    if (fp) capturedFp = *fp;
    std::string capturedAlias = alias ? alias : "";

    rc->tsfn.BlockingCall([capturedErr, capturedFp, hasFp = (fp != nullptr),
                           capturedAlias](Napi::Env env, Napi::Function jsCb) {
        if (capturedErr != TRELLIS_OK) {
            jsCb.Call({
                Napi::Error::New(env, trellis_err_str(capturedErr)).Value(),
                env.Null(),
                env.Null(),
            });
        } else if (hasFp) {
            jsCb.Call({
                env.Null(),
                Napi::String::New(env, capturedAlias),
                Napi::String::New(env, FingerprintToHex(capturedFp)),
            });
        } else {
            jsCb.Call({env.Null(), Napi::String::New(env, capturedAlias), env.Null()});
        }
    });
    rc->tsfn.Release();
    delete rc;
}

void Naming::Resolve(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (alias: string, cb: Function)")
            .ThrowAsJavaScriptException();
        return;
    }
    auto alias = info[0].As<Napi::String>().Utf8Value();
    auto* ctx = new ResolveCtx();
    ctx->tsfn = Napi::ThreadSafeFunction::New(
        env, info[1].As<Napi::Function>(), "naming_resolve", 0, 1);
    trellis_err_t err = trellis_naming_resolve(naming_, alias.c_str(), ResolveCb, ctx);
    if (err != TRELLIS_OK) {
        ctx->tsfn.Release();
        delete ctx;
        ThrowIfError(env, err);
    }
}

Napi::Value Naming::VerifyRecord(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (record: Buffer, ed25519Pk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto rec = info[0].As<Napi::Buffer<uint8_t>>();
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_naming_verify_record(
        naming_, rec.Data(), rec.Length(), pk.Data());
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

void Naming::SetPetname(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (fp: string, label: string)")
            .ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    auto label = info[1].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_naming_set_petname(naming_, &fp, label.c_str());
    ThrowIfError(env, err);
}

Napi::Value Naming::GetPetname(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (fp: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const char* label = trellis_naming_get_petname(naming_, &fp);
    if (!label) return env.Null();
    return Napi::String::New(env, label);
}

void Naming::RemovePetname(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (fp: string)").ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return;
    }
    trellis_naming_remove_petname(naming_, &fp);
}

void Naming::ImportDnsTxt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (alias: string, txtRecord: string)")
            .ThrowAsJavaScriptException();
        return;
    }
    auto alias = info[0].As<Napi::String>().Utf8Value();
    auto txt = info[1].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_naming_import_dns_txt(naming_, alias.c_str(), txt.c_str());
    ThrowIfError(env, err);
}

Napi::Value Naming::ExportDnsTxt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!naming_) {
        Napi::Error::New(env, "naming is destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (alias: string)").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto alias = info[0].As<Napi::String>().Utf8Value();
    char buf[1024];
    trellis_err_t err = trellis_naming_export_dns_txt(naming_, alias.c_str(), buf, sizeof(buf));
    if (err != TRELLIS_OK) return env.Null();
    return Napi::String::New(env, buf);
}

void Naming::Destroy(const Napi::CallbackInfo& info) {
    if (naming_) {
        trellis_naming_free(naming_);
        naming_ = nullptr;
    }
    mesh_ref_.Reset();
    identity_ref_.Reset();
}

}  // namespace trellis
