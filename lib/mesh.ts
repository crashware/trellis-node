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

import { PeerInfo, CanaryVerifyResult } from './types';
import { TrellisIdentity } from './identity';

const native = require('../../build/Release/trellis.node');

const DEFAULT_DHT_TIMEOUT_MS = 30000;

function nativeCallback<T>(
    invoke: (cb: (...args: any[]) => void) => void,
    extract: (...args: any[]) => T,
    timeoutMs = DEFAULT_DHT_TIMEOUT_MS,
): Promise<T> {
    return new Promise<T>((resolve, reject) => {
        let settled = false;
        const timer = setTimeout(() => {
            if (!settled) { settled = true; reject(new Error('native callback timed out')); }
        }, timeoutMs);
        try {
            invoke((...args: any[]) => {
                if (settled) return;
                settled = true;
                clearTimeout(timer);
                const err = args[0];
                if (err) reject(err);
                else resolve(extract(...args));
            });
        } catch (err) {
            if (!settled) { settled = true; clearTimeout(timer); reject(err); }
        }
    });
}

export class TrellisMesh {
    private _handle: InstanceType<typeof native.TrellisMesh>;

    constructor(identity: TrellisIdentity) {
        this._handle = new native.TrellisMesh((identity as any)._native);
    }

    /** @internal */
    get _native(): unknown { return this._handle; }

    bootstrap(seedAddr: string): void {
        this._handle.bootstrap(seedAddr);
    }

    store(key: Buffer, value: Buffer): Promise<void> {
        return nativeCallback(
            (cb) => this._handle.store(key, value, cb),
            () => undefined,
        );
    }

    findValue(key: Buffer): Promise<Buffer> {
        return nativeCallback(
            (cb) => this._handle.findValue(key, cb),
            (_err: Error | null, value: Buffer) => value,
        );
    }

    findNode(fingerprint: string): Promise<PeerInfo[]> {
        return nativeCallback(
            (cb) => this._handle.findNode(fingerprint, cb),
            (_err: Error | null, peers: PeerInfo[]) => peers,
        );
    }

    peerCount(): number {
        return this._handle.peerCount();
    }

    storeRedundant(key: Buffer, value: Buffer): Promise<void> {
        return nativeCallback(
            (cb) => this._handle.storeRedundant(key, value, cb),
            () => undefined,
        );
    }

    findValueRedundant(key: Buffer): Promise<Buffer> {
        return nativeCallback(
            (cb) => this._handle.findValueRedundant(key, cb),
            (_err: Error | null, value: Buffer) => value,
        );
    }

    setEclipseCallback(cb: () => void): void {
        this._handle.setEclipseCallback(cb);
    }

    eclipseDetected(): boolean {
        return this._handle.eclipseDetected();
    }

    checkEclipse(): void {
        this._handle.checkEclipse();
    }

    refreshBuckets(): void {
        this._handle.refreshBuckets();
    }

    deaddropCreate(ratchetHandle: Buffer, sharedSecret: Buffer, epochMs?: number): void {
        if (epochMs !== undefined) {
            this._handle.deaddropCreate(ratchetHandle, sharedSecret, epochMs);
        } else {
            this._handle.deaddropCreate(ratchetHandle, sharedSecret);
        }
    }

    deaddropSend(plaintext: Buffer): void {
        this._handle.deaddropSend(plaintext);
    }

    deaddropPoll(): Promise<Buffer | null> {
        return nativeCallback(
            (cb) => this._handle.deaddropPoll(cb),
            (_err: Error | null, data: Buffer | null) => data,
        );
    }

    deaddropFree(): void {
        this._handle.deaddropFree();
    }

    addPeer(peer: PeerInfo): void {
        this._handle.addPeer(peer);
    }

    removePeer(fingerprint: string): void {
        this._handle.removePeer(fingerprint);
    }

    lookupPeer(fingerprint: string): PeerInfo | null {
        return this._handle.lookupPeer(fingerprint);
    }

    lookupAddr(fingerprint: string): string | null {
        return this._handle.lookupAddr(fingerprint);
    }

    updatePeerSeen(fingerprint: string): void {
        this._handle.updatePeerSeen(fingerprint);
    }

    getPeers(maxOut?: number): PeerInfo[] {
        return maxOut !== undefined
            ? this._handle.getPeers(maxOut)
            : this._handle.getPeers();
    }

    findClosest(fingerprint: string, maxOut?: number): PeerInfo[] {
        return maxOut !== undefined
            ? this._handle.findClosest(fingerprint, maxOut)
            : this._handle.findClosest(fingerprint);
    }

    findValueSkad(key: Buffer): Promise<Buffer> {
        return nativeCallback(
            (cb) => this._handle.findValueSkad(key, cb),
            (_err: Error | null, value: Buffer) => value,
        );
    }

    findNodeSkad(fingerprint: string): Promise<PeerInfo[]> {
        return nativeCallback(
            (cb) => this._handle.findNodeSkad(fingerprint, cb),
            (_err: Error | null, peers: PeerInfo[]) => peers,
        );
    }

    pirFindValue(key: Buffer): Promise<Buffer> {
        return nativeCallback(
            (cb) => this._handle.pirFindValue(key, cb),
            (_err: Error | null, value: Buffer) => value,
        );
    }

    pirFindValueSkad(key: Buffer): Promise<Buffer> {
        return nativeCallback(
            (cb) => this._handle.pirFindValueSkad(key, cb),
            (_err: Error | null, value: Buffer) => value,
        );
    }

    canaryDhtKey(fingerprint: string): Buffer {
        return this._handle.canaryDhtKey(fingerprint);
    }

    canarySerialize(identity: TrellisIdentity, statement: string): Buffer {
        return this._handle.canarySerialize((identity as any)._native, statement);
    }

    canaryVerify(data: Buffer, issuerPubkey: Buffer): CanaryVerifyResult {
        return this._handle.canaryVerify(data, issuerPubkey);
    }

    canaryPublish(identity: TrellisIdentity, statement: string): void {
        this._handle.canaryPublish((identity as any)._native, statement);
    }

    canaryFetch(fingerprint: string, nodePubkey: Buffer, timeoutMs = DEFAULT_DHT_TIMEOUT_MS): Promise<{ fingerprint: string | null; isFresh: boolean }> {
        return new Promise((resolve, reject) => {
            let settled = false;
            const timer = setTimeout(() => {
                if (!settled) { settled = true; reject(new Error('canaryFetch timed out')); }
            }, timeoutMs);
            try {
                this._handle.canaryFetch(fingerprint, nodePubkey,
                    (fp: string | null, isFresh: boolean) => {
                        if (settled) return;
                        settled = true;
                        clearTimeout(timer);
                        resolve({ fingerprint: fp, isFresh });
                    },
                );
            } catch (err) {
                if (!settled) { settled = true; clearTimeout(timer); reject(err); }
            }
        });
    }

    canaryCheckPeer(fingerprint: string): void {
        this._handle.canaryCheckPeer(fingerprint);
    }

    canaryRevoke(fingerprint: string): void {
        this._handle.canaryRevoke(fingerprint);
    }

    dhtSetSend(cb: (targetFp: string, data: Buffer) => void): void {
        this._handle.dhtSetSend(cb);
    }

    dhtOnMessage(fromFp: string, data: Buffer): void {
        this._handle.dhtOnMessage(fromFp, data);
    }

    canaryTimerStart(identity: TrellisIdentity, statement: string): void {
        this._handle.canaryTimerStart((identity as any)._native, statement);
    }

    canaryTimerStop(): void {
        this._handle.canaryTimerStop();
    }
}
