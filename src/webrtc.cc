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

#include "webrtc.h"
#include "helpers.h"
#include <cstring>

namespace trellis {

Napi::FunctionReference WebRTCSession::constructor_;

struct SdpCallbackData { char* sdp; };
struct IceCallbackData { char* candidate; char* sdp_mid; int sdp_mline_index; };

static void OfferBridge(const char* sdp, void* ctx) {
    auto* tsfn = static_cast<Napi::ThreadSafeFunction*>(ctx);
    char* copy = strdup(sdp ? sdp : "");
    tsfn->NonBlockingCall(new SdpCallbackData{copy},
        [](Napi::Env env, Napi::Function fn, SdpCallbackData* data) {
            fn.Call({Napi::String::New(env, data->sdp)});
            free(data->sdp);
            delete data;
        });
}

static void IceBridge(const char* candidate, const char* sdp_mid,
                      int sdp_mline_index, void* ctx) {
    auto* tsfn = static_cast<Napi::ThreadSafeFunction*>(ctx);
    auto* data = new IceCallbackData{
        strdup(candidate ? candidate : ""),
        strdup(sdp_mid ? sdp_mid : ""),
        sdp_mline_index
    };
    tsfn->NonBlockingCall(data,
        [](Napi::Env env, Napi::Function fn, IceCallbackData* data) {
            fn.Call({
                Napi::String::New(env, data->candidate),
                Napi::String::New(env, data->sdp_mid),
                Napi::Number::New(env, data->sdp_mline_index)
            });
            free(data->candidate);
            free(data->sdp_mid);
            delete data;
        });
}

static void HangupBridge(void* ctx) {
    auto* tsfn = static_cast<Napi::ThreadSafeFunction*>(ctx);
    tsfn->NonBlockingCall(static_cast<void*>(nullptr),
        [](Napi::Env env, Napi::Function fn, void*) {
            fn.Call({});
        });
}

static Napi::Buffer<uint8_t> SerializeMessage(Napi::Env env,
                                               const trellis_message_t* msg) {
    trellis_buf_t buf = {0};
    trellis_err_t err = trellis_message_serialize(msg, &buf);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return Napi::Buffer<uint8_t>::New(env, 0);
    }
    if (!buf.data || buf.len == 0) {
        free(buf.data);
        return Napi::Buffer<uint8_t>::New(env, 0);
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, buf.data, buf.len);
    free(buf.data);
    return result;
}

void WebRTCSession::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisWebRTCSession", {
        InstanceMethod<&WebRTCSession::OnOffer>("onOffer"),
        InstanceMethod<&WebRTCSession::OnAnswer>("onAnswer"),
        InstanceMethod<&WebRTCSession::OnIce>("onIce"),
        InstanceMethod<&WebRTCSession::OnHangup>("onHangup"),
        InstanceMethod<&WebRTCSession::Dispatch>("dispatch"),
        InstanceMethod<&WebRTCSession::Destroy>("destroy"),
        StaticMethod<&WebRTCSession::BuildOffer>("buildOffer"),
        StaticMethod<&WebRTCSession::BuildAnswer>("buildAnswer"),
        StaticMethod<&WebRTCSession::BuildIce>("buildIce"),
        StaticMethod<&WebRTCSession::BuildHangup>("buildHangup"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisWebRTCSession", func);
}

WebRTCSession::WebRTCSession(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<WebRTCSession>(info), session_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBoolean()) {
        Napi::TypeError::New(env,
            "expected (remoteFp: string, isOfferer: boolean)")
            .ThrowAsJavaScriptException();
        return;
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint")
            .ThrowAsJavaScriptException();
        return;
    }
    bool offerer = info[1].As<Napi::Boolean>().Value();
    session_ = trellis_webrtc_session_new(&fp, offerer);
    if (!session_) {
        Napi::Error::New(env, "WebRTC session creation failed")
            .ThrowAsJavaScriptException();
    }
}

WebRTCSession::~WebRTCSession() {
    if (offer_tsfn_) offer_tsfn_.Release();
    if (answer_tsfn_) answer_tsfn_.Release();
    if (ice_tsfn_) ice_tsfn_.Release();
    if (hangup_tsfn_) hangup_tsfn_.Release();
    if (session_) {
        trellis_webrtc_session_free(session_);
        session_ = nullptr;
    }
}

Napi::Value WebRTCSession::OnOffer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!session_ || info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback function")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    offer_tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "webrtc_offer", 0, 1);
    trellis_webrtc_session_on_offer(session_, OfferBridge, &offer_tsfn_);
    return env.Undefined();
}

