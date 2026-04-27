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

#include "metrics.h"
#include "helpers.h"

extern "C" {
#include <uv.h>
}

namespace trellis {

Napi::FunctionReference Metrics::constructor_;

void Metrics::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisMetrics", {
        InstanceMethod<&Metrics::StartHttp>("startHttp"),
        InstanceMethod<&Metrics::StopHttp>("stopHttp"),
        InstanceMethod<&Metrics::Scrape>("scrape"),
        InstanceMethod<&Metrics::IncBytesRelayed>("incBytesRelayed"),
        InstanceMethod<&Metrics::IncBytesSent>("incBytesSent"),
        InstanceMethod<&Metrics::IncBytesReceived>("incBytesReceived"),
        InstanceMethod<&Metrics::IncCoverBytes>("incCoverBytes"),
        InstanceMethod<&Metrics::IncMessagesSent>("incMessagesSent"),
        InstanceMethod<&Metrics::IncMessagesReceived>("incMessagesReceived"),
        InstanceMethod<&Metrics::IncMessagesDropped>("incMessagesDropped"),
        InstanceMethod<&Metrics::IncRelayCircuit>("incRelayCircuit"),
        InstanceMethod<&Metrics::DecRelayCircuit>("decRelayCircuit"),
        InstanceMethod<&Metrics::SetRelayCircuits>("setRelayCircuits"),
        InstanceMethod<&Metrics::IncDhtStore>("incDhtStore"),
        InstanceMethod<&Metrics::IncDhtLookup>("incDhtLookup"),
        InstanceMethod<&Metrics::SetDhtPeers>("setDhtPeers"),
        InstanceMethod<&Metrics::SetPeerConnections>("setPeerConnections"),
        InstanceMethod<&Metrics::IncHandshakeOk>("incHandshakeOk"),
        InstanceMethod<&Metrics::IncHandshakeFail>("incHandshakeFail"),
        InstanceMethod<&Metrics::IncError>("incError"),
        InstanceMethod<&Metrics::IncGreenhouseConn>("incGreenhouseConn"),
        InstanceMethod<&Metrics::IncGardenMessage>("incGardenMessage"),
        InstanceMethod<&Metrics::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisMetrics", func);
}

Metrics::Metrics(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Metrics>(info), metrics_(nullptr) {
    auto env = info.Env();
    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    metrics_ = trellis_metrics_new(loop);
    if (!metrics_) {
        Napi::Error::New(env, "failed to create metrics").ThrowAsJavaScriptException();
    }
}

Metrics::~Metrics() {
    if (metrics_) trellis_metrics_free(metrics_);
}

void Metrics::StartHttp(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (port: number)").ThrowAsJavaScriptException();
        return;
    }
    int port = info[0].As<Napi::Number>().Int32Value();
    trellis_err_t err = trellis_metrics_start_http(metrics_, port);
    ThrowIfError(env, err);
}

void Metrics::StopHttp(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_stop_http(metrics_);
}

Napi::Value Metrics::Scrape(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    constexpr size_t kBufCap = 65536;
    std::vector<char> buf(kBufCap);
    size_t len = trellis_metrics_scrape(metrics_, buf.data(), kBufCap);
    return Napi::String::New(env, buf.data(), len);
}

void Metrics::IncBytesRelayed(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (n: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_inc_bytes_relayed(metrics_,
        static_cast<size_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncBytesSent(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (n: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_inc_bytes_sent(metrics_,
        static_cast<size_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncBytesReceived(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (n: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_inc_bytes_received(metrics_,
        static_cast<size_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncCoverBytes(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (n: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_inc_cover_bytes(metrics_,
        static_cast<size_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncMessagesSent(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_messages_sent(metrics_);
}

void Metrics::IncMessagesReceived(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_messages_received(metrics_);
}

void Metrics::IncMessagesDropped(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_messages_dropped(metrics_);
}

void Metrics::IncRelayCircuit(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_relay_circuit(metrics_);
}

void Metrics::DecRelayCircuit(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_dec_relay_circuit(metrics_);
}

void Metrics::SetRelayCircuits(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (count: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_set_relay_circuits(metrics_,
        static_cast<uint64_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncDhtStore(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_dht_store(metrics_);
}

void Metrics::IncDhtLookup(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_dht_lookup(metrics_);
}

void Metrics::SetDhtPeers(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (count: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_set_dht_peers(metrics_,
        static_cast<uint64_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::SetPeerConnections(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (count: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_set_peer_connections(metrics_,
        static_cast<uint64_t>(info[0].As<Napi::Number>().Int64Value()));
}

void Metrics::IncHandshakeOk(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_handshake_ok(metrics_);
}

void Metrics::IncHandshakeFail(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_handshake_fail(metrics_);
}

void Metrics::IncError(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!metrics_) {
        Napi::Error::New(env, "metrics destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected (err: number)").ThrowAsJavaScriptException();
        return;
    }
    trellis_metrics_inc_error(metrics_,
        static_cast<trellis_err_t>(info[0].As<Napi::Number>().Int32Value()));
}

void Metrics::IncGreenhouseConn(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_greenhouse_conn(metrics_);
}

void Metrics::IncGardenMessage(const Napi::CallbackInfo& info) {
    if (!metrics_) return;
    trellis_metrics_inc_garden_message(metrics_);
}

void Metrics::Destroy(const Napi::CallbackInfo& info) {
    if (metrics_) {
        trellis_metrics_free(metrics_);
        metrics_ = nullptr;
    }
}

}  // namespace trellis
