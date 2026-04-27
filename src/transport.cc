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

#include "transport.h"
#include "morph.h"
#include "helpers.h"
#include <cstring>
#include <string>
#include <vector>

extern "C" {
#include <trellis/transport.h>
}

namespace trellis {

// --- TrellisConnection ---
Napi::FunctionReference TrellisConnection::constructor_;

void TrellisConnection::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisConnection", {
        InstanceMethod<&TrellisConnection::Send>("send"),
        InstanceMethod<&TrellisConnection::RecvStart>("recvStart"),
        InstanceMethod<&TrellisConnection::RecvStop>("recvStop"),
        InstanceMethod<&TrellisConnection::Close>("close"),
        InstanceAccessor<&TrellisConnection::GetRemoteAddr>("remoteAddr"),
        InstanceAccessor<&TrellisConnection::GetLocalAddr>("localAddr"),
        InstanceAccessor<&TrellisConnection::GetTransport>("transport"),
        InstanceMethod<&TrellisConnection::SetFrameTag>("setFrameTag"),
        InstanceMethod<&TrellisConnection::DeriveFrameTag>("deriveFrameTag"),
        InstanceMethod<&TrellisConnection::SetWireMorph>("setWireMorph"),
        InstanceMethod<&TrellisConnection::SetWireCamo>("setWireCamo"),
        InstanceMethod<&TrellisConnection::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisConnection", func);
}

Napi::Object TrellisConnection::NewInstance(Napi::Env env, trellis_conn_t *conn) {
    auto obj = constructor_.New({Napi::External<trellis_conn_t>::New(env, conn)});
    return obj;
}

