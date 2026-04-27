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

#include "conn_pow.h"
#include "helpers.h"
#include <cstring>

namespace trellis {

Napi::FunctionReference ConnPowServer::constructor_;

void ConnPowServer::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisConnPowServer", {
        InstanceMethod<&ConnPowServer::Generate>("generate"),
        InstanceMethod<&ConnPowServer::Verify>("verify"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisConnPowServer", func);
}

ConnPowServer::ConnPowServer(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<ConnPowServer>(info), server_(nullptr) {
    auto env = info.Env();
    uint32_t iters = TRELLIS_CONN_POW_DEFAULT_ITERS;
    if (info.Length() >= 1 && info[0].IsNumber())
        iters = info[0].As<Napi::Number>().Uint32Value();
    server_ = trellis_conn_pow_server_new(iters);
    if (!server_) {
        Napi::Error::New(env, "failed to create PoW server").ThrowAsJavaScriptException();
    }
}

ConnPowServer::~ConnPowServer() {
    if (server_) trellis_conn_pow_server_free(server_);
}

Napi::Value ConnPowServer::Generate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    trellis_conn_pow_challenge_t ch;
    trellis_err_t err = trellis_conn_pow_generate(server_, &ch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("generate failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t buf[TRELLIS_CONN_POW_CHALLENGE_LEN];
    err = trellis_conn_pow_challenge_serialize(&ch, buf);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("challenge serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Buffer<uint8_t>::Copy(env, buf, TRELLIS_CONN_POW_CHALLENGE_LEN);
}

Napi::Value ConnPowServer::Verify(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (challenge: Buffer, solution: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto chBuf = info[0].As<Napi::Buffer<uint8_t>>();
    auto solBuf = info[1].As<Napi::Buffer<uint8_t>>();

    trellis_conn_pow_challenge_t ch;
    trellis_err_t err = trellis_conn_pow_challenge_deserialize(chBuf.Data(), chBuf.Length(), &ch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid challenge").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_conn_pow_solution_t sol;
    err = trellis_conn_pow_solution_deserialize(solBuf.Data(), solBuf.Length(), &sol);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid solution").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    err = trellis_conn_pow_verify(server_, &ch, &sol);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

void ConnPow::Init(Napi::Env env, Napi::Object exports) {
    ConnPowServer::Init(env, exports);

    auto connPow = Napi::Object::New(env);
    connPow.Set("solve", Napi::Function::New(env, Solve, "solve"));
    connPow.Set("challengeSerialize", Napi::Function::New(env, ChallengeSerialize, "challengeSerialize"));
    connPow.Set("challengeDeserialize", Napi::Function::New(env, ChallengeDeserialize, "challengeDeserialize"));
    connPow.Set("solutionSerialize", Napi::Function::New(env, SolutionSerialize, "solutionSerialize"));
    connPow.Set("solutionDeserialize", Napi::Function::New(env, SolutionDeserialize, "solutionDeserialize"));
    connPow.Set("compute", Napi::Function::New(env, Compute, "compute"));
    connPow.Set("computePublic", Napi::Function::New(env, ComputePublic, "computePublic"));

    connPow.Set("CHALLENGE_LEN", Napi::Number::New(env, TRELLIS_CONN_POW_CHALLENGE_LEN));
    connPow.Set("SOLUTION_LEN", Napi::Number::New(env, TRELLIS_CONN_POW_SOLUTION_LEN));
    connPow.Set("DEFAULT_ITERS", Napi::Number::New(env, TRELLIS_CONN_POW_DEFAULT_ITERS));

    exports.Set("connPow", connPow);
}

Napi::Value ConnPow::Solve(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (challenge: Buffer, seed: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto chBuf = info[0].As<Napi::Buffer<uint8_t>>();
    auto seedBuf = info[1].As<Napi::Buffer<uint8_t>>();

    if (seedBuf.Length() < TRELLIS_CONN_POW_SEED_LEN) {
        Napi::TypeError::New(env, "seed must be at least 32 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_conn_pow_challenge_t ch;
    trellis_err_t err = trellis_conn_pow_challenge_deserialize(chBuf.Data(), chBuf.Length(), &ch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid challenge buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_conn_pow_solution_t sol;
    err = trellis_conn_pow_solve(&ch, seedBuf.Data(), &sol);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("solve failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uint8_t buf[TRELLIS_CONN_POW_SOLUTION_LEN];
    trellis_conn_pow_solution_serialize(&sol, buf);
    return Napi::Buffer<uint8_t>::Copy(env, buf, TRELLIS_CONN_POW_SOLUTION_LEN);
}

Napi::Value ConnPow::ChallengeSerialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected challenge object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto obj = info[0].As<Napi::Object>();
    trellis_conn_pow_challenge_t ch;
    ch.seed_id = obj.Get("seedId").As<Napi::Number>().Uint32Value();
    ch.iterations = obj.Get("iterations").As<Napi::Number>().Uint32Value();
    auto nonce = obj.Get("nonce").As<Napi::Buffer<uint8_t>>();
    if (nonce.Length() < TRELLIS_CONN_POW_NONCE_LEN) {
        Napi::TypeError::New(env, "nonce buffer too short").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    memcpy(ch.nonce, nonce.Data(), TRELLIS_CONN_POW_NONCE_LEN);

    uint8_t buf[TRELLIS_CONN_POW_CHALLENGE_LEN];
    trellis_conn_pow_challenge_serialize(&ch, buf);
    return Napi::Buffer<uint8_t>::Copy(env, buf, TRELLIS_CONN_POW_CHALLENGE_LEN);
}

Napi::Value ConnPow::ChallengeDeserialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_conn_pow_challenge_t ch;
    trellis_err_t err = trellis_conn_pow_challenge_deserialize(data.Data(), data.Length(), &ch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid challenge data").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Object::New(env);
    result.Set("seedId", Napi::Number::New(env, ch.seed_id));
    result.Set("iterations", Napi::Number::New(env, ch.iterations));
    result.Set("nonce", Napi::Buffer<uint8_t>::Copy(env, ch.nonce, TRELLIS_CONN_POW_NONCE_LEN));
    return result;
}

Napi::Value ConnPow::SolutionSerialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected solution object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto obj = info[0].As<Napi::Object>();
    trellis_conn_pow_solution_t sol;
    auto nonce = obj.Get("nonce").As<Napi::Buffer<uint8_t>>();
    auto result_hash = obj.Get("result").As<Napi::Buffer<uint8_t>>();
    if (nonce.Length() < TRELLIS_CONN_POW_NONCE_LEN) {
        Napi::TypeError::New(env, "nonce buffer too short").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (result_hash.Length() < TRELLIS_CONN_POW_HASH_LEN) {
        Napi::TypeError::New(env, "result buffer too short").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    memcpy(sol.nonce, nonce.Data(), TRELLIS_CONN_POW_NONCE_LEN);
    memcpy(sol.result, result_hash.Data(), TRELLIS_CONN_POW_HASH_LEN);

    uint8_t buf[TRELLIS_CONN_POW_SOLUTION_LEN];
    trellis_conn_pow_solution_serialize(&sol, buf);
    return Napi::Buffer<uint8_t>::Copy(env, buf, TRELLIS_CONN_POW_SOLUTION_LEN);
}

Napi::Value ConnPow::SolutionDeserialize(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_conn_pow_solution_t sol;
    trellis_err_t err = trellis_conn_pow_solution_deserialize(data.Data(), data.Length(), &sol);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid solution data").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = Napi::Object::New(env);
    result.Set("nonce", Napi::Buffer<uint8_t>::Copy(env, sol.nonce, TRELLIS_CONN_POW_NONCE_LEN));
    result.Set("result", Napi::Buffer<uint8_t>::Copy(env, sol.result, TRELLIS_CONN_POW_HASH_LEN));
    return result;
}

Napi::Value ConnPow::Compute(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsBuffer() || !info[1].IsBuffer() || !info[2].IsNumber()) {
        Napi::TypeError::New(env, "expected (seed: Buffer, nonce: Buffer, iterations: number)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto seedBuf = info[0].As<Napi::Buffer<uint8_t>>();
    auto nonceBuf = info[1].As<Napi::Buffer<uint8_t>>();
    if (seedBuf.Length() < TRELLIS_CONN_POW_SEED_LEN) {
        Napi::TypeError::New(env, "seed must be at least 32 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (nonceBuf.Length() < TRELLIS_CONN_POW_NONCE_LEN) {
        Napi::TypeError::New(env, "nonce must be at least 16 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint32_t iters = info[2].As<Napi::Number>().Uint32Value();
    uint8_t hash[TRELLIS_CONN_POW_HASH_LEN];
    trellis_conn_pow_compute(seedBuf.Data(), nonceBuf.Data(), iters, hash);
    return Napi::Buffer<uint8_t>::Copy(env, hash, TRELLIS_CONN_POW_HASH_LEN);
}

Napi::Value ConnPow::ComputePublic(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected challenge Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto chBuf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_conn_pow_challenge_t ch;
    trellis_err_t err = trellis_conn_pow_challenge_deserialize(chBuf.Data(), chBuf.Length(), &ch);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, "invalid challenge buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint8_t hash[TRELLIS_CONN_POW_HASH_LEN];
    trellis_conn_pow_compute_public(ch.seed_id, ch.nonce, ch.iterations, hash);
    return Napi::Buffer<uint8_t>::Copy(env, hash, TRELLIS_CONN_POW_HASH_LEN);
}

}  // namespace trellis
