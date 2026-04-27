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

#include "protocol.h"
#include "identity.h"
#include "helpers.h"
#include <cstring>

namespace trellis {

Napi::FunctionReference Garden::constructor_;

void Garden::Init(Napi::Env env, Napi::Object exports) {
    auto cls = DefineClass(env, "TrellisGarden", {
        InstanceMethod("subscribe", &Garden::Subscribe),
        InstanceMethod("unsubscribe", &Garden::Unsubscribe),
        InstanceMethod("hasMember", &Garden::HasMember),
        InstanceMethod("postMessage", &Garden::PostMessage),
        InstanceMethod("setPermission", &Garden::SetPermission),
        InstanceMethod("revoke", &Garden::Revoke),
        InstanceMethod("setMetadata", &Garden::SetMetadata),
        InstanceAccessor("name", &Garden::GetName, nullptr),
        InstanceAccessor("type", &Garden::GetType, nullptr),
        InstanceAccessor("memberCount", &Garden::GetMemberCount, nullptr),
        InstanceMethod("epochKey", &Garden::EpochKey),
    });
    constructor_ = Napi::Persistent(cls);
    constructor_.SuppressDestruct();
    exports.Set("TrellisGarden", cls);
}

Garden::Garden(const Napi::CallbackInfo& info) : Napi::ObjectWrap<Garden>(info), garden_(nullptr) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsNumber() || !info[2].IsObject()) {
        Napi::TypeError::New(env, "expected (name: string, type: number, identity: TrellisIdentity)")
            .ThrowAsJavaScriptException();
        return;
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    auto type = static_cast<trellis_garden_type_t>(info[1].As<Napi::Number>().Uint32Value());
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[2].As<Napi::Object>());
    if (!idWrap) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return;
    }

    garden_ = trellis_garden_create(name.c_str(), type, idWrap->raw());
    if (!garden_) {
        Napi::Error::New(env, "trellis_garden_create failed").ThrowAsJavaScriptException();
    }
}

Garden::~Garden() {
    if (garden_) {
        trellis_garden_free(garden_);
        garden_ = nullptr;
    }
}

Napi::Value Garden::Subscribe(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    ThrowIfError(env, trellis_garden_subscribe(garden_, &fp));
    return env.Undefined();
}

Napi::Value Garden::Unsubscribe(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    ThrowIfError(env, trellis_garden_unsubscribe(garden_, &fp));
    return env.Undefined();
}

