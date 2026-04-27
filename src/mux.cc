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

#include "mux.h"
#include "helpers.h"

namespace trellis {

// --- MuxStream ---
Napi::FunctionReference MuxStream::constructor_;

void MuxStream::Init(Napi::Env env) {
    auto func = DefineClass(env, "TrellisMuxStream", {
        InstanceMethod<&MuxStream::Send>("send"),
        InstanceMethod<&MuxStream::RecvStart>("recvStart"),
        InstanceMethod<&MuxStream::RecvStop>("recvStop"),
        InstanceMethod<&MuxStream::Pause>("pause"),
        InstanceMethod<&MuxStream::Resume>("resume"),
        InstanceMethod<&MuxStream::Close>("close"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
}

MuxStream::MuxStream(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<MuxStream>(info), stream_(nullptr) {
}

MuxStream::~MuxStream() {
    if (recv_tsfn_) recv_tsfn_.Release();
    if (send_tsfn_) send_tsfn_.Release();
    if (stream_) {
        trellis_mux_stream_close(stream_);
    }
}

struct MuxSendEvent {
    trellis_err_t err;
};

void MuxStream::SendCb(trellis_err_t err, void* ctx) {
    auto* tsfn = static_cast<Napi::ThreadSafeFunction*>(ctx);
    auto* ev = new MuxSendEvent{err};
    tsfn->BlockingCall(ev, [](Napi::Env env, Napi::Function jsCb, MuxSendEvent* e) {
        if (e->err != TRELLIS_OK) {
            jsCb.Call({
                Napi::String::New(env, trellis_err_str(e->err)),
            });
        } else {
            jsCb.Call({ env.Null() });
        }
        delete e;
    });
}

Napi::Value MuxStream::Send(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!stream_) {
        Napi::Error::New(env, "stream closed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (data: Buffer, callback?)").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();

    if (info.Length() >= 2 && info[1].IsFunction()) {
        if (send_tsfn_) send_tsfn_.Release();
        send_tsfn_ = Napi::ThreadSafeFunction::New(
            env, info[1].As<Napi::Function>(), "mux_send_cb", 0, 1);

        trellis_err_t err = trellis_mux_stream_send(
            stream_, data.Data(), data.Length(),
            reinterpret_cast<trellis_conn_send_cb>(SendCb), &send_tsfn_);
        if (err != TRELLIS_OK) {
            send_tsfn_.Release();
            send_tsfn_ = {};
            Napi::Error::New(env, std::string("send failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    } else {
        trellis_err_t err = trellis_mux_stream_send(
            stream_, data.Data(), data.Length(), nullptr, nullptr);
        if (err != TRELLIS_OK) {
            Napi::Error::New(env, std::string("send failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    }
    return env.Undefined();
}

struct MuxRecvEvent {
    uint8_t* data;
    size_t len;
};

void MuxStream::RecvCb(trellis_conn_t* conn, const uint8_t* data, size_t len,
                       trellis_err_t err, void* ctx) {
    (void)conn;
    auto* tsfn = static_cast<Napi::ThreadSafeFunction*>(ctx);
    if (err != TRELLIS_OK) {
        auto* ev = new MuxRecvEvent();
        ev->data = nullptr;
        ev->len = 0;
        tsfn->BlockingCall(ev, [](Napi::Env env, Napi::Function jsCb, MuxRecvEvent* e) {
            jsCb.Call({ env.Null() });
            delete e;
        });
        return;
    }
    auto* ev = new MuxRecvEvent();
    if (len > 0) {
        ev->data = new uint8_t[len];
        memcpy(ev->data, data, len);
    } else {
        ev->data = nullptr;
    }
    ev->len = len;
    tsfn->BlockingCall(ev, [](Napi::Env env, Napi::Function jsCb, MuxRecvEvent* e) {
        jsCb.Call({
            Napi::Buffer<uint8_t>::Copy(env, e->data, e->len),
        });
        delete[] e->data;
        delete e;
    });
}

Napi::Value MuxStream::RecvStart(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!stream_) {
        Napi::Error::New(env, "stream closed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected callback").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (recv_tsfn_) recv_tsfn_.Release();
    recv_tsfn_ = Napi::ThreadSafeFunction::New(
        env, info[0].As<Napi::Function>(), "mux_recv_cb", 0, 1);

    trellis_err_t err = trellis_mux_stream_recv_start(
        stream_,
        RecvCb, &recv_tsfn_);
    if (err != TRELLIS_OK) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
        Napi::Error::New(env, std::string("recvStart failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void MuxStream::RecvStop(const Napi::CallbackInfo& info) {
    if (stream_) {
        trellis_mux_stream_recv_stop(stream_);
    }
    if (recv_tsfn_) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
    }
}

Napi::Value MuxStream::Pause(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!stream_) {
        Napi::Error::New(env, "stream closed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_mux_stream_pause(stream_);
    ThrowIfError(env, err);
    return env.Undefined();
}

Napi::Value MuxStream::Resume(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!stream_) {
        Napi::Error::New(env, "stream closed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_err_t err = trellis_mux_stream_resume(stream_);
    ThrowIfError(env, err);
    return env.Undefined();
}

void MuxStream::Close(const Napi::CallbackInfo& info) {
    if (recv_tsfn_) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
    }
    if (send_tsfn_) {
        send_tsfn_.Release();
        send_tsfn_ = {};
    }
    if (stream_) {
        trellis_mux_stream_close(stream_);
        stream_ = nullptr;
    }
}

// --- Mux ---
Napi::FunctionReference Mux::constructor_;

void Mux::Init(Napi::Env env, Napi::Object exports) {
    MuxStream::Init(env);

    auto func = DefineClass(env, "TrellisMux", {
        InstanceMethod<&Mux::Open>("open"),
        InstanceMethod<&Mux::SetEncryptKey>("setEncryptKey"),
        InstanceMethod<&Mux::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisMux", func);
    exports.Set("TrellisMuxStream", MuxStream::constructor_.Value());
}

Mux::Mux(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Mux>(info), mux_(nullptr) {
    auto env = info.Env();

    if (info.Length() < 1 || !info[0].IsExternal()) {
        Napi::TypeError::New(env, "expected (connHandle, key?)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto* conn = info[0].As<Napi::External<trellis_conn_t>>().Data();
    if (!conn) {
        Napi::TypeError::New(env, "invalid connection handle").ThrowAsJavaScriptException();
        return;
    }

    const uint8_t* key_data = nullptr;
    size_t key_len = 0;
    if (info.Length() >= 2 && info[1].IsBuffer()) {
        auto key = info[1].As<Napi::Buffer<uint8_t>>();
        key_data = key.Data();
        key_len = key.Length();
    }

    mux_ = trellis_mux_new(conn, key_data, key_len);
    if (!mux_) {
        Napi::Error::New(env, "failed to create mux").ThrowAsJavaScriptException();
    }
}

Mux::~Mux() {
    if (mux_) {
        trellis_mux_free(mux_);
    }
}

Napi::Value Mux::Open(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!mux_) {
        Napi::Error::New(env, "mux destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected streamId: number").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uint16_t stream_id = static_cast<uint16_t>(info[0].As<Napi::Number>().Uint32Value());
    trellis_mux_stream_t* raw_stream = trellis_mux_open(mux_, stream_id);
    if (!raw_stream) {
        Napi::Error::New(env, "failed to open stream").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto streamObj = MuxStream::constructor_.New({});
    auto* wrapper = Napi::ObjectWrap<MuxStream>::Unwrap(streamObj);
    if (!wrapper) {
        trellis_mux_stream_close(raw_stream);
        Napi::Error::New(env, "internal error: failed to unwrap stream").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    wrapper->SetStream(raw_stream);
    return streamObj;
}

Napi::Value Mux::SetEncryptKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!mux_) {
        Napi::Error::New(env, "mux destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_mux_set_encrypt_key(mux_, key.Data(), key.Length());
    return env.Undefined();
}

void Mux::Destroy(const Napi::CallbackInfo& info) {
    if (mux_) {
        trellis_mux_free(mux_);
        mux_ = nullptr;
    }
    conn_ref_.Reset();
}

}  // namespace trellis