TrellisConnection::TrellisConnection(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<TrellisConnection>(info), conn_(nullptr), owned_(true) {
    if (info.Length() >= 1 && info[0].IsExternal()) {
        conn_ = info[0].As<Napi::External<trellis_conn_t>>().Data();
    }
}

TrellisConnection::~TrellisConnection() {
    destroyed_ = true;
    if (recv_tsfn_) {
        recv_tsfn_.Release();
    }
    if (conn_ && owned_) {
        trellis_conn_close(conn_, nullptr, nullptr);
        conn_ = nullptr;
    }
}

Napi::Value TrellisConnection::Send(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (data: Buffer, callback?)").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto buf = info[0].As<Napi::Buffer<uint8_t>>();

    if (info.Length() >= 2 && info[1].IsFunction()) {
        auto callback = info[1].As<Napi::Function>();
        auto tsfn = Napi::ThreadSafeFunction::New(env, callback, "ConnSend", 0, 1);

        struct SendCtx {
            Napi::ThreadSafeFunction tsfn;
        };
        auto* ctx = new SendCtx{std::move(tsfn)};

        trellis_err_t err = trellis_conn_send(conn_, buf.Data(), buf.Length(),
            [](trellis_err_t err, void* raw) {
                auto* c = static_cast<SendCtx*>(raw);
                auto* errCopy = new trellis_err_t(err);
                c->tsfn.NonBlockingCall(errCopy,
                    [](Napi::Env env, Napi::Function jsCallback, trellis_err_t* e) {
                        if (*e != TRELLIS_OK) {
                            jsCallback.Call({Napi::Error::New(env,
                                trellis_err_str(*e)).Value()});
                        } else {
                            jsCallback.Call({env.Null()});
                        }
                        delete e;
                    });
                c->tsfn.Release();
                delete c;
            }, ctx);

        if (err != TRELLIS_OK) {
            ctx->tsfn.Release();
            delete ctx;
            Napi::Error::New(env, std::string("send failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    } else {
        trellis_err_t err = trellis_conn_send(conn_, buf.Data(), buf.Length(), nullptr, nullptr);
        if (err != TRELLIS_OK) {
            Napi::Error::New(env, std::string("send failed: ") + trellis_err_str(err))
                .ThrowAsJavaScriptException();
        }
    }
    return env.Undefined();
}

struct RecvPayload {
    std::vector<uint8_t> data;
    trellis_err_t err;
};

Napi::Value TrellisConnection::RecvStart(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsFunction()) {
        Napi::TypeError::New(env, "expected (callback: Function)").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (recv_tsfn_) {
        recv_tsfn_.Release();
    }

    auto callback = info[0].As<Napi::Function>();
    recv_tsfn_ = Napi::ThreadSafeFunction::New(env, callback, "ConnRecv", 0, 1);

    trellis_err_t err = trellis_conn_recv_start(conn_,
        [](trellis_conn_t* /*conn*/, const uint8_t* data, size_t len,
           trellis_err_t err, void* ctx) {
            auto* self = static_cast<TrellisConnection*>(ctx);
            if (self->destroyed_) return;
            auto* payload = new RecvPayload();
            payload->err = err;
            if (data && len > 0) {
                payload->data.assign(data, data + len);
            }
            self->recv_tsfn_.NonBlockingCall(payload,
                [](Napi::Env env, Napi::Function jsCallback, RecvPayload* p) {
                    if (p->err != TRELLIS_OK) {
                        jsCallback.Call({
                            env.Null(),
                            Napi::Error::New(env, trellis_err_str(p->err)).Value()
                        });
                    } else {
                        jsCallback.Call({
                            Napi::Buffer<uint8_t>::Copy(env, p->data.data(), p->data.size()),
                            env.Null()
                        });
                    }
                    delete p;
                });
        }, this);

    if (err != TRELLIS_OK) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
        Napi::Error::New(env, std::string("recvStart failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void TrellisConnection::RecvStop(const Napi::CallbackInfo& info) {
    if (!conn_) return;
    trellis_conn_recv_stop(conn_);
    if (recv_tsfn_) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
    }
}

Napi::Value TrellisConnection::Close(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) return env.Undefined();

    if (recv_tsfn_) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
    }

    if (info.Length() >= 1 && info[0].IsFunction()) {
        auto callback = info[0].As<Napi::Function>();
        auto tsfn = Napi::ThreadSafeFunction::New(env, callback, "ConnClose", 0, 1);

        struct CloseCtx {
            Napi::ThreadSafeFunction tsfn;
        };
        auto* ctx = new CloseCtx{std::move(tsfn)};

        trellis_conn_close(conn_,
            [](trellis_conn_t* /*conn*/, void* raw) {
                auto* c = static_cast<CloseCtx*>(raw);
                c->tsfn.NonBlockingCall(
                    [](Napi::Env env, Napi::Function jsCallback) {
                        jsCallback.Call({});
                    });
                c->tsfn.Release();
                delete c;
            }, ctx);
    } else {
        trellis_conn_close(conn_, nullptr, nullptr);
    }

    owned_ = false;
    conn_ = nullptr;
    return env.Undefined();
}

Napi::Value TrellisConnection::GetRemoteAddr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) return env.Null();
    const char* addr = trellis_conn_remote_addr(conn_);
    return addr ? Napi::String::New(env, addr) : env.Null();
}

Napi::Value TrellisConnection::GetLocalAddr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) return env.Null();
    const char* addr = trellis_conn_local_addr(conn_);
    return addr ? Napi::String::New(env, addr) : env.Null();
}

Napi::Value TrellisConnection::GetTransport(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) return env.Null();
    const char* proto = trellis_conn_transport(conn_);
    return proto ? Napi::String::New(env, proto) : env.Null();
}

void TrellisConnection::SetFrameTag(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (tag: Buffer)").ThrowAsJavaScriptException();
        return;
    }
    auto tag = info[0].As<Napi::Buffer<uint8_t>>();
    if (tag.Length() < TRELLIS_FRAME_TAG_LEN) {
        Napi::TypeError::New(env, "tag must be at least 4 bytes").ThrowAsJavaScriptException();
        return;
    }
    trellis_conn_set_frame_tag(conn_, tag.Data());
}