Napi::Value Garden::HasMember(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected fingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t fp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), fp)) {
        Napi::TypeError::New(env, "invalid fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    return Napi::Boolean::New(env, trellis_garden_has_member(garden_, &fp));
}

Napi::Value Garden::PostMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (authorFingerprint: string, data: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t authorFp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), authorFp)) {
        Napi::TypeError::New(env, "invalid author fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto buf = info[1].As<Napi::Buffer<uint8_t>>();
    ThrowIfError(env, trellis_garden_post_message(garden_, &authorFp, buf.Data(), buf.Length()));
    return env.Undefined();
}

Napi::Value Garden::SetPermission(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (targetFingerprint: string, permission: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t targetFp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), targetFp)) {
        Napi::TypeError::New(env, "invalid target fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto perm = info[1].As<Napi::String>().Utf8Value();
    ThrowIfError(env, trellis_garden_set_permission(garden_, &targetFp, perm.c_str()));
    return env.Undefined();
}

Napi::Value Garden::Revoke(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsString()) {
        Napi::TypeError::New(env, "expected targetFingerprint string").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_fingerprint_t targetFp;
    if (!HexToFingerprint(info[0].As<Napi::String>().Utf8Value(), targetFp)) {
        Napi::TypeError::New(env, "invalid target fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    ThrowIfError(env, trellis_garden_revoke(garden_, &targetFp));
    return env.Undefined();
}

Napi::Value Garden::SetMetadata(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsString() || !info[1].IsString()) {
        Napi::TypeError::New(env, "expected (key: string, value: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto key = info[0].As<Napi::String>().Utf8Value();
    auto val = info[1].As<Napi::String>().Utf8Value();
    ThrowIfError(env, trellis_garden_set_metadata(garden_, key.c_str(), val.c_str()));
    return env.Undefined();
}

Napi::Value Garden::GetName(const Napi::CallbackInfo& info) {
    const char *name = trellis_garden_name(garden_);
    if (!name) return info.Env().Null();
    return Napi::String::New(info.Env(), name);
}

Napi::Value Garden::GetType(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), static_cast<int>(trellis_garden_type(garden_)));
}

Napi::Value Garden::GetMemberCount(const Napi::CallbackInfo& info) {
    return Napi::Number::New(info.Env(), static_cast<double>(trellis_garden_member_count(garden_)));
}

Napi::Value Garden::EpochKey(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    uint8_t key[32];
    ThrowIfError(env, trellis_garden_epoch_key(garden_, key));
    return Napi::Buffer<uint8_t>::Copy(env, key, 32);
}

// ---
// Protocol
// ---

void Protocol::Init(Napi::Env env, Napi::Object exports) {
    Garden::Init(env, exports);

    auto protocol = Napi::Object::New(env);

    protocol.Set("serializeMessage",
                 Napi::Function::New(env, SerializeMessage, "serializeMessage"));
    protocol.Set("deserializeMessage",
                 Napi::Function::New(env, DeserializeMessage, "deserializeMessage"));
    protocol.Set("HEADER_LEN",
                 Napi::Number::New(env, TRELLIS_MSG_HEADER_LEN));

    auto msgType = Napi::Object::New(env);
    msgType.Set("Alias",         Napi::Number::New(env, TRELLIS_MSG_ALIAS));
    msgType.Set("Lookup",        Napi::Number::New(env, TRELLIS_MSG_LOOKUP));
    msgType.Set("Announce",      Napi::Number::New(env, TRELLIS_MSG_ANNOUNCE));
    msgType.Set("Subscribe",     Napi::Number::New(env, TRELLIS_MSG_SUBSCRIBE));
    msgType.Set("Unsubscribe",   Napi::Number::New(env, TRELLIS_MSG_UNSUBSCRIBE));
    msgType.Set("Message",       Napi::Number::New(env, TRELLIS_MSG_MSG));
    msgType.Set("Permit",        Napi::Number::New(env, TRELLIS_MSG_PERMIT));
    msgType.Set("Revoke",        Napi::Number::New(env, TRELLIS_MSG_REVOKE));
    msgType.Set("Meta",          Napi::Number::New(env, TRELLIS_MSG_META));
    msgType.Set("Discover",      Napi::Number::New(env, TRELLIS_MSG_DISCOVER));
    msgType.Set("Ping",          Napi::Number::New(env, TRELLIS_MSG_PING));
    msgType.Set("Pong",          Napi::Number::New(env, TRELLIS_MSG_PONG));
    msgType.Set("FindNode",      Napi::Number::New(env, TRELLIS_MSG_FIND_NODE));
    msgType.Set("FindValue",     Napi::Number::New(env, TRELLIS_MSG_FIND_VALUE));
    msgType.Set("Store",         Napi::Number::New(env, TRELLIS_MSG_STORE));
    msgType.Set("Handshake1",    Napi::Number::New(env, TRELLIS_MSG_HANDSHAKE_1));
    msgType.Set("Handshake2",    Napi::Number::New(env, TRELLIS_MSG_HANDSHAKE_2));
    msgType.Set("Handshake3",    Napi::Number::New(env, TRELLIS_MSG_HANDSHAKE_3));
    msgType.Set("GhDescriptor",      Napi::Number::New(env, TRELLIS_MSG_GH_DESCRIPTOR));
    msgType.Set("GhIntroduce",       Napi::Number::New(env, TRELLIS_MSG_GH_INTRODUCE));
    msgType.Set("GhRendezvousEst",   Napi::Number::New(env, TRELLIS_MSG_GH_RENDEZVOUS_EST));
    msgType.Set("GhRendezvousJoin",  Napi::Number::New(env, TRELLIS_MSG_GH_RENDEZVOUS_JOIN));
    msgType.Set("GhRendezvousConn",  Napi::Number::New(env, TRELLIS_MSG_GH_RENDEZVOUS_CONN));
    msgType.Set("Gossip",            Napi::Number::New(env, TRELLIS_MSG_GOSSIP));
    msgType.Set("Relay",             Napi::Number::New(env, TRELLIS_MSG_RELAY));
    msgType.Set("PeerExchange",      Napi::Number::New(env, TRELLIS_MSG_PEER_EXCHANGE));
    msgType.Set("Onion",             Napi::Number::New(env, TRELLIS_MSG_ONION));
    msgType.Set("ExitStream",        Napi::Number::New(env, TRELLIS_MSG_EXIT_STREAM));
    msgType.Set("Capabilities",      Napi::Number::New(env, TRELLIS_MSG_CAPABILITIES));
    msgType.Set("BwReceipt",         Napi::Number::New(env, TRELLIS_MSG_BW_RECEIPT));
    msgType.Set("Cover",             Napi::Number::New(env, TRELLIS_MSG_COVER));
    msgType.Set("WebrtcOffer",       Napi::Number::New(env, TRELLIS_MSG_WEBRTC_OFFER));
    msgType.Set("WebrtcAnswer",      Napi::Number::New(env, TRELLIS_MSG_WEBRTC_ANSWER));
    msgType.Set("WebrtcIce",         Napi::Number::New(env, TRELLIS_MSG_WEBRTC_ICE));
    msgType.Set("WebrtcHangup",      Napi::Number::New(env, TRELLIS_MSG_WEBRTC_HANGUP));
    msgType.Set("WebrtcRenegotiate", Napi::Number::New(env, TRELLIS_MSG_WEBRTC_RENEGOTIATE));
    protocol.Set("MessageType", msgType);

    auto flags = Napi::Object::New(env);
    flags.Set("Encrypted",    Napi::Number::New(env, TRELLIS_FLAG_ENCRYPTED));
    flags.Set("Compressed",   Napi::Number::New(env, TRELLIS_FLAG_COMPRESSED));
    flags.Set("Urgent",       Napi::Number::New(env, TRELLIS_FLAG_URGENT));
    flags.Set("Relayed",      Napi::Number::New(env, TRELLIS_FLAG_RELAYED));
    flags.Set("SealedSender", Napi::Number::New(env, TRELLIS_FLAG_SEALED_SENDER));
    flags.Set("MorphBypass",  Napi::Number::New(env, TRELLIS_FLAG_MORPH_BYPASS));
    protocol.Set("Flags", flags);

    protocol.Set("createGarden",
                 Napi::Function::New(env, CreateGarden, "createGarden"));
    protocol.Set("sealSender",
                 Napi::Function::New(env, SealSender, "sealSender"));
    protocol.Set("unsealSender",
                 Napi::Function::New(env, UnsealSender, "unsealSender"));
    protocol.Set("gardenIssueCredential",
                 Napi::Function::New(env, GardenIssueCredential, "gardenIssueCredential"));
    protocol.Set("gardenProveMembership",
                 Napi::Function::New(env, GardenProveMembership, "gardenProveMembership"));
    protocol.Set("gardenVerifyMembership",
                 Napi::Function::New(env, GardenVerifyMembership, "gardenVerifyMembership"));
    protocol.Set("signMessage",
                 Napi::Function::New(env, SignMessage, "signMessage"));
    protocol.Set("verifyMessage",
                 Napi::Function::New(env, VerifyMessage, "verifyMessage"));

    exports.Set("protocol", protocol);
}

Napi::Value Protocol::SerializeMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "expected message object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto obj = info[0].As<Napi::Object>();
    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));

    msg.version = 1;
    if (obj.Has("type"))
        msg.type = obj.Get("type").As<Napi::Number>().Uint32Value();
    if (obj.Has("flags"))
        msg.flags = obj.Get("flags").As<Napi::Number>().Uint32Value();
    if (obj.Has("sequence"))
        msg.sequence = static_cast<uint64_t>(obj.Get("sequence").As<Napi::Number>().Int64Value());
    if (obj.Has("timestamp"))
        msg.timestamp = static_cast<uint64_t>(obj.Get("timestamp").As<Napi::Number>().Int64Value());
    if (obj.Has("source") && obj.Get("source").IsString()) {
        auto srcHex = obj.Get("source").As<Napi::String>().Utf8Value();
        HexToFingerprint(srcHex, msg.source);
    }
    if (obj.Has("target") && obj.Get("target").IsString()) {
        auto tgtHex = obj.Get("target").As<Napi::String>().Utf8Value();
        HexToFingerprint(tgtHex, msg.target);
    }
    if (obj.Has("payload") && obj.Get("payload").IsBuffer()) {
        auto payload = obj.Get("payload").As<Napi::Buffer<uint8_t>>();
        msg.payload = payload.Data();
        msg.payload_len = static_cast<uint32_t>(payload.Length());
    }

    trellis_buf_t out = {};
    trellis_err_t err = trellis_message_serialize(&msg, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("serialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (!out.data || out.len == 0) {
        trellis_buf_free(&out);
        return Napi::Buffer<uint8_t>::New(env, 0);
    }
    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value Protocol::DeserializeMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 1 || !info[0].IsBuffer()) {
        Napi::TypeError::New(env, "expected Buffer").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto data = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));

    trellis_err_t err = trellis_message_deserialize(data.Data(), data.Length(), &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("version", Napi::Number::New(env, msg.version));
    result.Set("type", Napi::Number::New(env, msg.type));
    result.Set("flags", Napi::Number::New(env, msg.flags));
    result.Set("sequence", Napi::Number::New(env, static_cast<double>(msg.sequence)));
    result.Set("timestamp", Napi::Number::New(env, static_cast<double>(msg.timestamp)));

    char* srcHex = trellis_fingerprint_hex(&msg.source);
    if (srcHex) {
        result.Set("source", Napi::String::New(env, srcHex));
        free(srcHex);
    }

    char* tgtHex = trellis_fingerprint_hex(&msg.target);
    if (tgtHex) {
        result.Set("target", Napi::String::New(env, tgtHex));
        free(tgtHex);
    }

    if (msg.payload && msg.payload_len > 0) {
        result.Set("payload",
                   Napi::Buffer<uint8_t>::Copy(env, msg.payload, msg.payload_len));
    }

    auto sigObj = Napi::Object::New(env);
    sigObj.Set("ed25519", Napi::Buffer<uint8_t>::Copy(
        env, msg.signature.ed25519_sig, TRELLIS_ED25519_SIG_LEN));
    sigObj.Set("mlDsa", Napi::Buffer<uint8_t>::Copy(
        env, msg.signature.ml_dsa_sig, TRELLIS_ML_DSA_87_SIG_LEN));
    result.Set("signature", sigObj);

    trellis_message_free(&msg);
    return result;
}

