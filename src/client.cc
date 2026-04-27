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

#include "client.h"
#include "identity.h"
#include "helpers.h"
#include <cstring>

namespace trellis {

Napi::FunctionReference Client::constructor_;

void Client::Init(Napi::Env env, Napi::Object exports) {
    auto func = DefineClass(env, "TrellisClient", {
        InstanceMethod<&Client::Start>("start"),
        InstanceMethod<&Client::Stop>("stop"),
        InstanceAccessor<&Client::GetIdentity>("identity"),
        InstanceAccessor<&Client::GetAlias>("alias"),
        InstanceMethod<&Client::SetAlias>("setAlias"),
        InstanceMethod<&Client::CreateGarden>("createGarden"),
        InstanceMethod<&Client::JoinGarden>("joinGarden"),
        InstanceMethod<&Client::LeaveGarden>("leaveGarden"),
        InstanceMethod<&Client::SendMessage>("sendMessage"),
        InstanceMethod<&Client::SendDm>("sendDm"),
        InstanceMethod<&Client::SetRouting>("setRouting"),
        InstanceMethod<&Client::SetTransportMode>("setTransportMode"),
        InstanceMethod<&Client::PeerCount>("peerCount"),
        InstanceMethod<&Client::On>("on"),
        InstanceMethod<&Client::DiscoverGardens>("discoverGardens"),
        InstanceAccessor<&Client::GetListenAddr>("listenAddr"),
        InstanceMethod<&Client::FindGarden>("findGarden"),
        InstanceMethod<&Client::ConnectAddr>("connectAddr"),
        InstanceMethod<&Client::ConnCount>("connCount"),
        InstanceMethod<&Client::StartGreenhouse>("startGreenhouse"),
        InstanceMethod<&Client::ConnectGreenhouse>("connectGreenhouse"),
        InstanceMethod<&Client::ConnectExit>("connectExit"),
        InstanceMethod<&Client::Lookup>("lookup"),
        InstanceAccessor<&Client::DiscoveryActive>("discoveryActive"),
        InstanceMethod<&Client::Destroy>("destroy"),
        InstanceMethod<&Client::DisableEclipse>("disableEclipse"),
        InstanceMethod<&Client::DisableSybil>("disableSybil"),
    });

    constructor_ = Napi::Persistent(func);
    constructor_.SuppressDestruct();
    exports.Set("TrellisClient", func);
}

Client::Client(const Napi::CallbackInfo& info)
    : Napi::ObjectWrap<Client>(info), client_(nullptr) {
    auto env = info.Env();

    trellis_client_config_t cfg = trellis_client_config_default();

    if (info.Length() > 0 && info[0].IsObject()) {
        auto opts = info[0].As<Napi::Object>();

        if (opts.Has("seedAddr") && opts.Get("seedAddr").IsString()) {
            static std::string seedAddr;
            seedAddr = opts.Get("seedAddr").As<Napi::String>().Utf8Value();
            cfg.seed_addr = seedAddr.c_str();
        }
        if (opts.Has("listenAddr") && opts.Get("listenAddr").IsString()) {
            static std::string listenAddr;
            listenAddr = opts.Get("listenAddr").As<Napi::String>().Utf8Value();
            cfg.listen_addr = listenAddr.c_str();
        }
        if (opts.Has("transportMode") && opts.Get("transportMode").IsNumber()) {
            cfg.transport_mode = static_cast<trellis_transport_mode_t>(
                opts.Get("transportMode").As<Napi::Number>().Int32Value());
        }
        if (opts.Has("defaultRouting") && opts.Get("defaultRouting").IsNumber()) {
            cfg.default_routing = static_cast<trellis_routing_mode_t>(
                opts.Get("defaultRouting").As<Napi::Number>().Int32Value());
        }
        if (opts.Has("morphMetamorphic") && opts.Get("morphMetamorphic").IsBoolean()) {
            cfg.morph_metamorphic = opts.Get("morphMetamorphic").As<Napi::Boolean>().Value();
        }
        if (opts.Has("coverTrafficMs") && opts.Get("coverTrafficMs").IsNumber()) {
            cfg.cover_traffic_ms = opts.Get("coverTrafficMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("identityPath") && opts.Get("identityPath").IsString()) {
            static std::string identityPath;
            identityPath = opts.Get("identityPath").As<Napi::String>().Utf8Value();
            cfg.identity_path = identityPath.c_str();
        }
        if (opts.Has("disableDiscovery") && opts.Get("disableDiscovery").IsBoolean()) {
            cfg.disable_discovery = opts.Get("disableDiscovery").As<Napi::Boolean>().Value();
        }
        if (opts.Has("ptBinary") && opts.Get("ptBinary").IsString()) {
            static std::string ptBinary;
            ptBinary = opts.Get("ptBinary").As<Napi::String>().Utf8Value();
            cfg.pt_binary = ptBinary.c_str();
        }
        if (opts.Has("ptTransportName") && opts.Get("ptTransportName").IsString()) {
            static std::string ptTransportName;
            ptTransportName = opts.Get("ptTransportName").As<Napi::String>().Utf8Value();
            cfg.pt_transport_name = ptTransportName.c_str();
        }
        if (opts.Has("ptArgs") && opts.Get("ptArgs").IsString()) {
            static std::string ptArgs;
            ptArgs = opts.Get("ptArgs").As<Napi::String>().Utf8Value();
            cfg.pt_args = ptArgs.c_str();
        }
        if (opts.Has("verifyPeer") && opts.Get("verifyPeer").IsBoolean()) {
            cfg.verify_peer = opts.Get("verifyPeer").As<Napi::Boolean>().Value();
        }
        if (opts.Has("alwaysOnDaemon") && opts.Get("alwaysOnDaemon").IsBoolean()) {
            cfg.always_on_daemon = opts.Get("alwaysOnDaemon").As<Napi::Boolean>().Value();
        }
        if (opts.Has("decoyCircuitIntervalMs") && opts.Get("decoyCircuitIntervalMs").IsNumber()) {
            cfg.decoy_circuit_interval_ms = opts.Get("decoyCircuitIntervalMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("msgBatchDelayMs") && opts.Get("msgBatchDelayMs").IsNumber()) {
            cfg.msg_batch_delay_ms = opts.Get("msgBatchDelayMs").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("msgBatchMax") && opts.Get("msgBatchMax").IsNumber()) {
            cfg.msg_batch_max = opts.Get("msgBatchMax").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("connPowIterations") && opts.Get("connPowIterations").IsNumber()) {
            cfg.conn_pow_iterations = opts.Get("connPowIterations").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("wireCamouflageType") && opts.Get("wireCamouflageType").IsNumber()) {
            cfg.wire_camouflage_type = static_cast<trellis_camouflage_type_t>(
                opts.Get("wireCamouflageType").As<Napi::Number>().Int32Value());
        }
        if (opts.Has("guardEnabled") && opts.Get("guardEnabled").IsBoolean()) {
            cfg.guard_enabled = opts.Get("guardEnabled").As<Napi::Boolean>().Value();
        }
        if (opts.Has("guardPersistPath") && opts.Get("guardPersistPath").IsString()) {
            static std::string guardPersistPath;
            guardPersistPath = opts.Get("guardPersistPath").As<Napi::String>().Utf8Value();
            cfg.guard_persist_path = guardPersistPath.c_str();
        }
        if (opts.Has("morphCellMode") && opts.Get("morphCellMode").IsBoolean()) {
            cfg.morph_cell_mode = opts.Get("morphCellMode").As<Napi::Boolean>().Value();
        }
        if (opts.Has("morphCellSize") && opts.Get("morphCellSize").IsNumber()) {
            cfg.morph_cell_size = opts.Get("morphCellSize").As<Napi::Number>().Uint32Value();
        }
        if (opts.Has("disableSybil") && opts.Get("disableSybil").IsBoolean()) {
            disable_sybil_ = opts.Get("disableSybil").As<Napi::Boolean>().Value();
        }
        if (opts.Has("disableCircuitPool") && opts.Get("disableCircuitPool").IsBoolean()) {
            cfg.disable_circuit_pool = opts.Get("disableCircuitPool").As<Napi::Boolean>().Value();
        }
    }

    client_ = trellis_client_new(&cfg);
    if (!client_) {
        Napi::Error::New(env, "failed to create trellis client").ThrowAsJavaScriptException();
    }
}

Client::~Client() {
    for (auto& [event, listeners] : listeners_) {
        for (auto& l : listeners) {
            l.tsfn.Release();
        }
    }
    listeners_.clear();

    if (client_) {
        trellis_client_free(client_);
    }
}

// --- Async start/stop via Napi::AsyncWorker ---
class StartWorker : public Napi::AsyncWorker {
public:
    StartWorker(Napi::Env env, trellis_client_t* client, bool disable_sybil)
        : Napi::AsyncWorker(env),
          deferred_(Napi::Promise::Deferred::New(env)),
          client_(client), disable_sybil_(disable_sybil), err_(TRELLIS_OK) {}

    Napi::Promise::Deferred& Deferred() { return deferred_; }

    void Execute() override {
        err_ = trellis_client_start(client_);
        if (err_ != TRELLIS_OK) {
            SetError(std::string("start failed: ") + trellis_err_str(err_));
            return;
        }
        if (disable_sybil_) {
            trellis_dht_t *dht = trellis_client_get_dht(client_);
            if (dht) {
                trellis_dht_set_eclipse_enabled(dht, false);
                trellis_dht_disable_sybil(dht);
            }
        }
    }

    void OnOK() override { deferred_.Resolve(Env().Undefined()); }
    void OnError(const Napi::Error& e) override { deferred_.Reject(e.Value()); }

private:
    Napi::Promise::Deferred deferred_;
    trellis_client_t* client_;
    bool disable_sybil_;
    trellis_err_t err_;
};

class StopWorker : public Napi::AsyncWorker {
public:
    StopWorker(Napi::Env env, trellis_client_t* client)
        : Napi::AsyncWorker(env),
          deferred_(Napi::Promise::Deferred::New(env)),
          client_(client), err_(TRELLIS_OK) {}

    Napi::Promise::Deferred& Deferred() { return deferred_; }

    void Execute() override {
        err_ = trellis_client_stop(client_);
        if (err_ != TRELLIS_OK) {
            SetError(std::string("stop failed: ") + trellis_err_str(err_));
        }
    }

    void OnOK() override { deferred_.Resolve(Env().Undefined()); }
    void OnError(const Napi::Error& e) override { deferred_.Reject(e.Value()); }

private:
    Napi::Promise::Deferred deferred_;
    trellis_client_t* client_;
    trellis_err_t err_;
};

Napi::Value Client::Start(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* worker = new StartWorker(env, client_, disable_sybil_);
    auto promise = worker->Deferred().Promise();
    worker->Queue();
    return promise;
}

Napi::Value Client::Stop(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto* worker = new StopWorker(env, client_);
    auto promise = worker->Deferred().Promise();
    worker->Queue();
    return promise;
}

Napi::Value Client::GetIdentity(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const trellis_identity_t* id = trellis_client_identity(client_);
    if (!id) {
        return env.Null();
    }
    return Identity::NewInstance(env, id);
}

Napi::Value Client::GetAlias(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const char* alias = trellis_client_alias(client_);
    if (!alias) {
        return env.Null();
    }
    return Napi::String::New(env, alias);
}

void Client::SetAlias(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected string").ThrowAsJavaScriptException();
        return;
    }

    auto alias = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_client_set_alias(client_, alias.c_str());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("setAlias failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

// --- Garden operations ---
void Client::CreateGarden(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (name: string, type: GardenType)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    auto type = static_cast<trellis_garden_type_t>(info[1].As<Napi::Number>().Int32Value());

    trellis_err_t err = trellis_client_create_garden(client_, name.c_str(), type);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("createGarden failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::JoinGarden(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected garden name string").ThrowAsJavaScriptException();
        return;
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_client_join_garden(client_, name.c_str());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("joinGarden failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::LeaveGarden(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected garden name string").ThrowAsJavaScriptException();
        return;
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_client_leave_garden(client_, name.c_str());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("leaveGarden failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::SendMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (gardenName: string, data: Buffer | string)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto garden = info[0].As<Napi::String>().Utf8Value();
    const uint8_t* data;
    size_t len;
    std::string strBuf;

    if (info[1].IsBuffer()) {
        auto buf = info[1].As<Napi::Buffer<uint8_t>>();
        data = buf.Data();
        len = buf.Length();
    } else if (info[1].IsString()) {
        strBuf = info[1].As<Napi::String>().Utf8Value();
        data = reinterpret_cast<const uint8_t*>(strBuf.c_str());
        len = strBuf.length();
    } else {
        Napi::TypeError::New(env, "data must be Buffer or string").ThrowAsJavaScriptException();
        return;
    }

    trellis_err_t err = trellis_client_send_message(client_, garden.c_str(), data, len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("sendMessage failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::SendDm(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected (fingerprint: string, data: Buffer | string)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto hexStr = info[0].As<Napi::String>().Utf8Value();
    if (hexStr.length() != TRELLIS_FINGERPRINT_LEN * 2) {
        Napi::TypeError::New(env, "fingerprint must be 64 hex characters")
            .ThrowAsJavaScriptException();
        return;
    }

    trellis_fingerprint_t fp;
    for (size_t i = 0; i < TRELLIS_FINGERPRINT_LEN; i++) {
        unsigned int byte;
        sscanf(hexStr.c_str() + i * 2, "%02x", &byte);
        fp.bytes[i] = static_cast<uint8_t>(byte);
    }

    const uint8_t* data;
    size_t len;
    std::string strBuf;

    if (info[1].IsBuffer()) {
        auto buf = info[1].As<Napi::Buffer<uint8_t>>();
        data = buf.Data();
        len = buf.Length();
    } else if (info[1].IsString()) {
        strBuf = info[1].As<Napi::String>().Utf8Value();
        data = reinterpret_cast<const uint8_t*>(strBuf.c_str());
        len = strBuf.length();
    } else {
        Napi::TypeError::New(env, "data must be Buffer or string").ThrowAsJavaScriptException();
        return;
    }

    trellis_err_t err = trellis_client_send_dm(client_, &fp, data, len);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("sendDm failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::SetRouting(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected routing mode number").ThrowAsJavaScriptException();
        return;
    }

    auto mode = static_cast<trellis_routing_mode_t>(info[0].As<Napi::Number>().Int32Value());
    trellis_err_t err = trellis_client_set_routing(client_, mode);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("setRouting failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::SetTransportMode(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsNumber()) {
        Napi::TypeError::New(env, "expected transport mode number").ThrowAsJavaScriptException();
        return;
    }

    auto mode = static_cast<trellis_transport_mode_t>(info[0].As<Napi::Number>().Int32Value());
    trellis_err_t err = trellis_client_set_transport_mode(client_, mode);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("setTransportMode failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Napi::Value Client::PeerCount(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
                             static_cast<double>(trellis_client_peer_count(client_)));
}

// --- Events via ThreadSafeFunction ---
struct EventPayload {
    trellis_event_t event;
    char peer_hex[65];
    std::string garden_name;
    std::vector<uint8_t> data;
    std::string alias;
};

void Client::EventBridge(const trellis_event_data_t* ev, void* ctx) {
    auto* self = static_cast<Client*>(ctx);
    if (!self || !self->client_) return;
    auto it = self->listeners_.find(static_cast<int>(ev->event));
    if (it == self->listeners_.end()) return;

    auto* payload = new EventPayload();
    payload->event = ev->event;

    char* hex = trellis_fingerprint_hex(&ev->peer);
    if (hex) {
        strncpy(payload->peer_hex, hex, 64);
        payload->peer_hex[64] = '\0';
        free(hex);
    } else {
        payload->peer_hex[0] = '\0';
    }

    if (ev->garden_name) payload->garden_name = ev->garden_name;
    if (ev->data && ev->data_len > 0) {
        payload->data.assign(ev->data, ev->data + ev->data_len);
    }
    if (ev->alias) payload->alias = ev->alias;

    for (auto& listener : it->second) {
        auto* copy = new EventPayload(*payload);
        listener.tsfn.NonBlockingCall(copy,
            [](Napi::Env env, Napi::Function jsCallback, EventPayload* p) {
                auto obj = Napi::Object::New(env);
                obj.Set("event", Napi::Number::New(env, static_cast<int>(p->event)));

                if (p->peer_hex[0] != '\0') {
                    obj.Set("peer", Napi::String::New(env, p->peer_hex));
                }
                if (!p->garden_name.empty()) {
                    obj.Set("gardenName", Napi::String::New(env, p->garden_name));
                }
                if (!p->data.empty()) {
                    obj.Set("data",
                            Napi::Buffer<uint8_t>::Copy(env, p->data.data(), p->data.size()));
                }
                if (!p->alias.empty()) {
                    obj.Set("alias", Napi::String::New(env, p->alias));
                }

                jsCallback.Call({obj});
                delete p;
            });
    }
    delete payload;
}

void Client::On(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsNumber() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (eventType: number, callback: Function)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto eventType = info[0].As<Napi::Number>().Int32Value();
    auto callback = info[1].As<Napi::Function>();

    auto tsfn = Napi::ThreadSafeFunction::New(
        env, callback, "TrellisEvent", 0, 1);

    listeners_[eventType].push_back({std::move(tsfn)});

    trellis_client_on(client_,
                      static_cast<trellis_event_t>(eventType),
                      EventBridge, this);
}

void Client::DiscoverGardens(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    trellis_err_t err = trellis_client_discover_gardens(client_);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("discoverGardens failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Napi::Value Client::GetListenAddr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    const char* addr = trellis_client_listen_addr(client_);
    if (!addr) return env.Null();
    return Napi::String::New(env, addr);
}

// --- New instance methods ---
Napi::Value Client::FindGarden(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected garden name string").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    trellis_garden_t* garden = trellis_client_find_garden(client_, name.c_str());
    if (!garden) {
        return env.Null();
    }

    auto obj = Napi::Object::New(env);
    const char* gname = trellis_garden_name(garden);
    if (gname) {
        obj.Set("name", Napi::String::New(env, gname));
    }
    obj.Set("type", Napi::Number::New(env, static_cast<int>(trellis_garden_type(garden))));
    obj.Set("memberCount", Napi::Number::New(env,
            static_cast<double>(trellis_garden_member_count(garden))));
    return obj;
}

void Client::ConnectAddr(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected address string").ThrowAsJavaScriptException();
        return;
    }

    auto addr = info[0].As<Napi::String>().Utf8Value();
    trellis_err_t err = trellis_client_connect_addr(client_, addr.c_str());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("connectAddr failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Napi::Value Client::ConnCount(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Number::New(env,
                             static_cast<double>(trellis_client_conn_count(client_)));
}

Napi::Value Client::StartGreenhouse(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsNumber() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (type: GreenhouseType, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto ghType = static_cast<trellis_greenhouse_type_t>(
        info[0].As<Napi::Number>().Int32Value());
    auto callback = info[1].As<Napi::Function>();

    auto tsfn = Napi::ThreadSafeFunction::New(
        env, callback, "GreenhouseConn", 0, 1);

    struct GhCtx {
        Napi::ThreadSafeFunction tsfn;
    };
    auto* ctx = new GhCtx{std::move(tsfn)};

    trellis_err_t err = trellis_client_start_greenhouse(client_, ghType,
        [](trellis_conn_t* /*tunnel*/, const trellis_fingerprint_t* client_fp, void* raw) {
            auto* c = static_cast<GhCtx*>(raw);
            char* hex = trellis_fingerprint_hex(client_fp);
            std::string fpStr(hex ? hex : "");
            if (hex) free(hex);

            c->tsfn.NonBlockingCall(
                new std::string(std::move(fpStr)),
                [](Napi::Env env, Napi::Function jsCallback, std::string* fp) {
                    jsCallback.Call({Napi::String::New(env, *fp)});
                    delete fp;
                });
        }, ctx);

    if (err != TRELLIS_OK) {
        ctx->tsfn.Release();
        delete ctx;
        Napi::Error::New(env, std::string("startGreenhouse failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

Napi::Value Client::ConnectGreenhouse(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsFunction()) {
        Napi::TypeError::New(env, "expected (bloomUri: string, callback: Function)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto bloomUri = info[0].As<Napi::String>().Utf8Value();
    auto callback = info[1].As<Napi::Function>();

    auto tsfn = Napi::ThreadSafeFunction::New(
        env, callback, "GreenhouseConnect", 0, 1);

    struct ConnCtx {
        Napi::ThreadSafeFunction tsfn;
    };
    auto* ctx = new ConnCtx{std::move(tsfn)};

    trellis_err_t err = trellis_client_connect_greenhouse(client_, bloomUri.c_str(),
        [](trellis_conn_t* /*conn*/, trellis_err_t result, void* raw) {
            auto* c = static_cast<ConnCtx*>(raw);
            auto* errCopy = new trellis_err_t(result);
            c->tsfn.NonBlockingCall(errCopy,
                [](Napi::Env env, Napi::Function jsCallback, trellis_err_t* err) {
                    if (*err != TRELLIS_OK) {
                        jsCallback.Call({Napi::String::New(env, trellis_err_str(*err))});
                    } else {
                        jsCallback.Call({env.Null()});
                    }
                    delete err;
                });
        }, ctx);

    if (err != TRELLIS_OK) {
        ctx->tsfn.Release();
        delete ctx;
        Napi::Error::New(env, std::string("connectGreenhouse failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
    return env.Undefined();
}

void Client::ConnectExit(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "expected (host: string, port: number)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto host = info[0].As<Napi::String>().Utf8Value();
    auto port = static_cast<uint16_t>(info[1].As<Napi::Number>().Uint32Value());

    trellis_err_t err = trellis_client_connect_exit(client_, host.c_str(), port);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("connectExit failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

void Client::Lookup(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return;
    }
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint hex string")
            .ThrowAsJavaScriptException();
        return;
    }

    auto hexStr = info[0].As<Napi::String>().Utf8Value();
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(hexStr, fp)) {
        Napi::TypeError::New(env, "invalid fingerprint hex").ThrowAsJavaScriptException();
        return;
    }

    trellis_err_t err = trellis_client_lookup(client_, &fp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("lookup failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
    }
}

Napi::Value Client::DiscoveryActive(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (!client_) {
        Napi::Error::New(env, "client has been destroyed").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_client_discovery_active(client_));
}

void Client::Destroy(const Napi::CallbackInfo& info) {
    for (auto& [event, listeners] : listeners_) {
        for (auto& l : listeners) {
            l.tsfn.Release();
        }
    }
    listeners_.clear();

    if (client_) {
        trellis_client_free(client_);
        client_ = nullptr;
    }
}

void Client::DisableEclipse(const Napi::CallbackInfo& info) {
    if (!client_) return;
    trellis_dht_t *dht = trellis_client_get_dht(client_);
    if (dht)
        trellis_dht_set_eclipse_enabled(dht, false);
}

void Client::DisableSybil(const Napi::CallbackInfo& info) {
    if (!client_) return;
    trellis_dht_t *dht = trellis_client_get_dht(client_);
    if (dht) {
        trellis_dht_set_eclipse_enabled(dht, false);
        trellis_dht_disable_sybil(dht);
    }
}

}  // namespace trellis
