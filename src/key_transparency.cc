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

#include "key_transparency.h"
#include "identity.h"
#include "mesh.h"
#include "helpers.h"
#include <cstring>

namespace trellis {

void KeyTransparency::Init(Napi::Env env, Napi::Object exports) {
    auto kt = Napi::Object::New(env);
    kt.Set("verifyEntry", Napi::Function::New(env, VerifyEntry, "verifyEntry"));
    kt.Set("checkPeer", Napi::Function::New(env, CheckPeer, "checkPeer"));
    kt.Set("recordFirstContact", Napi::Function::New(env, RecordFirstContact, "recordFirstContact"));
    kt.Set("publish", Napi::Function::New(env, Publish, "publish"));
    kt.Set("serializeEntry", Napi::Function::New(env, SerializeEntry, "serializeEntry"));
    kt.Set("verifyChain", Napi::Function::New(env, VerifyChain, "verifyChain"));
    exports.Set("kt", kt);
}

Napi::Value KeyTransparency::VerifyEntry(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsBuffer() || !info[2].IsBuffer()) {
        Napi::TypeError::New(env, "expected (entryData: Buffer, expectedPrev: Buffer|null, ed25519Pk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    const uint8_t *prevHash = nullptr;
    uint8_t prevBuf[32];
    if (!info[1].IsNull() && !info[1].IsUndefined() && info[1].IsBuffer()) {
        auto prev = info[1].As<Napi::Buffer<uint8_t>>();
        if (prev.Length() >= 32) {
            memcpy(prevBuf, prev.Data(), 32);
            prevHash = prevBuf;
        }
    }
    auto ed25519Pk = info[2].As<Napi::Buffer<uint8_t>>();

    uint8_t hashOut[32];
    trellis_err_t err = trellis_kt_verify_entry(data.Data(), data.Length(),
                                                  prevHash, ed25519Pk.Data(), hashOut);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("verifyEntry failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, hashOut, 32);
}

Napi::Value KeyTransparency::CheckPeer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, ed25519Pk: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto pk = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_kt_check_peer(&fp, pk.Data());
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value KeyTransparency::RecordFirstContact(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsString() || !info[1].IsBuffer() ||
        !info[2].IsBuffer() || !info[3].IsNumber()) {
        Napi::TypeError::New(env, "expected (fingerprint, ed25519Pk, x25519Pk, sequence)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto edPk = info[1].As<Napi::Buffer<uint8_t>>();
    auto xPk = info[2].As<Napi::Buffer<uint8_t>>();
    uint32_t seq = info[3].As<Napi::Number>().Uint32Value();
    trellis_kt_record_first_contact(&fp, edPk.Data(), xPk.Data(), seq);
    return env.Undefined();
}

Napi::Value KeyTransparency::Publish(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (mesh: TrellisMesh, identity: TrellisIdentity)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *meshWrap = Napi::ObjectWrap<trellis::Mesh>::Unwrap(info[0].As<Napi::Object>());
    if (!meshWrap || !meshWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[1].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_kt_publish(meshWrap->Raw(), idWrap->raw());
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value KeyTransparency::SerializeEntry(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (identity: TrellisIdentity, sequence: number, prevHash?: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* id = Napi::ObjectWrap<Identity>::Unwrap(info[0].As<Napi::Object>());
    if (!id) {
        Napi::TypeError::New(env, "invalid identity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint32_t seq = info[1].As<Napi::Number>().Uint32Value();

    const uint8_t* prevHash = nullptr;
    if (info.Length() > 2 && info[2].IsBuffer()) {
        auto hashBuf = info[2].As<Napi::Buffer<uint8_t>>();
        if (hashBuf.Length() >= 32) prevHash = hashBuf.Data();
    }

    uint8_t buf[4096];
    size_t len = trellis_kt_serialize_entry(id->raw(), seq, prevHash, buf, sizeof(buf));
    if (len == 0) {
        Napi::Error::New(env, "ktSerializeEntry failed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, buf, len);
}

Napi::Value KeyTransparency::VerifyChain(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsObject() || !info[1].IsString() ||
        !info[2].IsNumber() || !info[3].IsFunction()) {
        Napi::TypeError::New(env, "expected (mesh: TrellisMesh, fingerprint: string, toSequence: number, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto* meshWrap = Napi::ObjectWrap<trellis::Mesh>::Unwrap(info[0].As<Napi::Object>());
    if (!meshWrap || !meshWrap->Raw()) {
        Napi::TypeError::New(env, "invalid or uninitialized mesh object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto fpHex = info[1].As<Napi::String>().Utf8Value();
    uint32_t toSeq = info[2].As<Napi::Number>().Uint32Value();
    auto callback = info[3].As<Napi::Function>();

    trellis_fingerprint_t fp;
    if (!HexToFingerprint(fpHex, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    struct VerifyCtx {
        Napi::ThreadSafeFunction tsfn;
    };

    auto tsfn = Napi::ThreadSafeFunction::New(env, callback, "KtVerifyChain", 0, 1);
    auto* ctx = new VerifyCtx{std::move(tsfn)};

    trellis_err_t err = trellis_kt_verify_chain(meshWrap->Raw(), &fp, toSeq,
        [](const trellis_fingerprint_t* /*fp*/, bool chain_valid, void* raw) {
            auto* c = static_cast<VerifyCtx*>(raw);
            auto* valid = new bool(chain_valid);
            c->tsfn.NonBlockingCall(valid,
                [](Napi::Env env, Napi::Function jsCallback, bool* valid) {
                    jsCallback.Call({env.Null(), Napi::Boolean::New(env, *valid)});
                    delete valid;
                });
            c->tsfn.Release();
            delete c;
        }, ctx);

    if (err != TRELLIS_OK) {
        ctx->tsfn.Release();
        delete ctx;
        Napi::Error::New(env, std::string("ktVerifyChain failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }

    return env.Undefined();
}

}  // namespace trellis