Napi::Value Protocol::CreateGarden(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 3 || !info[0].IsString() || !info[1].IsNumber() || !info[2].IsObject()) {
        Napi::TypeError::New(env, "expected (name: string, type: number, identity: object)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    auto type = static_cast<trellis_garden_type_t>(info[1].As<Napi::Number>().Uint32Value());

    auto idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[2].As<Napi::Object>());
    if (!idWrap) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_garden_t *garden = trellis_garden_create(name.c_str(), type, idWrap->raw());
    if (!garden) {
        Napi::Error::New(env, "createGarden failed").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    const char *gardenNameStr = trellis_garden_name(garden);
    result.Set("name", gardenNameStr ? Napi::String::New(env, gardenNameStr) : env.Null());
    result.Set("type", Napi::Number::New(env, static_cast<int>(trellis_garden_type(garden))));
    result.Set("memberCount", Napi::Number::New(env, static_cast<double>(trellis_garden_member_count(garden))));

    trellis_garden_free(garden);
    return result;
}

Napi::Value Protocol::SealSender(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (messageFields: object, recipientPub: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto obj = info[0].As<Napi::Object>();
    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));
    msg.version = 1;
    if (obj.Has("type"))
        msg.type = obj.Get("type").As<Napi::Number>().Uint32Value();
    if (obj.Has("flags"))
        msg.flags = obj.Get("flags").As<Napi::Number>().Uint32Value();
    if (obj.Has("source") && obj.Get("source").IsString()) {
        auto srcHex = obj.Get("source").As<Napi::String>().Utf8Value();
        HexToFingerprint(srcHex, msg.source);
    }
    if (obj.Has("target") && obj.Get("target").IsString()) {
        auto tgtHex = obj.Get("target").As<Napi::String>().Utf8Value();
        HexToFingerprint(tgtHex, msg.target);
    }

    auto pubBuf = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t recipientPub;
    trellis_err_t err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &recipientPub);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("invalid recipient public bundle: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_buf_t sealedPrefix = {};
    err = trellis_message_seal_sender(&msg, &msg.source, &recipientPub, &sealedPrefix);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("sealSender failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (!sealedPrefix.data || sealedPrefix.len == 0) {
        trellis_buf_free(&sealedPrefix);
        return Napi::Buffer<uint8_t>::New(env, 0);
    }
    auto result = Napi::Buffer<uint8_t>::Copy(env, sealedPrefix.data, sealedPrefix.len);
    trellis_buf_free(&sealedPrefix);
    return result;
}