void TrellisConnection::DeriveFrameTag(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected (sessionKey: Buffer)").ThrowAsJavaScriptException();
        return;
    }
    auto key = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_conn_derive_frame_tag(conn_, key.Data(), key.Length());
}

void TrellisConnection::SetWireMorph(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected MorphEngine instance").ThrowAsJavaScriptException();
        return;
    }
    auto* morph = Napi::ObjectWrap<MorphEngine>::Unwrap(info[0].As<Napi::Object>());
    if (!morph || !morph->Raw()) {
        Napi::Error::New(env, "invalid or uninitialized MorphEngine instance").ThrowAsJavaScriptException();
        return;
    }
    trellis_conn_set_wire_morph(conn_, morph->Raw());
}

void TrellisConnection::SetWireCamo(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!conn_) {
        Napi::Error::New(env, "connection destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsExternal()) {
        Napi::TypeError::New(env, "expected camouflage handle").ThrowAsJavaScriptException();
        return;
    }
    auto* camo = info[0].As<Napi::External<trellis_camouflage_t>>().Data();
    trellis_conn_set_wire_camo(conn_, camo);
}

void TrellisConnection::Destroy(const Napi::CallbackInfo& info) {
    destroyed_ = true;
    if (recv_tsfn_) {
        recv_tsfn_.Release();
        recv_tsfn_ = {};
    }
    if (conn_ && owned_) {
        trellis_conn_close(conn_, nullptr, nullptr);
    }
    conn_ = nullptr;
    owned_ = false;
}

// --- TrellisTransport ---
Napi::FunctionReference TrellisTransport::constructor_;

void TrellisTransport::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisTransport", {
        StaticMethod<&TrellisTransport::TcpNew>("tcpNew"),
        StaticMethod<&TrellisTransport::UdpNew>("udpNew"),
        StaticMethod<&TrellisTransport::WsNew>("wsNew"),
        StaticMethod<&TrellisTransport::PtNew>("ptNew"),
        StaticMethod<&TrellisTransport::TlsNew>("tlsNew"),
        StaticMethod<&TrellisTransport::QuicNew>("quicNew"),
        StaticMethod<&TrellisTransport::WebrtcStegoNew>("webrtcStegoNew"),
        StaticMethod<&TrellisTransport::LoraNew>("loraNew"),
        StaticMethod<&TrellisTransport::BleNew>("bleNew"),
        InstanceMethod<&TrellisTransport::Connect>("connect"),
        InstanceMethod<&TrellisTransport::Listen>("listen"),
        InstanceMethod<&TrellisTransport::Stop>("stop"),
        InstanceAccessor<&TrellisTransport::GetProtocol>("protocol"),
        InstanceAccessor<&TrellisTransport::GetBoundPort>("boundPort"),
        InstanceMethod<&TrellisTransport::Destroy>("destroy"),
    });
    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisTransport", func);
}

