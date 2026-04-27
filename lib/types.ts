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

export enum GardenType {
    Public = 0,
    Private = 1,
    Ephemeral = 2,
    Persistent = 3,
}

export enum TransportMode {
    Raw = 0,
    Tls = 1,
    Pt = 2,
}

/** @deprecated Use TransportMode instead */
export const DisguiseType = TransportMode;
/** @deprecated Use TransportMode instead */
export type DisguiseType = TransportMode;

export enum RoutingMode {
    Direct = 0,
    Relay = 1,
    Multipath = 2,
    Onion = 3,
    Auto = 4,
    Adaptive = 5,
}

export enum EventType {
    Started = 0,
    Stopped = 1,
    PeerAdded = 2,
    PeerRemoved = 3,
    HandshakeComplete = 4,
    Message = 5,
    GardenCreated = 6,
    GardenSubscribed = 7,
    GardenUnsubscribed = 8,
    Gossip = 9,
    GreenhouseStarted = 10,
    GreenhouseConnection = 11,
    MorphChanged = 12,
    RoutingChanged = 13,
    AliasChanged = 14,
    EclipseDetected = 15,
}

export enum HandshakeRole {
    Initiator = 0,
    Responder = 1,
}

export enum HandshakeState {
    Init = 0,
    AwaitingMsg2 = 1,
    AwaitingMsg3 = 2,
    Complete = 3,
}

export enum GreenhouseType {
    Persistent = 0,
    Ephemeral = 1,
    Authenticated = 2,
    Federated = 3,
}

export enum MessageType {
    Alias = 0x0001,
    Lookup = 0x0002,
    Announce = 0x0003,
    Subscribe = 0x0010,
    Unsubscribe = 0x0011,
    Message = 0x0012,
    Permit = 0x0013,
    Revoke = 0x0014,
    Meta = 0x0015,
    Discover = 0x0016,
    Ping = 0x0020,
    Pong = 0x0021,
    FindNode = 0x0022,
    FindValue = 0x0023,
    Store = 0x0024,
    Handshake1 = 0x0030,
    Handshake2 = 0x0031,
    Handshake3 = 0x0032,
    GhDescriptor = 0x0040,
    GhIntroduce = 0x0041,
    GhRendezvousEst = 0x0042,
    GhRendezvousJoin = 0x0043,
    GhRendezvousConn = 0x0044,
    Gossip = 0x0050,
    Relay = 0x0060,
    PeerExchange = 0x0070,
    Onion = 0x0080,
    ExitStream = 0x0081,
    Capabilities = 0x0090,
    BwReceipt = 0x00A0,
    Cover = 0x00FF,
    WebrtcOffer = 0x8001,
    WebrtcAnswer = 0x8002,
    WebrtcIce = 0x8003,
    WebrtcHangup = 0x8004,
    WebrtcRenegotiate = 0x8005,
}

export enum MessageFlags {
    Encrypted = 0x01,
    Compressed = 0x02,
    Urgent = 0x04,
    Relayed = 0x08,
    SealedSender = 0x10,
    MorphBypass = 0x20,
}

export const FINGERPRINT_LEN = 32;
export const ED25519_PK_LEN = 32;
export const ED25519_SIG_LEN = 64;
export const ML_DSA_87_SIG_LEN = 4627;
export const AES256GCM_KEY_LEN = 32;
export const AES256GCM_NONCE_LEN = 12;
export const AES256GCM_TAG_LEN = 16;
export const MSG_HEADER_LEN = 88;

export interface TrellisClientConfig {
    seedAddr?: string;
    listenAddr?: string;
    identityPath?: string;
    transportMode?: TransportMode;
    defaultRouting?: RoutingMode;
    morphMetamorphic?: boolean;
    coverTrafficMs?: number;
    disableDiscovery?: boolean;
    ptBinary?: string;
    ptTransportName?: string;
    ptArgs?: string;
    verifyPeer?: boolean;
    alwaysOnDaemon?: boolean;
    decoyCircuitIntervalMs?: number;
    disableCircuitPool?: boolean;
    msgBatchDelayMs?: number;
    msgBatchMax?: number;
    connPowIterations?: number;
    wireCamouflageType?: number;

    /** Create and attach Tor Proposal 292-style guard set (default: true). */
    guardEnabled?: boolean;
    /** File path for persisting guard state; defaults to identityPath + ".guards". */
    guardPersistPath?: string;
    /** Fragment outgoing frames into fixed-size cells (default: true). */
    morphCellMode?: boolean;
    /** Cell size in bytes when morphCellMode is true (default: 512). */
    morphCellSize?: number;
    /** Disable eclipse detection and Sybil defenses (local testing only). */
    disableSybil?: boolean;
}

export interface GardenInfo {
    name: string;
    type: GardenType;
    memberCount: number;
}

export interface EventData {
    event: EventType;
    peer?: string;
    gardenName?: string;
    data?: Buffer;
    alias?: string;
}

export interface Signature {
    ed25519: Buffer;
    mlDsa: Buffer;
}

export interface MorphConfig {
    metamorphic?: boolean;
    minJitterMs?: number;
    maxJitterMs?: number;
    coverTrafficIntervalMs?: number;
    burstMinChunk?: number;
    burstMaxChunk?: number;
    constantRate?: boolean;
    constantRateIntervalMs?: number;
    constantRateFrameSize?: number;
    cellMode?: boolean;
    cellSize?: number;
    requireConstantRate?: boolean;
    dpEpsilon?: number;
}

export interface MorphInspection {
    encoding: number;
    formatIndex: number;
    frameCount: number;
    magicBytes: Buffer;
}

export interface PeerInfo {
    fingerprint: string;
    addr: string;
    latencyMs: number;
    bandwidth: number;
    reliability: number;
    lastSeen?: number;
    firstSeen?: number;
    quarantined?: boolean;
    greenhouseCapable?: boolean;
    exitCapable?: boolean;
    jurisdiction?: string;
}

export interface CanaryVerifyResult {
    valid: boolean;
    issuedAtMs: number;
    error?: string;
}

export interface HcoChallenge {
    challengeId: Buffer;
    issuedAt: number;
    expiresAt: number;
    payload: Buffer;
}

export interface BloomAddr {
    uri: string;
    fingerprint: string;
}

export interface MessageFields {
    version: number;
    type: number;
    flags: number;
    sequence: number;
    timestamp: number;
    source: string;
    target: string;
    payload?: Buffer;
    signature?: Signature;
}
