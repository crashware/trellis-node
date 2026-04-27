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

#include "morph.h"
#include "ratchet.h"
#include "helpers.h"

namespace trellis {

Napi::FunctionReference MorphEngine::constructor_;

void MorphEngine::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "MorphEngine", {
        InstanceMethod<&MorphEngine::SetSessionKey>("setSessionKey"),
        InstanceMethod<&MorphEngine::Encode>("encode"),
        InstanceMethod<&MorphEngine::Decode>("decode"),
        InstanceMethod<&MorphEngine::Inspect>("inspect"),
        InstanceMethod<&MorphEngine::ConstantRatePad>("constantRatePad"),
        InstanceMethod<&MorphEngine::IsConstantRate>("isConstantRate"),
        InstanceMethod<&MorphEngine::SetRequireConstantRate>("setRequireConstantRate"),
        InstanceMethod<&MorphEngine::JitterDelay>("jitterDelay"),
        InstanceMethod<&MorphEngine::GenerateCover>("generateCover"),
        InstanceMethod<&MorphEngine::GenerateCoverRatchet>("generateCoverRatchet"),
        InstanceMethod<&MorphEngine::ConstantRateInterval>("constantRateInterval"),
        InstanceMethod<&MorphEngine::SetTimingProfile>("setTimingProfile"),
        InstanceMethod<&MorphEngine::ProtocolJitter>("protocolJitter"),
        InstanceMethod<&MorphEngine::ShouldBurst>("shouldBurst"),
        InstanceMethod<&MorphEngine::CellFragment>("cellFragment"),
        InstanceMethod<&MorphEngine::Destroy>("destroy"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("MorphEngine", func);
    exports.Set("TrellisMorph", func);
}

MorphEngine::MorphEngine(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<MorphEngine>(info), morph_(nullptr) {
    auto env = info.Env();

    trellis_morph_config_t cfg = trellis_morph_config_default();

    if (info.Length() > 0 && info[0].IsObject()) {
        auto opts = info[0].As<Napi::Object>();
        if (opts.Has("metamorphic")) {
            cfg.metamorphic = opts.Get("metamorphic").As<Napi::Boolean>().Value();
        }
        if (opts.Has("minJitterMs")) {
            cfg.min_jitter_ms = opts.Get("minJitterMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("maxJitterMs")) {
            cfg.max_jitter_ms = opts.Get("maxJitterMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("coverTrafficIntervalMs")) {
            cfg.cover_traffic_interval_ms =
                opts.Get("coverTrafficIntervalMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("constantRate")) {
            cfg.constant_rate = opts.Get("constantRate").As<Napi::Boolean>().Value();
        }
        if (opts.Has("constantRateIntervalMs")) {
            cfg.constant_rate_interval_ms =
                opts.Get("constantRateIntervalMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("constantRateFrameSize")) {
            cfg.constant_rate_frame_size =
                opts.Get("constantRateFrameSize").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("requireConstantRate")) {
            cfg.require_constant_rate =
                opts.Get("requireConstantRate").As<Napi::Boolean>().Value();
        }
        if (opts.Has("burstMinChunk")) {
            cfg.burst_min_chunk = opts.Get("burstMinChunk").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("burstMaxChunk")) {
            cfg.burst_max_chunk = opts.Get("burstMaxChunk").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("cellMode")) {
            cfg.cell_mode = opts.Get("cellMode").As<Napi::Boolean>().Value();
        }
        if (opts.Has("cellSize")) {
            cfg.cell_size = opts.Get("cellSize").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("dpEpsilon")) {
            cfg.dp_epsilon = opts.Get("dpEpsilon").As<Napi::Number>().DoubleValue();
        }
    }

    morph_ = trellis_morph_new(&cfg);
    if (!morph_) {
        Napi::Error::New(env, "failed to create morph engine").ThrowAsJavaScriptException();
    }
}

MorphEngine::~MorphEngine() {
    if (morph_) {
        trellis_morph_free(morph_);
    }
}

Napi::Value MorphEngine::SetSessionKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_morph_set_session_key(morph_, key.Data(), key.Length());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("setSessionKey failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value MorphEngine::Encode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};

    trellis_err_t err = trellis_morph_encode(morph_, data.Data(), data.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("encode failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value MorphEngine::Decode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_buf_t out = {};

    trellis_err_t err = trellis_morph_decode(morph_, data.Data(), data.Length(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("decode failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value MorphEngine::Inspect(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    auto stats = trellis_morph_inspect(morph_);

    auto result = Napi::Object::New(env);
    result.Set("encoding", Napi::Number::New(env, static_cast<int>(stats.encoding)));
    result.Set("formatIndex", Napi::Number::New(env, stats.format_index));
    result.Set("frameCount", Napi::Number::New(env, stats.frame_count));
    result.Set("magicBytes",
               Napi::Buffer<uint8_t>::Copy(env, stats.magic_bytes, 4));
    return result;
}

Napi::Value MorphEngine::ConstantRatePad(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    const uint8_t *data = nullptr;
    size_t len = 0;
    if (info.Length() > 0 && info[0].IsBuffer()) {
        auto buf = info[0].As<Napi::Buffer<uint8_t>>();
        data = buf.Data();
        len = buf.Length();
    }

    trellis_buf_t out = {};
    trellis_err_t err = trellis_morph_constant_rate_pad(morph_, data, len, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("constantRatePad failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return result;
}

Napi::Value MorphEngine::IsConstantRate(const Napi::CallbackInfo& info) {
    return Napi::Boolean::New(info.Env(), trellis_morph_is_constant_rate(morph_));
}

Napi::Value MorphEngine::SetRequireConstantRate(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBoolean()) {
        Napi::TypeError::New(env, "expected boolean").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_morph_set_require_constant_rate(morph_,
        info[0].As<Napi::Boolean>().Value());
    return env.Undefined();
}

Napi::Value MorphEngine::JitterDelay(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env, trellis_morph_jitter_delay(morph_));
}

Napi::Value MorphEngine::GenerateCover(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_buf_t out = {};
    trellis_err_t err = trellis_morph_generate_cover(morph_, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("generateCover failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return TrellisBufToBuffer(env, out);
}

Napi::Value MorphEngine::GenerateCoverRatchet(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected TrellisRatchet").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto* ratchet = Napi::ObjectWrap<Ratchet>::Unwrap(info[0].As<Napi::Object>());
    if (!ratchet) {
        Napi::TypeError::New(env, "argument is not a TrellisRatchet").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_buf_t out = {};
    trellis_err_t err = trellis_morph_generate_cover_ratchet(morph_, ratchet->raw(), &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("generateCoverRatchet failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return TrellisBufToBuffer(env, out);
}

Napi::Value MorphEngine::ConstantRateInterval(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env, trellis_morph_constant_rate_interval(morph_));
}

void MorphEngine::SetTimingProfile(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected number").ThrowAsJavaScriptException();
        return;
    }
    trellis_morph_set_timing_profile(morph_,
        static_cast<trellis_timing_profile_t>(info[0].As<Napi::Number>().Uint32Value()));
}

Napi::Value MorphEngine::ProtocolJitter(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env, trellis_morph_protocol_jitter(morph_));
}

Napi::Value MorphEngine::ShouldBurst(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    uint32_t burst_count = 0;
    bool should = trellis_morph_should_burst(morph_, &burst_count);
    auto result = Napi::Object::New(env);
    result.Set("shouldBurst", Napi::Boolean::New(env, should));
    result.Set("burstCount", Napi::Number::New(env, burst_count));
    return result;
}

Napi::Value MorphEngine::CellFragment(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!morph_) {
        Napi::Error::New(env, "morph destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    constexpr size_t MAX_CELLS = 256;
    trellis_buf_t cells[MAX_CELLS] = {};
    size_t cell_count = 0;

    trellis_err_t err = trellis_morph_cell_fragment(
        morph_, data.Data(), data.Length(), cells, &cell_count, MAX_CELLS);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("cellFragment failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto arr = Napi::Array::New(env, cell_count);
    for (size_t i = 0; i < cell_count; i++) {
        Napi::Buffer<uint8_t> buf;
        if (cells[i].data && cells[i].len > 0) {
            buf = Napi::Buffer<uint8_t>::Copy(env, cells[i].data, cells[i].len);
        } else {
            buf = Napi::Buffer<uint8_t>::New(env, 0);
        }
        arr.Set(static_cast<uint32_t>(i), buf);
        trellis_buf_free(&cells[i]);
    }
    return arr;
}

void MorphEngine::Destroy(const Napi::CallbackInfo& info) {
    if (morph_) {
        trellis_morph_free(morph_);
        morph_ = nullptr;
    }
}

Napi::Value Morph::CellReassemble(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsArray()) {
        Napi::TypeError::New(env, "expected Buffer[]").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto arr = info[0].As<Napi::Array>();
    size_t count = arr.Length();
    std::vector<trellis_buf_t> bufs(count);

    for (size_t i = 0; i < count; i++) {
        auto item = arr.Get(static_cast<uint32_t>(i));
        if (!item.IsBuffer()) {
            Napi::TypeError::New(env, "expected array of Buffers").ThrowAsJavaScriptException();
            return env.Undefined();
        }
        auto buf = item.As<Napi::Buffer<uint8_t>>();
        bufs[i].data = buf.Data();
        bufs[i].len = buf.Length();
    }

    trellis_buf_t out = {};
    trellis_err_t err = trellis_morph_cell_reassemble(bufs.data(), count, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("cellReassemble failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return TrellisBufToBuffer(env, out);
}

void Morph::Init(Napi::Env env, Napi::Object exports) {
    MorphEngine::Init(env, exports);
    exports.Set("cellReassemble",
                Napi::Function::New(env, CellReassemble, "cellReassemble"));
}

}  // namespace trellis