Napi::Value WebRTCSession::OnAnswer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!session_ || info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback function")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    answer_tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "webrtc_answer", 0, 1);
    trellis_webrtc_session_on_answer(session_, OfferBridge, &answer_tsfn_);
    return env.Undefined();
}

Napi::Value WebRTCSession::OnIce(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!session_ || info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback function")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    ice_tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "webrtc_ice", 0, 1);
    trellis_webrtc_session_on_ice(session_, IceBridge, &ice_tsfn_);
    return env.Undefined();
}

Napi::Value WebRTCSession::OnHangup(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!session_ || info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback function")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    hangup_tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "webrtc_hangup", 0, 1);
    trellis_webrtc_session_on_hangup(session_, HangupBridge, &hangup_tsfn_);
    return env.Undefined();
}

Napi::Value WebRTCSession::Dispatch(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!session_) {
        Napi::Error::New(env, "session destroyed")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected serialized message Buffer")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_message_t msg;
    trellis_err_t err = trellis_message_deserialize(buf.Data(), buf.Length(),
                                                     &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    err = trellis_webrtc_session_dispatch(session_, &msg);
    trellis_message_free(&msg);
    ThrowIfError(env, err);
    return env.Undefined();
}

void WebRTCSession::Destroy(const Napi::CallbackInfo&) {
    if (session_) {
        trellis_webrtc_session_free(session_);
        session_ = nullptr;
    }
}

Napi::Value WebRTCSession::BuildOffer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 5 || !info[0].IsString() || !info[1].IsString() ||
        !info[2].IsString() || !info[3].IsNumber() || !info[4].IsBoolean()) {
        Napi::TypeError::New(env,
            "expected (srcFp, dstFp, sdp, mediaTypes, morphBypass)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t src, dst;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), src) ||
        !HexToFingerprint(info[1].As<Napi::String>().Utf8Value(), dst)) {
        Napi::TypeError::New(env, "invalid fingerprint")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto sdp = info[2].As<Napi::String>().Utf8Value();
    auto mediaTypes = static_cast<trellis_webrtc_media_type_t>(
        info[3].As<Napi::Number>().Int32Value());
    bool morphBypass = info[4].As<Napi::Boolean>().Value();

    trellis_message_t msg;
    trellis_err_t err = trellis_webrtc_build_offer(
        &src, &dst, sdp.c_str(), mediaTypes, morphBypass, &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("buildOffer failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = SerializeMessage(env, &msg);
    trellis_message_free(&msg);
    return result;
}

Napi::Value WebRTCSession::BuildAnswer(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsString() ||
        !info[2].IsString()) {
        Napi::TypeError::New(env, "expected (srcFp, dstFp, sdp)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t src, dst;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), src) ||
        !HexToFingerprint(info[1].As<Napi::String>().Utf8Value(), dst)) {
        Napi::TypeError::New(env, "invalid fingerprint")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto sdp = info[2].As<Napi::String>().Utf8Value();

    trellis_message_t msg;
    trellis_err_t err = trellis_webrtc_build_answer(
        &src, &dst, sdp.c_str(), &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("buildAnswer failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = SerializeMessage(env, &msg);
    trellis_message_free(&msg);
    return result;
}

Napi::Value WebRTCSession::BuildIce(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 5 || !info[0].IsString() || !info[1].IsString() ||
        !info[2].IsString() || !info[3].IsString() || !info[4].IsNumber()) {
        Napi::TypeError::New(env,
            "expected (srcFp, dstFp, candidate, sdpMid, sdpMlineIndex)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t src, dst;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), src) ||
        !HexToFingerprint(info[1].As<Napi::String>().Utf8Value(), dst)) {
        Napi::TypeError::New(env, "invalid fingerprint")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto candidate = info[2].As<Napi::String>().Utf8Value();
    auto sdpMid = info[3].As<Napi::String>().Utf8Value();
    int sdpMlineIndex = info[4].As<Napi::Number>().Int32Value();

    trellis_message_t msg;
    trellis_err_t err = trellis_webrtc_build_ice(
        &src, &dst, candidate.c_str(), sdpMid.c_str(), sdpMlineIndex, &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("buildIce failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = SerializeMessage(env, &msg);
    trellis_message_free(&msg);
    return result;
}

Napi::Value WebRTCSession::BuildHangup(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (srcFp, dstFp)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t src, dst;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), src) ||
        !HexToFingerprint(info[1].As<Napi::String>().Utf8Value(), dst)) {
        Napi::TypeError::New(env, "invalid fingerprint")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_message_t msg;
    trellis_err_t err = trellis_webrtc_build_hangup(&src, &dst, &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env,
            std::string("buildHangup failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto result = SerializeMessage(env, &msg);
    trellis_message_free(&msg);
    return result;
}

}