Napi::Value Protocol::UnsealSender(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (sealedPayload: Buffer, recipientIdentity: TrellisIdentity)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto payload = info[0].As<Napi::Buffer<uint8_t>>();
    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[1].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));
    msg.flags = TRELLIS_FLAG_SEALED_SENDER;
    msg.payload = payload.Data();
    msg.payload_len = static_cast<uint32_t>(payload.Length());

    trellis_kem_keypair_t kp;
    memcpy(kp.x25519_pk, idWrap->raw()->x25519_pk, TRELLIS_X25519_PK_LEN);
    memcpy(kp.x25519_sk, idWrap->raw()->x25519_sk, TRELLIS_X25519_SK_LEN);
    memcpy(kp.ml_kem_pk, idWrap->raw()->ml_kem_pk, TRELLIS_ML_KEM_1024_PK_LEN);
    memcpy(kp.ml_kem_sk, idWrap->raw()->ml_kem_sk, TRELLIS_ML_KEM_1024_SK_LEN);

    trellis_fingerprint_t senderFp;
    trellis_err_t err = trellis_message_unseal_sender(&msg, &kp, &senderFp);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("unsealSender failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    char *hex = trellis_fingerprint_hex(&senderFp);
    if (!hex) return env.Null();
    auto result = Napi::String::New(env, hex);
    free(hex);
    return result;
}

