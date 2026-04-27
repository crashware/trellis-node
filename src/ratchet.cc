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

#include "ratchet.h"
#include "identity.h"
#include "helpers.h"

namespace trellis {

Napi::FunctionReference Ratchet::constructor_;

void Ratchet::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisRatchet", {
        InstanceMethod<&Ratchet::Encrypt>("encrypt"),
        InstanceMethod<&Ratchet::Decrypt>("decrypt"),
        InstanceAccessor<&Ratchet::GetStats>("stats"),
        InstanceMethod<&Ratchet::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisRatchet", func);
}

Ratchet::Ratchet(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Ratchet>(info), ratchet_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected TrellisHandshake").ThrowAsJavaScriptException();
        return;
    }
    auto* hs = Napi::ObjectWrap<Handshake>::Unwrap(info[0].As<Napi::Object>());
    if (!hs || !hs->raw()) {
        Napi::TypeError::New(env, "invalid handshake object").ThrowAsJavaScriptException();
        return;
    }
    ratchet_ = trellis_ratchet_init_from_handshake(hs->raw());
    if (!ratchet_) {
        Napi::Error::New(env, "failed to init ratchet from handshake").ThrowAsJavaScriptException();
    }
}

Ratchet::~Ratchet() {
    if (ratchet_) {
        trellis_ratchet_free(ratchet_);
        ratchet_ = nullptr;
    }
}

Napi::Value Ratchet::Encrypt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!ratchet_) {
        Napi::Error::New(env, "ratchet destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pt = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {0};
    trellis_err_t err = trellis_ratchet_encrypt(ratchet_, pt.Data(), pt.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("ratchet encrypt failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return TrellisBufToBuffer(env, out);
}

Napi::Value Ratchet::Decrypt(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!ratchet_) {
        Napi::Error::New(env, "ratchet destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto ct = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {0};
    trellis_err_t err = trellis_ratchet_decrypt(ratchet_, ct.Data(), ct.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("ratchet decrypt failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return TrellisBufToBuffer(env, out);
}

Napi::Value Ratchet::GetStats(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!ratchet_) {
        Napi::Error::New(env, "ratchet destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_ratchet_stats_t s = trellis_ratchet_stats(ratchet_);
    auto obj = Napi::Object::New(env);
    obj.Set("messagesSent", Napi::Number::New(env, static_cast<double>(s.messages_sent)));
    obj.Set("messagesReceived", Napi::Number::New(env, static_cast<double>(s.messages_received)));
    obj.Set("pqcRatchetSteps", Napi::Number::New(env, static_cast<double>(s.pqc_ratchet_steps)));
    obj.Set("symRatchetSteps", Napi::Number::New(env, static_cast<double>(s.sym_ratchet_steps)));
    return obj;
}

void Ratchet::Destroy(const Napi::CallbackInfo& info) {
    if (ratchet_) {
        trellis_ratchet_free(ratchet_);
        ratchet_ = nullptr;
    }
}

}  // namespace trellis
