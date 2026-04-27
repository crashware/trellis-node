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

import { TrellisIdentity } from './identity';
import { TrellisMesh } from './mesh';
import { TrellisGossip } from './gossip';
import { HcoChallenge } from './types';

const native = require('../../build/Release/trellis.node');

export class TrellisSybilManager {
    private _handle: InstanceType<typeof native.TrellisSybilManager>;

    constructor() {
        this._handle = new native.TrellisSybilManager();
    }

    checkAdmission(fingerprint: string, publicBundle: Buffer): boolean {
        return this._handle.checkAdmission(fingerprint, publicBundle);
    }

    compositeScore(
        fingerprint: string, latencyMs: number, bandwidth: number, reliability: number
    ): number {
        return this._handle.compositeScore(fingerprint, latencyMs, bandwidth, reliability);
    }

    trustObserve(fingerprint: string, delta: number): void {
        this._handle.trustObserve(fingerprint, delta);
    }

    trustScore(fingerprint: string): number {
        return this._handle.trustScore(fingerprint);
    }

    trustRecompute(): void {
        this._handle.trustRecompute();
    }

    behaviorRecordCircuit(fingerprint: string, completed: boolean): void {
        this._handle.behaviorRecordCircuit(fingerprint, completed);
    }

    behaviorRecordBandwidth(fingerprint: string, claimed: number, measured: number): void {
        this._handle.behaviorRecordBandwidth(fingerprint, claimed, measured);
    }

    behaviorScore(fingerprint: string): number {
        return this._handle.behaviorScore(fingerprint);
    }

    trustAddVouch(vouchBuf: Buffer, voucherPublicBundle: Buffer): void {
        this._handle.trustAddVouch(vouchBuf, voucherPublicBundle);
    }

    behaviorRecordSeen(fingerprint: string, addr: string): void {
        this._handle.behaviorRecordSeen(fingerprint, addr);
    }

    selectHops(mesh: TrellisMesh, excludeFp: string, hopsWanted: number): string[] {
        return this._handle.selectHops((mesh as any)._native, excludeFp, hopsWanted);
    }

    publishVouch(
        gossip: TrellisGossip, voucherFp: string, voucheeFp: string,
        voucherPublicBundle: Buffer,
    ): void {
        this._handle.publishVouch(
            (gossip as any)._native, voucherFp, voucheeFp, voucherPublicBundle);
    }

    subscribeVouches(gossip: TrellisGossip): void {
        this._handle.subscribeVouches((gossip as any)._native);
    }
}

export function vdfCompute(
    fingerprint: string, iterations: number, identity: TrellisIdentity
): Buffer {
    return native.sybil.vdfCompute(fingerprint, iterations, (identity as any)._native);
}

export function vdfVerify(
    fingerprint: string, proofBuf: Buffer, publicBundle: Buffer
): boolean {
    return native.sybil.vdfVerify(fingerprint, proofBuf, publicBundle);
}

export function vdfAgeScore(proofBuf: Buffer): number {
    return native.sybil.vdfAgeScore(proofBuf);
}

export function popPresent(
    identity: TrellisIdentity, verifierFingerprint: string
): Buffer {
    return native.sybil.popPresent((identity as any)._native, verifierFingerprint);
}

export function popVerify(fingerprint: string, credential: Buffer): boolean {
    return native.sybil.popVerify(fingerprint, credential);
}

export function popHasCredential(fingerprint: string): boolean {
    return native.sybil.popHasCredential(fingerprint);
}

export function vouchCreate(
    identity: TrellisIdentity, voucheeFingerprint: string
): Buffer {
    return native.sybil.vouchCreate((identity as any)._native, voucheeFingerprint);
}

export function popStoreCredential(fingerprint: string, credential: Buffer): void {
    native.sybil.popStoreCredential(fingerprint, credential);
}

export function popRegisterPeerPubkey(fingerprint: string, ed25519Pk: Buffer): void {
    native.sybil.popRegisterPeerPubkey(fingerprint, ed25519Pk);
}

export function popRegisterIssuer(issuerFp: string, pubkey: Buffer): void {
    native.sybil.popRegisterIssuer(issuerFp, pubkey);
}

export function popIssuePartial(identity: TrellisIdentity, blindedCommitment: Buffer): Buffer {
    return native.sybil.popIssuePartial((identity as any)._native, blindedCommitment);
}

export function popAggregate(
    blindedCommitment: Buffer,
    rScalar: Buffer,
    skScalar: Buffer,
    partialSigs: Buffer[],
    issuerPubkeys: Buffer[],
    holderIdentity: TrellisIdentity,
): Buffer {
    return native.sybil.popAggregate(
        blindedCommitment, rScalar, skScalar, partialSigs, issuerPubkeys,
        (holderIdentity as any)._native,
    );
}

export function popCreatePresentation(
    cred: Buffer,
    rScalar: Buffer,
    skScalar: Buffer,
    holderId: TrellisIdentity,
    verifierFp: string,
): Buffer {
    return native.sybil.popCreatePresentation(
        cred, rScalar, skScalar, (holderId as any)._native, verifierFp,
    );
}

export function hcoIssue(): HcoChallenge {
    return native.sybil.hcoIssue();
}

export function hcoVerify(challenge: HcoChallenge, response: Buffer): void {
    native.sybil.hcoVerify(challenge, response);
}

export function hcoIsCurrent(fingerprint: string): boolean {
    return native.sybil.hcoIsCurrent(fingerprint);
}

export function hcoFreshness(fingerprint: string): number {
    return native.sybil.hcoFreshness(fingerprint);
}

export const VDF_DEFAULT_ITERS: number = native.sybil.VDF_DEFAULT_ITERS;
export const VDF_MIN_AGE_MS: number = native.sybil.VDF_MIN_AGE_MS;
