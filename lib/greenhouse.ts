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

import { BloomAddr, PeerInfo } from './types';
import { TrellisIdentity } from './identity';
import { TrellisMesh } from './mesh';
import { TrellisConnection } from './transport';
import type { KemKeypair } from './crypto';

const native = require('../../build/Release/trellis.node');

export function bloomAddrFromFingerprint(fingerprint: string): BloomAddr {
    return native.greenhouse.bloomAddrFromFingerprint(fingerprint);
}

export function bloomAddrParse(uri: string): BloomAddr {
    return native.greenhouse.bloomAddrParse(uri);
}

export function descriptorIsExpired(expiresAtMs: number): boolean {
    return native.greenhouse.descriptorIsExpired(expiresAtMs);
}

export function descriptorSerialize(descriptorBuf: Buffer): Buffer {
    return native.greenhouse.descriptorSerialize(descriptorBuf);
}

export function descriptorDeserialize(buf: Buffer): Buffer {
    return native.greenhouse.descriptorDeserialize(buf);
}

export function descriptorSign(descriptorBuf: Buffer, identity: TrellisIdentity): Buffer {
    return native.greenhouse.descriptorSign(descriptorBuf, (identity as any)._native);
}

export function descriptorVerify(descriptorBuf: Buffer): boolean {
    return native.greenhouse.descriptorVerify(descriptorBuf);
}

export function descriptorKey(fingerprint: string): Buffer {
    return native.greenhouse.descriptorKey(fingerprint);
}

export function greenhouseConnect(
    mesh: TrellisMesh,
    bloomUri: string,
    timeoutMs = 60000,
): Promise<Buffer> {
    return new Promise((resolve, reject) => {
        let settled = false;
        const timer = setTimeout(() => {
            if (!settled) { settled = true; reject(new Error('greenhouse connect timed out')); }
        }, timeoutMs);
        try {
            native.greenhouse.connect(
                (mesh as any)._native,
                bloomUri,
                (err: Error | null, connHandle: Buffer | null) => {
                    if (settled) return;
                    settled = true;
                    clearTimeout(timer);
                    if (err) reject(err);
                    else if (!connHandle) reject(new Error('greenhouse connect returned null handle'));
                    else resolve(connHandle);
                },
            );
        } catch (err) {
            if (!settled) { settled = true; clearTimeout(timer); reject(err); }
        }
    });
}

export function greenhouseConnectWithRouter(
    mesh: TrellisMesh,
    router: { _native: unknown },
    bloomUri: string,
    timeoutMs = 60000,
): Promise<Buffer> {
    return new Promise((resolve, reject) => {
        let settled = false;
        const timer = setTimeout(() => {
            if (!settled) { settled = true; reject(new Error('greenhouse connect timed out')); }
        }, timeoutMs);
        try {
            native.greenhouse.connectWithRouter(
                (mesh as any)._native,
                (router as any)._native,
                bloomUri,
                (err: Error | null, connHandle: Buffer | null) => {
                    if (settled) return;
                    settled = true;
                    clearTimeout(timer);
                    if (err) reject(err);
                    else if (!connHandle) reject(new Error('greenhouse connect returned null handle'));
                    else resolve(connHandle);
                },
            );
        } catch (err) {
            if (!settled) { settled = true; clearTimeout(timer); reject(err); }
        }
    });
}

export function greenhouseDispatchMsg(serializedMsg: Buffer): void {
    native.greenhouse.dispatchMsg(serializedMsg);
}

export function rendezvousConnPair(): { a: TrellisConnection; b: TrellisConnection } {
    const pair = native.greenhouse.rendezvousConnPair();
    return {
        a: new TrellisConnection(pair.a),
        b: new TrellisConnection(pair.b),
    };
}

export class TrellisGreenhouse {
    private _handle: InstanceType<typeof native.TrellisGreenhouse>;

    constructor(identity: TrellisIdentity, mesh: TrellisMesh) {
        this._handle = new native.TrellisGreenhouse(
            (identity as any)._native,
            (mesh as any)._handle,
        );
    }

    start(): void {
        this._handle.start();
    }

    startWithLoop(): void {
        this._handle.startWithLoop();
    }

    stop(): void {
        this._handle.stop();
    }

    get address(): string {
        return this._handle.address();
    }

    aclAdd(fingerprint: string): void { this._handle.aclAdd(fingerprint); }
    aclRemove(fingerprint: string): void { this._handle.aclRemove(fingerprint); }

    setFederation(share: Buffer, shareIdx: number, threshold: number, total: number, peerFps: string[]): void {
        this._handle.setFederation(share, shareIdx, threshold, total, peerFps);
    }

    setRouter(router: { _native: unknown }): void {
        this._handle.setRouter((router as any)._native);
    }

    /** @internal */
    get _native(): unknown {
        return this._handle;
    }
}

export class TrellisSurb {
    private _handle: InstanceType<typeof native.TrellisSurb>;

    constructor(serializedSurb: Buffer) {
        this._handle = new native.TrellisSurb(serializedSurb);
    }

    static build(
        rvFingerprint: string,
        rvIdentityBuf: Buffer,
        hops: PeerInfo[],
    ): TrellisSurb {
        const raw = native.TrellisSurb.build(rvFingerprint, rvIdentityBuf, hops);
        const wrapper = Object.create(TrellisSurb.prototype) as TrellisSurb;
        (wrapper as any)._handle = raw;
        return wrapper;
    }

    serialize(): Buffer {
        return this._handle.serialize();
    }

    reply(data: Buffer): Buffer {
        return this._handle.reply(data);
    }

    decryptReply(sealed: Buffer): Buffer {
        return this._handle.decryptReply(sealed);
    }

    get isUsed(): boolean {
        return this._handle.isUsed;
    }

    get entryHop(): string | undefined {
        return this._handle.entryHop;
    }

    get rvFingerprint(): string | undefined {
        return this._handle.rvFingerprint;
    }
}

export class TrellisReverseProxy {
    private _handle: InstanceType<typeof native.TrellisReverseProxy>;

    constructor(greenhouse: TrellisGreenhouse, backendAddr: string) {
        this._handle = new native.TrellisReverseProxy(
            (greenhouse as any)._native,
            backendAddr,
        );
    }

    start(): void {
        this._handle.start();
    }

    stop(): void {
        this._handle.stop();
    }
}

export class TrellisRendezvous {
    private _handle: InstanceType<typeof native.TrellisRendezvous>;

    constructor() { this._handle = new native.TrellisRendezvous(); }
    establish(): Buffer { return this._handle.establish(); }
    join(cookie: Buffer): void { this._handle.join(cookie); }
    bridge(): void { this._handle.bridge(); }
    destroy(): void { this._handle.destroy(); }
}

export interface OnionPeelResult {
    data: Buffer;
    nextHop: string;
}

export class TrellisOnion {
    private _handle: InstanceType<typeof native.TrellisOnion>;

    constructor(hopCount: number) {
        this._handle = new native.TrellisOnion(hopCount);
    }

    addHop(relayFp: string, x25519Pk: Buffer, mlKemPk: Buffer): void {
        this._handle.addHop(relayFp, x25519Pk, mlKemPk);
    }

    wrap(data: Buffer): Buffer {
        return this._handle.wrap(data);
    }

    static peel(keypair: KemKeypair, data: Buffer): OnionPeelResult {
        return native.TrellisOnion.peel(keypair, data);
    }
}
