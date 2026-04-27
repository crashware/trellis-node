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

#include "capabilities.h"
#include <vector>
#include <string>

namespace trellis {

Napi::FunctionReference Capabilities::constructor_;

static std::vector<std::string> ReadStringArray(Napi::Env env, Napi::Object obj, const char* key) {
    std::vector<std::string> result;
    if (!obj.Has(key)) return result;
    auto val = obj.Get(key);
    if (!val.IsArray()) return result;
    auto arr = val.As<Napi::Array>();
    for (uint32_t i = 0; i < arr.Length(); i++) {
        result.push_back(arr.Get(i).As<Napi::String>().Utf8Value());
    }
    return result;
}

static Napi::Array StringVecToNapi(Napi::Env env, const char** strs, size_t count) {
    auto arr = Napi::Array::New(env, count);
    for (size_t i = 0; i < count; i++) {
        arr.Set(i, Napi::String::New(env, strs[i] ? strs[i] : ""));
    }
    return arr;
}

static Napi::Object CapsToObject(Napi::Env env, const trellis_capabilities_t* caps) {
    auto obj = Napi::Object::New(env);
    obj.Set("transports", StringVecToNapi(env, caps->transports, caps->transports_count));
    obj.Set("morphModes", StringVecToNapi(env, caps->morph_modes, caps->morph_modes_count));
    obj.Set("media", StringVecToNapi(env, caps->media, caps->media_count));
    obj.Set("features", StringVecToNapi(env, caps->features, caps->features_count));
    obj.Set("extensions", StringVecToNapi(env, caps->extensions, caps->extensions_count));
    return obj;
}

void Capabilities::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisCapabilities", {
        StaticMethod<&Capabilities::Default>("default"),
        StaticMethod<&Capabilities::Negotiate>("negotiate"),
        StaticMethod<&Capabilities::Deserialize>("deserialize"),
        InstanceMethod<&Capabilities::Serialize>("serialize"),
        InstanceMethod<&Capabilities::HasFeature>("hasFeature"),
        InstanceMethod<&Capabilities::PreferredMorph>("preferredMorph"),
        InstanceMethod<&Capabilities::HasTransport>("hasTransport"),
        InstanceMethod<&Capabilities::ToObject>("toObject"),
        InstanceMethod<&Capabilities::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisCapabilities", func);
}

Napi::Object Capabilities::NewInstance(Napi::Env env, const trellis_capabilities_t* caps) {
    auto obj = constructor_.New({});
    auto* self = Napi::ObjectWrap<Capabilities>::Unwrap(obj);
    if (!self) {
        Napi::Error::New(env, "failed to unwrap Capabilities").ThrowAsJavaScriptException();
        return obj;
    }
    if (caps) {
        memcpy(&self->caps_, caps, sizeof(trellis_capabilities_t));
        self->owned_ = true;
    }
    return obj;
}

Capabilities::Capabilities(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Capabilities>(info), caps_{}, owned_(false) {}

Capabilities::~Capabilities() {
    if (owned_) {
        trellis_capabilities_free(&caps_);
        owned_ = false;
    }
}

Napi::Value Capabilities::Default(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_capabilities_t caps = trellis_capabilities_default();
    return NewInstance(env, &caps);
}

Napi::Value Capabilities::Negotiate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (TrellisCapabilities, TrellisCapabilities)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* local = Napi::ObjectWrap<Capabilities>::Unwrap(info[0].As<Napi::Object>());
    auto* remote = Napi::ObjectWrap<Capabilities>::Unwrap(info[1].As<Napi::Object>());
    if (!local || !remote) {
        Napi::TypeError::New(env, "invalid capabilities objects").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_capabilities_t result;
    trellis_err_t err = trellis_capabilities_negotiate(local->raw(), remote->raw(), &result);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("negotiate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return NewInstance(env, &result);
}

Napi::Value Capabilities::Deserialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_capabilities_t caps;
    trellis_err_t err = trellis_capabilities_deserialize(buf.Data(), buf.Length(), &caps);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return NewInstance(env, &caps);
}

Napi::Value Capabilities::Serialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_buf_t out = {0};
    trellis_err_t err = trellis_capabilities_serialize(&caps_, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    free(out.data);
    return result;
}

Napi::Value Capabilities::HasFeature(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto name = info[0].As<Napi::String>().Utf8Value();
    return Napi::Boolean::New(env, trellis_capabilities_has_feature(&caps_, name.c_str()));
}

Napi::Value Capabilities::PreferredMorph(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    const char* morph = trellis_capabilities_preferred_morph(&caps_);
    if (!morph) return env.Null();
    return Napi::String::New(env, morph);
}

Napi::Value Capabilities::HasTransport(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto name = info[0].As<Napi::String>().Utf8Value();
    return Napi::Boolean::New(env, trellis_capabilities_has_transport(&caps_, name.c_str()));
}

Napi::Value Capabilities::ToObject(const Napi::CallbackInfo& info) {
    return CapsToObject(info.Env(), &caps_);
}

void Capabilities::Destroy(const Napi::CallbackInfo& info) {
    if (owned_) {
        trellis_capabilities_free(&caps_);
        owned_ = false;
    }
}

}  // namespace trellis