TrellisTransport::TrellisTransport(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<TrellisTransport>(info), transport_(nullptr) {
    if (info.Length() >= 1 && info[0].IsExternal()) {
        transport_ = info[0].As<Napi::External<trellis_transport_t>>().Data();
    }
}

TrellisTransport::~TrellisTransport() {
    destroyed_ = true;
    if (accept_tsfn_) {
        accept_tsfn_.Release();
    }
    if (transport_) {
        trellis_transport_free(transport_);
    }
}

static uv_loop_t* GetUvLoop(Napi::Env env) {
    uv_loop_t* loop = nullptr;
    napi_get_uv_event_loop(env, &loop);
    return loop;
}

Napi::Value TrellisTransport::TcpNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_transport_t* t = trellis_transport_tcp_new(loop);
    if (!t) {
        Napi::Error::New(env, "failed to create TCP transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::UdpNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_transport_t* t = trellis_transport_udp_new(loop);
    if (!t) {
        Napi::Error::New(env, "failed to create UDP transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::WsNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_transport_t* t = trellis_transport_ws_new(loop);
    if (!t) {
        Napi::Error::New(env, "failed to create WebSocket transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::PtNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsString() || !info[2].IsString()) {
        Napi::TypeError::New(env, "expected (binary: string, name: string, args: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto binary = info[0].As<Napi::String>().Utf8Value();
    auto name = info[1].As<Napi::String>().Utf8Value();
    auto args = info[2].As<Napi::String>().Utf8Value();

    trellis_transport_t* t = trellis_transport_pt_new(loop,
        binary.c_str(), name.c_str(), args.c_str());
    if (!t) {
        Napi::Error::New(env, "failed to create PT transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::TlsNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_tls_config_t cfg{};
    cfg.verify_peer = true;

    std::string sni, cert_pem, key_pem, ca_pem, front_host, relay_target;
    std::string ech_public_name, ech_inner_sni;
    std::vector<std::string> sni_pool_strs;
    std::vector<const char*> sni_pool_ptrs;

    if (info.Length() >= 1 && info[0].IsObject()) {
        auto obj = info[0].As<Napi::Object>();

        if (obj.Has("sni") && obj.Get("sni").IsString()) {
            sni = obj.Get("sni").As<Napi::String>().Utf8Value();
            cfg.sni = sni.c_str();
        }
        if (obj.Has("certPem") && obj.Get("certPem").IsString()) {
            cert_pem = obj.Get("certPem").As<Napi::String>().Utf8Value();
            cfg.cert_pem = cert_pem.c_str();
        }
        if (obj.Has("keyPem") && obj.Get("keyPem").IsString()) {
            key_pem = obj.Get("keyPem").As<Napi::String>().Utf8Value();
            cfg.key_pem = key_pem.c_str();
        }
        if (obj.Has("caPem") && obj.Get("caPem").IsString()) {
            ca_pem = obj.Get("caPem").As<Napi::String>().Utf8Value();
            cfg.ca_pem = ca_pem.c_str();
        }
        if (obj.Has("sniPool") && obj.Get("sniPool").IsArray()) {
            auto arr = obj.Get("sniPool").As<Napi::Array>();
            for (uint32_t i = 0; i < arr.Length(); i++) {
                sni_pool_strs.push_back(arr.Get(i).As<Napi::String>().Utf8Value());
            }
            for (auto& s : sni_pool_strs) sni_pool_ptrs.push_back(s.c_str());
            cfg.sni_pool = sni_pool_ptrs.data();
            cfg.sni_pool_count = sni_pool_ptrs.size();
        }
        if (obj.Has("frontHost") && obj.Get("frontHost").IsString()) {
            front_host = obj.Get("frontHost").As<Napi::String>().Utf8Value();
            cfg.front_host = front_host.c_str();
        }
        if (obj.Has("relayTarget") && obj.Get("relayTarget").IsString()) {
            relay_target = obj.Get("relayTarget").As<Napi::String>().Utf8Value();
            cfg.relay_target = relay_target.c_str();
        }
        if (obj.Has("verifyPeer") && obj.Get("verifyPeer").IsBoolean()) {
            cfg.verify_peer = obj.Get("verifyPeer").As<Napi::Boolean>().Value();
        }
        if (obj.Has("echPublicName") && obj.Get("echPublicName").IsString()) {
            ech_public_name = obj.Get("echPublicName").As<Napi::String>().Utf8Value();
            cfg.ech_public_name = ech_public_name.c_str();
        }
        if (obj.Has("echInnerSni") && obj.Get("echInnerSni").IsString()) {
            ech_inner_sni = obj.Get("echInnerSni").As<Napi::String>().Utf8Value();
            cfg.ech_inner_sni = ech_inner_sni.c_str();
        }
        if (obj.Has("echConfigList") && obj.Get("echConfigList").IsBuffer()) {
            auto buf = obj.Get("echConfigList").As<Napi::Buffer<uint8_t>>();
            cfg.ech_config_list = buf.Data();
            cfg.ech_config_list_len = buf.Length();
        }
    }

    trellis_transport_t* t = trellis_transport_tls_new(loop, &cfg);
    if (!t) {
        Napi::Error::New(env, "failed to create TLS transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::QuicNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_quic_config_t cfg{};
    cfg.verify_peer = true;

    std::string sni, ca_pem, cert_pem, key_pem, session_cache_path, masque_proxy_addr;

    if (info.Length() >= 1 && info[0].IsObject()) {
        auto obj = info[0].As<Napi::Object>();

        if (obj.Has("sni") && obj.Get("sni").IsString()) {
            sni = obj.Get("sni").As<Napi::String>().Utf8Value();
            cfg.sni = sni.c_str();
        }
        if (obj.Has("caPem") && obj.Get("caPem").IsString()) {
            ca_pem = obj.Get("caPem").As<Napi::String>().Utf8Value();
            cfg.ca_pem = ca_pem.c_str();
        }
        if (obj.Has("certPem") && obj.Get("certPem").IsString()) {
            cert_pem = obj.Get("certPem").As<Napi::String>().Utf8Value();
            cfg.cert_pem = cert_pem.c_str();
        }
        if (obj.Has("keyPem") && obj.Get("keyPem").IsString()) {
            key_pem = obj.Get("keyPem").As<Napi::String>().Utf8Value();
            cfg.key_pem = key_pem.c_str();
        }
        if (obj.Has("zeroRtt") && obj.Get("zeroRtt").IsBoolean()) {
            cfg.zero_rtt = obj.Get("zeroRtt").As<Napi::Boolean>().Value();
        }
        if (obj.Has("sessionCachePath") && obj.Get("sessionCachePath").IsString()) {
            session_cache_path = obj.Get("sessionCachePath").As<Napi::String>().Utf8Value();
            cfg.session_cache_path = session_cache_path.c_str();
        }
        if (obj.Has("masqueProxyAddr") && obj.Get("masqueProxyAddr").IsString()) {
            masque_proxy_addr = obj.Get("masqueProxyAddr").As<Napi::String>().Utf8Value();
            cfg.masque_proxy_addr = masque_proxy_addr.c_str();
        }
        if (obj.Has("verifyPeer") && obj.Get("verifyPeer").IsBoolean()) {
            cfg.verify_peer = obj.Get("verifyPeer").As<Napi::Boolean>().Value();
        }
    }

    trellis_transport_t* t = trellis_transport_quic_new(loop, &cfg);
    if (!t) {
        Napi::Error::New(env, "failed to create QUIC transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::WebrtcStegoNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_webrtc_stego_config_t cfg{};

    std::string signaling_url, display_name, dtls_cert_pem, dtls_key_pem;

    if (info.Length() >= 1 && info[0].IsObject()) {
        auto obj = info[0].As<Napi::Object>();

        if (obj.Has("signalingUrl") && obj.Get("signalingUrl").IsString()) {
            signaling_url = obj.Get("signalingUrl").As<Napi::String>().Utf8Value();
            cfg.signaling_url = signaling_url.c_str();
        }
        if (obj.Has("displayName") && obj.Get("displayName").IsString()) {
            display_name = obj.Get("displayName").As<Napi::String>().Utf8Value();
            cfg.display_name = display_name.c_str();
        }
        if (obj.Has("lsbDepth") && obj.Get("lsbDepth").IsNumber()) {
            cfg.lsb_depth = obj.Get("lsbDepth").As<Napi::Number>().Int32Value();
        }
        if (obj.Has("coverBitrateKbps") && obj.Get("coverBitrateKbps").IsNumber()) {
            cfg.cover_bitrate_kbps = obj.Get("coverBitrateKbps").As<Napi::Number>().Int32Value();
        }
        if (obj.Has("fecRedundancyPct") && obj.Get("fecRedundancyPct").IsNumber()) {
            cfg.fec_redundancy_pct = obj.Get("fecRedundancyPct").As<Napi::Number>().Int32Value();
        }
        if (obj.Has("dtlsCertPem") && obj.Get("dtlsCertPem").IsString()) {
            dtls_cert_pem = obj.Get("dtlsCertPem").As<Napi::String>().Utf8Value();
            cfg.dtls_cert_pem = dtls_cert_pem.c_str();
        }
        if (obj.Has("dtlsKeyPem") && obj.Get("dtlsKeyPem").IsString()) {
            dtls_key_pem = obj.Get("dtlsKeyPem").As<Napi::String>().Utf8Value();
            cfg.dtls_key_pem = dtls_key_pem.c_str();
        }
    }

    trellis_transport_t* t = trellis_transport_webrtc_stego_new(loop, &cfg);
    if (!t) {
        Napi::Error::New(env, "failed to create WebRTC stego transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

static void ParseDtnConfig(Napi::Object& obj, trellis_dtn_config_t& dtn,
                           std::string& dtn_store_path) {
    if (!obj.Has("dtn") || !obj.Get("dtn").IsObject()) return;
    auto d = obj.Get("dtn").As<Napi::Object>();

    if (d.Has("dtnStorePath") && d.Get("dtnStorePath").IsString()) {
        dtn_store_path = d.Get("dtnStorePath").As<Napi::String>().Utf8Value();
        dtn.dtn_store_path = dtn_store_path.c_str();
    }
    if (d.Has("bundleTtlS") && d.Get("bundleTtlS").IsNumber()) {
        dtn.bundle_ttl_s = d.Get("bundleTtlS").As<Napi::Number>().Uint32Value();
    }
    if (d.Has("maxStoreBytes") && d.Get("maxStoreBytes").IsNumber()) {
        dtn.max_store_bytes = static_cast<uint64_t>(
            d.Get("maxStoreBytes").As<Napi::Number>().Int64Value());
    }
    if (d.Has("maxBundles") && d.Get("maxBundles").IsNumber()) {
        dtn.max_bundles = static_cast<size_t>(
            d.Get("maxBundles").As<Napi::Number>().Int64Value());
    }
}

Napi::Value TrellisTransport::LoraNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_lora_config_t cfg{};

    std::string dtn_store_path, serial_port;

    if (info.Length() >= 1 && info[0].IsObject()) {
        auto obj = info[0].As<Napi::Object>();

        ParseDtnConfig(obj, cfg.dtn, dtn_store_path);

        if (obj.Has("serialPort") && obj.Get("serialPort").IsString()) {
            serial_port = obj.Get("serialPort").As<Napi::String>().Utf8Value();
            cfg.serial_port = serial_port.c_str();
        }
        if (obj.Has("baudRate") && obj.Get("baudRate").IsNumber()) {
            cfg.baud_rate = obj.Get("baudRate").As<Napi::Number>().Uint32Value();
        }
        if (obj.Has("frequencyHz") && obj.Get("frequencyHz").IsNumber()) {
            cfg.frequency_hz = obj.Get("frequencyHz").As<Napi::Number>().Uint32Value();
        }
        if (obj.Has("spreadingFactor") && obj.Get("spreadingFactor").IsNumber()) {
            cfg.spreading_factor = static_cast<uint8_t>(
                obj.Get("spreadingFactor").As<Napi::Number>().Uint32Value());
        }
        if (obj.Has("bandwidthKhz") && obj.Get("bandwidthKhz").IsNumber()) {
            cfg.bandwidth_khz = static_cast<uint8_t>(
                obj.Get("bandwidthKhz").As<Napi::Number>().Uint32Value());
        }
        if (obj.Has("codingRate") && obj.Get("codingRate").IsNumber()) {
            cfg.coding_rate = static_cast<uint8_t>(
                obj.Get("codingRate").As<Napi::Number>().Uint32Value());
        }
        if (obj.Has("txPowerDbm") && obj.Get("txPowerDbm").IsNumber()) {
            cfg.tx_power_dbm = static_cast<int8_t>(
                obj.Get("txPowerDbm").As<Napi::Number>().Int32Value());
        }
        if (obj.Has("meshtasticCompat") && obj.Get("meshtasticCompat").IsBoolean()) {
            cfg.meshtastic_compat = obj.Get("meshtasticCompat").As<Napi::Boolean>().Value();
        }
    }

    trellis_transport_t* t = trellis_transport_lora_new(loop, &cfg);
    if (!t) {
        Napi::Error::New(env, "failed to create LoRa transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

Napi::Value TrellisTransport::BleNew(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uv_loop_t* loop = GetUvLoop(env);
    if (!loop) {
        Napi::Error::New(env, "failed to get uv loop").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_ble_config_t cfg{};

    std::string dtn_store_path, hci_device, service_uuid;

    if (info.Length() >= 1 && info[0].IsObject()) {
        auto obj = info[0].As<Napi::Object>();

        ParseDtnConfig(obj, cfg.dtn, dtn_store_path);

        if (obj.Has("hciDevice") && obj.Get("hciDevice").IsString()) {
            hci_device = obj.Get("hciDevice").As<Napi::String>().Utf8Value();
            cfg.hci_device = hci_device.c_str();
        }
        if (obj.Has("serviceUuid") && obj.Get("serviceUuid").IsString()) {
            service_uuid = obj.Get("serviceUuid").As<Napi::String>().Utf8Value();
            cfg.service_uuid = service_uuid.c_str();
        }
        if (obj.Has("mtu") && obj.Get("mtu").IsNumber()) {
            cfg.mtu = static_cast<uint16_t>(
                obj.Get("mtu").As<Napi::Number>().Uint32Value());
        }
        if (obj.Has("meshRelay") && obj.Get("meshRelay").IsBoolean()) {
            cfg.mesh_relay = obj.Get("meshRelay").As<Napi::Boolean>().Value();
        }
    }

    trellis_transport_t* t = trellis_transport_ble_new(loop, &cfg);
    if (!t) {
        Napi::Error::New(env, "failed to create BLE transport").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return constructor_.New({Napi::External<trellis_transport_t>::New(env, t)});
}

struct ConnectPayload {
    trellis_conn_t* conn;
    trellis_err_t err;
};

Napi::Value TrellisTransport::Connect(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!transport_) {
        Napi::Error::New(env, "transport destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (addr: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto addr = info[0].As<Napi::String>().Utf8Value();
    auto callback = info[1].As<Napi::Function>();
    auto tsfn = Napi::ThreadSafeFunction::New(env, callback, "TransportConnect", 0, 1);

    struct ConnectCtx {
        Napi::ThreadSafeFunction tsfn;
    };
    auto* ctx = new ConnectCtx{std::move(tsfn)};

    trellis_err_t err = trellis_transport_connect(transport_, addr.c_str(),
        [](trellis_conn_t* conn, trellis_err_t err, void* raw) {
            auto* c = static_cast<ConnectCtx*>(raw);
            auto* payload = new ConnectPayload{conn, err};
            c->tsfn.NonBlockingCall(payload,
                [](Napi::Env env, Napi::Function jsCallback, ConnectPayload* p) {
                    if (p->err != TRELLIS_OK) {
                        jsCallback.Call({
                            Napi::Error::New(env, trellis_err_str(p->err)).Value(),
                            env.Null()
                        });
                    } else {
                        jsCallback.Call({
                            env.Null(),
                            TrellisConnection::NewInstance(env, p->conn)
                        });
                    }
                    delete p;
                });
            c->tsfn.Release();
            delete c;
        }, ctx);

    if (err != TRELLIS_OK) {
        ctx->tsfn.Release();
        delete ctx;
        Napi::Error::New(env, std::string("connect failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value TrellisTransport::Listen(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!transport_) {
        Napi::Error::New(env, "transport destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (addr: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto addr = info[0].As<Napi::String>().Utf8Value();
    auto callback = info[1].As<Napi::Function>();

    if (accept_tsfn_) {
        accept_tsfn_.Release();
    }
    accept_tsfn_ = Napi::ThreadSafeFunction::New(env, callback, "TransportAccept", 0, 1);

    trellis_err_t err = trellis_transport_listen(transport_, addr.c_str(),
        [](trellis_conn_t* conn, void* ctx) {
            auto* self = static_cast<TrellisTransport*>(ctx);
            if (self->destroyed_) return;
            self->accept_tsfn_.NonBlockingCall(
                new trellis_conn_t*(conn),
                [](Napi::Env env, Napi::Function jsCallback, trellis_conn_t** pconn) {
                    jsCallback.Call({TrellisConnection::NewInstance(env, *pconn)});
                    delete pconn;
                });
        }, this);

    if (err != TRELLIS_OK) {
        accept_tsfn_.Release();
        accept_tsfn_ = {};
        Napi::Error::New(env, std::string("listen failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void TrellisTransport::Stop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!transport_) return;
    if (accept_tsfn_) {
        accept_tsfn_.Release();
        accept_tsfn_ = {};
    }
    trellis_err_t err = trellis_transport_stop(transport_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("stop failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Napi::Value TrellisTransport::GetProtocol(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!transport_) return env.Null();
    const char* proto = trellis_transport_protocol(transport_);
    return proto ? Napi::String::New(env, proto) : env.Null();
}

Napi::Value TrellisTransport::GetBoundPort(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!transport_) return Napi::Number::New(env, -1);
    return Napi::Number::New(env, trellis_transport_bound_port(transport_));
}

void TrellisTransport::Destroy(const Napi::CallbackInfo& info) {
    destroyed_ = true;
    if (accept_tsfn_) {
        accept_tsfn_.Release();
        accept_tsfn_ = {};
    }
    if (transport_) {
        trellis_transport_free(transport_);
        transport_ = nullptr;
    }
}

}  // namespace trellis

// Legacy free-function wrappers for backward compatibility
static Napi::Value ConnRemoteAddr(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsExternal()) {
        Napi::TypeError::New(env, "Expected native connection handle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *conn = info[0].As<Napi::External<trellis_conn_t>>().Data();
    if (!conn) return env.Null();
    const char *addr = trellis_conn_remote_addr(conn);
    return addr ? Napi::String::New(env, addr) : env.Null();
}

static Napi::Value ConnLocalAddr(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsExternal()) {
        Napi::TypeError::New(env, "Expected native connection handle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *conn = info[0].As<Napi::External<trellis_conn_t>>().Data();
    if (!conn) return env.Null();
    const char *addr = trellis_conn_local_addr(conn);
    return addr ? Napi::String::New(env, addr) : env.Null();
}

static Napi::Value ConnTransport(const Napi::CallbackInfo &info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsExternal()) {
        Napi::TypeError::New(env, "Expected native connection handle").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *conn = info[0].As<Napi::External<trellis_conn_t>>().Data();
    if (!conn) return env.Null();
    const char *proto = trellis_conn_transport(conn);
    return proto ? Napi::String::New(env, proto) : env.Null();
}

void InitTransportFunctions(Napi::Env env, Napi::Object exports) {
    trellis::TrellisConnection::Init(env, exports);
    trellis::TrellisTransport::Init(env, exports);

    auto transport = Napi::Object::New(env);
    transport.Set("connRemoteAddr",
        Napi::Function::New(env, ConnRemoteAddr, "connRemoteAddr"));
    transport.Set("connLocalAddr",
        Napi::Function::New(env, ConnLocalAddr, "connLocalAddr"));
    transport.Set("connTransport",
        Napi::Function::New(env, ConnTransport, "connTransport"));
    exports.Set("transport", transport);
}
