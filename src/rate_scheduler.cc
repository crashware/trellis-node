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

#ifndef __EMSCRIPTEN__

#include "rate_scheduler.h"
#include "morph.h"
#include "ratchet.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference RateScheduler::constructor_;

void RateScheduler::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisRateScheduler", {
        InstanceMethod<&RateScheduler::Start>("start"),
        InstanceMethod<&RateScheduler::Stop>("stop"),
        InstanceMethod<&RateScheduler::Push>("push"),
        InstanceMethod<&RateScheduler::PushBatch>("pushBatch"),
        InstanceAccessor<&RateScheduler::GetQueueDepth>("queueDepth"),
        InstanceAccessor<&RateScheduler::GetStats>("stats"),
        InstanceMethod<&RateScheduler::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisRateScheduler", func);
}

RateScheduler::RateScheduler(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<RateScheduler>(info), scheduler_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (morph, ratchet)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto* morph = Napi::ObjectWrap<MorphEngine>::Unwrap(info[0].As<Napi::Object>());
    if (!morph || !morph->Raw()) {
        Napi::TypeError::New(env, "invalid morph object").ThrowAsJavaScriptException();
        return;
    }

    auto* ratchet = Napi::ObjectWrap<Ratchet>::Unwrap(info[1].As<Napi::Object>());
    if (!ratchet || !ratchet->raw()) {
        Napi::TypeError::New(env, "invalid ratchet object").ThrowAsJavaScriptException();
        return;
    }

    morph_ref_ = Napi::Persistent(info[0].As<Napi::Object>());
    ratchet_ref_ = Napi::Persistent(info[1].As<Napi::Object>());

    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);

    scheduler_ = trellis_rate_scheduler_new(morph->Raw(), ratchet->raw(), loop);
    if (!scheduler_) {
        Napi::Error::New(env, "failed to create rate scheduler")
            .ThrowAsJavaScriptException();
    }
}

RateScheduler::~RateScheduler() {
    stopped_ = true;
    if (tsfn_) tsfn_.Release();
    if (scheduler_) trellis_rate_scheduler_free(scheduler_);
}

struct RateSchedulerEvent {
    uint8_t* data;
    size_t len;
    bool is_cover;
};

void RateScheduler::SendCallback(const uint8_t* data, size_t len, bool is_cover, void* ctx) {
    auto* self = static_cast<RateScheduler*>(ctx);
    if (self->stopped_.load(std::memory_order_acquire)) return;
    auto* ev = new RateSchedulerEvent();
    if (len > 0) {
        ev->data = new uint8_t[len];
        memcpy(ev->data, data, len);
    } else {
        ev->data = nullptr;
    }
    ev->len = len;
    ev->is_cover = is_cover;
    self->tsfn_.BlockingCall(ev, [](Napi::Env env, Napi::Function jsCb, RateSchedulerEvent* e) {
        jsCb.Call({
            Napi::Buffer<uint8_t>::Copy(env, e->data, e->len),
            Napi::Boolean::New(env, e->is_cover),
        });
        delete[] e->data;
        delete e;
    });
}

Napi::Value RateScheduler::Start(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!scheduler_) {
        Napi::Error::New(env, "scheduler destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback function").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    stopped_ = false;
    tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "rate_scheduler_cb", 0, 1);

    trellis_err_t err = trellis_rate_scheduler_start(
        scheduler_,
        reinterpret_cast<trellis_rate_send_cb>(SendCallback),
        this);
    if (err != TRELLIS_OK) {
        tsfn_.Release();
        tsfn_ = {};
        Napi::Error::New(env, std::string("start failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void RateScheduler::Stop(const Napi::CallbackInfo& info) {
    stopped_ = true;
    if (scheduler_) {
        trellis_rate_scheduler_stop(scheduler_);
    }
    if (tsfn_) {
        tsfn_.Release();
        tsfn_ = {};
    }
}

Napi::Value RateScheduler::Push(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!scheduler_) {
        Napi::Error::New(env, "scheduler destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_err_t err = trellis_rate_scheduler_push(scheduler_, data.Data(), data.Length());
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value RateScheduler::PushBatch(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!scheduler_) {
        Napi::Error::New(env, "scheduler destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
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
            Napi::TypeError::New(env, "expected array of Buffers")
                .ThrowAsJavaScriptException();
            return env.Undefined();
        }
        auto buf = item.As<Napi::Buffer<uint8_t>>();
        bufs[i].data = buf.Data();
        bufs[i].len = buf.Length();
    }

    trellis_err_t err = trellis_rate_scheduler_push_batch(
        scheduler_, bufs.data(), count);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value RateScheduler::GetQueueDepth(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!scheduler_) {
        Napi::Error::New(env, "scheduler destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
        static_cast<double>(trellis_rate_scheduler_queue_depth(scheduler_)));
}

Napi::Value RateScheduler::GetStats(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!scheduler_) {
        Napi::Error::New(env, "scheduler destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_scheduler_stats_t s = trellis_rate_scheduler_stats(scheduler_);
    auto obj = Napi::Object::New(env);
    obj.Set("ticksTotal", Napi::Number::New(env, static_cast<double>(s.ticks_total)));
    obj.Set("ticksCover", Napi::Number::New(env, static_cast<double>(s.ticks_cover)));
    obj.Set("ticksReal", Napi::Number::New(env, static_cast<double>(s.ticks_real)));
    obj.Set("dpPendingDummies", Napi::Number::New(env, static_cast<double>(s.dp_pending_dummies)));
    obj.Set("queueDepth", Napi::Number::New(env, static_cast<double>(s.queue_depth)));
    return obj;
}

void RateScheduler::Destroy(const Napi::CallbackInfo& info) {
    stopped_ = true;
    if (tsfn_) {
        tsfn_.Release();
        tsfn_ = {};
    }
    if (scheduler_) {
        trellis_rate_scheduler_free(scheduler_);
        scheduler_ = nullptr;
    }
    morph_ref_.Reset();
    ratchet_ref_.Reset();
}

}  // namespace trellis

#endif  // !__EMSCRIPTEN__
