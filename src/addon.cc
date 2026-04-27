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

#include <napi.h>

#include "identity.h"
#include "crypto.h"
#include "client.h"
#include "transport.h"
#include "mesh.h"
#include "morph.h"
#include "protocol.h"
#include "greenhouse.h"
#include "dms.h"
#include "sybil.h"
#include "key_transparency.h"
#include "conn_pow.h"
#include "ratchet.h"
#include "treekem.h"
#include "capabilities.h"
#include "extensions.h"
#include "webrtc.h"
#include "router.h"
#include "guard.h"
#include "gossip.h"
#include "nat.h"
#include "topology.h"
#include "exit_relay.h"
#include "incentive.h"
#include "bootstrap.h"
#include "naming.h"
#include "camouflage.h"
#include "mimicry.h"
#include "mux.h"
#include "probe_guard.h"
#include "metrics.h"
#include "mobile_profile.h"
#include "pt.h"
#ifndef __EMSCRIPTEN__
#include "rate_scheduler.h"
#endif

static Napi::Object CreateEnumObject(Napi::Env env,
                                     std::initializer_list<std::pair<const char*, int>> values) {
    auto obj = Napi::Object::New(env);
    for (auto& [name, val] : values) {
        obj.Set(name, Napi::Number::New(env, val));
    }
    return obj;
}

static Napi::Object Init(Napi::Env env, Napi::Object exports) {
    trellis::Identity::Init(env, exports);
    trellis::Handshake::Init(env, exports);
    trellis::Client::Init(env, exports);
    trellis::Crypto::Init(env, exports);
    InitTransportFunctions(env, exports);
    trellis::Mesh::Init(env, exports);
    trellis::Morph::Init(env, exports);
    trellis::Protocol::Init(env, exports);
    trellis::Greenhouse::Init(env, exports);
    trellis::DMS::Init(env, exports);
    trellis::Sybil::Init(env, exports);
    trellis::KeyTransparency::Init(env, exports);
    trellis::ConnPow::Init(env, exports);
    trellis::Ratchet::Init(env, exports);
    trellis::TreeKEM::Init(env, exports);
    trellis::Capabilities::Init(env, exports);
    trellis::Extensions::Init(env, exports);
    trellis::WebRTCSession::Init(env, exports);
    trellis::Router::Init(env, exports);
    trellis::Guard::Init(env, exports);
    trellis::Gossip::Init(env, exports);
    trellis::NAT::Init(env, exports);
    trellis::Topology::Init(env, exports);
    trellis::ExitRelay::Init(env, exports);
    trellis::Incentive::Init(env, exports);
    trellis::Bootstrap::Init(env, exports);
    trellis::Naming::Init(env, exports);
    trellis::Camouflage::Init(env, exports);
    trellis::MimicryProbe::Init(env, exports);
    trellis::Mux::Init(env, exports);
    trellis::ProbeGuard::Init(env, exports);
    trellis::Metrics::Init(env, exports);
    trellis::MobileProfile::Init(env, exports);
    trellis::PT::Init(env, exports);
#ifndef __EMSCRIPTEN__
    trellis::RateScheduler::Init(env, exports);
#endif

    exports.Set("GardenType", CreateEnumObject(env, {
        {"Public",     TRELLIS_GARDEN_PUBLIC},
        {"Private",    TRELLIS_GARDEN_PRIVATE},
        {"Ephemeral",  TRELLIS_GARDEN_EPHEMERAL},
        {"Persistent", TRELLIS_GARDEN_PERSISTENT},
    }));

    exports.Set("TransportMode", CreateEnumObject(env, {
        {"Raw", TRELLIS_TRANSPORT_RAW},
        {"Tls", TRELLIS_TRANSPORT_TLS},
        {"Pt",  TRELLIS_TRANSPORT_PT},
    }));

    exports.Set("RoutingMode", CreateEnumObject(env, {
        {"Direct",    TRELLIS_ROUTE_DIRECT},
        {"Relay",     TRELLIS_ROUTE_RELAY},
        {"Multipath", TRELLIS_ROUTE_MULTIPATH},
        {"Onion",     TRELLIS_ROUTE_ONION},
        {"Auto",      TRELLIS_ROUTE_AUTO},
        {"Adaptive",  TRELLIS_ROUTE_ADAPTIVE},
    }));

    exports.Set("EventType", CreateEnumObject(env, {
        {"Started",              TRELLIS_EV_STARTED},
        {"Stopped",              TRELLIS_EV_STOPPED},
        {"PeerAdded",            TRELLIS_EV_PEER_ADDED},
        {"PeerRemoved",          TRELLIS_EV_PEER_REMOVED},
        {"HandshakeComplete",    TRELLIS_EV_HANDSHAKE_COMPLETE},
        {"Message",              TRELLIS_EV_MESSAGE},
        {"GardenCreated",        TRELLIS_EV_GARDEN_CREATED},
        {"GardenSubscribed",     TRELLIS_EV_GARDEN_SUBSCRIBED},
        {"GardenUnsubscribed",   TRELLIS_EV_GARDEN_UNSUBSCRIBED},
        {"Gossip",               TRELLIS_EV_GOSSIP},
        {"GreenhouseStarted",    TRELLIS_EV_GREENHOUSE_STARTED},
        {"GreenhouseConnection", TRELLIS_EV_GREENHOUSE_CONNECTION},
        {"MorphChanged",         TRELLIS_EV_MORPH_CHANGED},
        {"RoutingChanged",       TRELLIS_EV_ROUTING_CHANGED},
        {"AliasChanged",         TRELLIS_EV_ALIAS_CHANGED},
        {"EclipseDetected",      TRELLIS_EV_ECLIPSE_DETECTED},
    }));

    exports.Set("GreenhouseType", CreateEnumObject(env, {
        {"Persistent",    TRELLIS_GH_PERSISTENT},
        {"Ephemeral",     TRELLIS_GH_EPHEMERAL},
        {"Authenticated", TRELLIS_GH_AUTHENTICATED},
        {"Federated",     TRELLIS_GH_FEDERATED},
    }));

    exports.Set("HandshakeRole", CreateEnumObject(env, {
        {"Initiator", TRELLIS_ROLE_INITIATOR},
        {"Responder", TRELLIS_ROLE_RESPONDER},
    }));

    exports.Set("CamouflageType", CreateEnumObject(env, {
        {"None",    TRELLIS_CAMO_NONE},
        {"Tls13",   TRELLIS_CAMO_TLS13},
        {"Http2",   TRELLIS_CAMO_HTTP2},
        {"Dns",     TRELLIS_CAMO_DNS},
        {"Quic",    TRELLIS_CAMO_QUIC},
        {"RawObfs", TRELLIS_CAMO_RAW_OBFS},
    }));

    exports.Set("version", Napi::String::New(env, trellis_version()));

    return exports;
}

NODE_API_MODULE(trellis, Init)