Napi::Value Protocol::GardenIssueCredential(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 4 || !info[0].IsString() || !info[1].IsNumber() ||
        !info[2].IsObject() || !info[3].IsString()) {
        Napi::TypeError::New(env, "expected (gardenName: string, gardenType: number, ownerIdentity: TrellisIdentity, memberFingerprint: string)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto name = info[0].As<Napi::String>().Utf8Value();
    auto type = static_cast<trellis_garden_type_t>(info[1].As<Napi::Number>().Uint32Value());
    auto *ownerWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[2].As<Napi::Object>());
    if (!ownerWrap || !ownerWrap->raw()) {
        Napi::TypeError::New(env, "invalid owner identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto memberHex = info[3].As<Napi::String>().Utf8Value();

    trellis_fingerprint_t memberFp;
    if (!HexToFingerprint(memberHex, memberFp)) {
        Napi::TypeError::New(env, "invalid member fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_garden_t *garden = trellis_garden_create(name.c_str(), type, ownerWrap->raw());
    if (!garden) {
        Napi::Error::New(env, "failed to create garden for credential").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uint8_t cred[96];
    uint8_t r_scalar[32];
    trellis_err_t err = trellis_garden_issue_credential(garden, ownerWrap->raw(), &memberFp, cred, r_scalar);
    trellis_garden_free(garden);

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("issueCredential failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto result = Napi::Object::New(env);
    result.Set("credential", Napi::Buffer<uint8_t>::Copy(env, cred, 96));
    result.Set("rScalar", Napi::Buffer<uint8_t>::Copy(env, r_scalar, 32));
    return result;
}

Napi::Value Protocol::GardenProveMembership(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 6 || !info[0].IsBuffer() || !info[1].IsBuffer() ||
        !info[2].IsString() || !info[3].IsString() || !info[4].IsNumber() ||
        !info[5].IsBuffer()) {
        Napi::TypeError::New(env, "expected (credential, rScalar, memberFp, gardenName, gardenType, nonce)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto cred = info[0].As<Napi::Buffer<uint8_t>>();
    auto rScalar = info[1].As<Napi::Buffer<uint8_t>>();
    auto memberHex = info[2].As<Napi::String>().Utf8Value();
    auto gardenName = info[3].As<Napi::String>().Utf8Value();
    auto gardenType = static_cast<trellis_garden_type_t>(info[4].As<Napi::Number>().Uint32Value());
    auto nonce = info[5].As<Napi::Buffer<uint8_t>>();

    trellis_fingerprint_t memberFp;
    if (!HexToFingerprint(memberHex, memberFp)) {
        Napi::TypeError::New(env, "invalid member fingerprint").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (nonce.Length() < 32) {
        Napi::TypeError::New(env, "nonce must be 32 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (info.Length() < 7 || !info[6].IsObject()) {
        Napi::TypeError::New(env, "expected ownerIdentity as 7th argument").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *ownerWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[6].As<Napi::Object>());
    if (!ownerWrap || !ownerWrap->raw()) {
        Napi::TypeError::New(env, "invalid ownerIdentity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_garden_t *garden = trellis_garden_create(gardenName.c_str(), gardenType, ownerWrap->raw());
    if (!garden) {
        Napi::Error::New(env, "failed to create garden for proof").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    uint8_t proof[128];
    trellis_err_t err = trellis_garden_prove_membership(
        cred.Data(), rScalar.Data(), &memberFp, garden, nonce.Data(), proof);
    trellis_garden_free(garden);

    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("proveMembership failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    return Napi::Buffer<uint8_t>::Copy(env, proof, 128);
}

Napi::Value Protocol::GardenVerifyMembership(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 6 || !info[0].IsBuffer() || !info[1].IsBuffer() ||
        !info[2].IsBuffer() || !info[3].IsBuffer() || !info[4].IsString() ||
        !info[5].IsNumber()) {
        Napi::TypeError::New(env, "expected (ownerEd25519Pk, credential, proof, nonce, gardenName, gardenType)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto ownerPk = info[0].As<Napi::Buffer<uint8_t>>();
    auto cred = info[1].As<Napi::Buffer<uint8_t>>();
    auto proof = info[2].As<Napi::Buffer<uint8_t>>();
    auto nonce = info[3].As<Napi::Buffer<uint8_t>>();
    auto gardenName = info[4].As<Napi::String>().Utf8Value();
    auto gardenType = static_cast<trellis_garden_type_t>(info[5].As<Napi::Number>().Uint32Value());

    if (nonce.Length() < 32) {
        Napi::TypeError::New(env, "nonce must be 32 bytes").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (info.Length() < 7 || !info[6].IsObject()) {
        Napi::TypeError::New(env, "expected ownerIdentity as 7th argument").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    auto *ownerWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[6].As<Napi::Object>());
    if (!ownerWrap || !ownerWrap->raw()) {
        Napi::TypeError::New(env, "invalid ownerIdentity").ThrowAsJavaScriptException();
        return env.Undefined();
    }
    trellis_garden_t *garden = trellis_garden_create(gardenName.c_str(), gardenType, ownerWrap->raw());
    if (!garden) {
        Napi::Error::New(env, "failed to create garden for verification").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_garden_verify_membership_proof(
        garden, ownerPk.Data(), cred.Data(), proof.Data(), nonce.Data());
    trellis_garden_free(garden);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

Napi::Value Protocol::SignMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsObject()) {
        Napi::TypeError::New(env, "expected (msg: object, identity: TrellisIdentity)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto obj = info[0].As<Napi::Object>();
    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));
    msg.version = 1;
    if (obj.Has("type"))
        msg.type = obj.Get("type").As<Napi::Number>().Uint32Value();
    if (obj.Has("flags"))
        msg.flags = obj.Get("flags").As<Napi::Number>().Uint32Value();
    if (obj.Has("sequence"))
        msg.sequence = static_cast<uint64_t>(obj.Get("sequence").As<Napi::Number>().Int64Value());
    if (obj.Has("timestamp"))
        msg.timestamp = static_cast<uint64_t>(obj.Get("timestamp").As<Napi::Number>().Int64Value());
    if (obj.Has("source") && obj.Get("source").IsString()) {
        auto srcHex = obj.Get("source").As<Napi::String>().Utf8Value();
        HexToFingerprint(srcHex, msg.source);
    }
    if (obj.Has("target") && obj.Get("target").IsString()) {
        auto tgtHex = obj.Get("target").As<Napi::String>().Utf8Value();
        HexToFingerprint(tgtHex, msg.target);
    }
    if (obj.Has("payload") && obj.Get("payload").IsBuffer()) {
        auto payload = obj.Get("payload").As<Napi::Buffer<uint8_t>>();
        msg.payload = payload.Data();
        msg.payload_len = static_cast<uint32_t>(payload.Length());
    }

    auto *idWrap = Napi::ObjectWrap<trellis::Identity>::Unwrap(info[1].As<Napi::Object>());
    if (!idWrap || !idWrap->raw()) {
        Napi::TypeError::New(env, "invalid identity object").ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_err_t err = trellis_message_sign(&msg, idWrap->raw());
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("signMessage failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    trellis_buf_t out = {};
    err = trellis_message_serialize(&msg, &out);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("serialize after sign failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    if (!out.data || out.len == 0) {
        trellis_buf_free(&out);
        return Napi::Buffer<uint8_t>::New(env, 0);
    }
    auto buf = Napi::Buffer<uint8_t>::Copy(env, out.data, out.len);
    trellis_buf_free(&out);
    return buf;
}

Napi::Value Protocol::VerifyMessage(const Napi::CallbackInfo& info) {
    auto env = info.Env();
    if (info.Length() < 2 || !info[0].IsBuffer() || !info[1].IsBuffer()) {
        Napi::TypeError::New(env, "expected (signedData: Buffer, publicBundle: Buffer)")
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto signedData = info[0].As<Napi::Buffer<uint8_t>>();
    trellis_message_t msg;
    memset(&msg, 0, sizeof(msg));
    trellis_err_t err = trellis_message_deserialize(signedData.Data(), signedData.Length(), &msg);
    if (err != TRELLIS_OK) {
        Napi::Error::New(env, std::string("deserialize failed: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    auto pubBuf = info[1].As<Napi::Buffer<uint8_t>>();
    trellis_identity_public_t pub;
    err = trellis_identity_public_deserialize(pubBuf.Data(), pubBuf.Length(), &pub);
    if (err != TRELLIS_OK) {
        trellis_message_free(&msg);
        Napi::Error::New(env, std::string("invalid public bundle: ") + trellis_err_str(err))
            .ThrowAsJavaScriptException();
        return env.Undefined();
    }

    err = trellis_message_verify(&msg, &pub);
    trellis_message_free(&msg);
    return Napi::Boolean::New(env, err == TRELLIS_OK);
}

}  // namespace trellis
