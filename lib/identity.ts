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

import { Signature, HandshakeRole, HandshakeState } from './types';

const native = require('../../build/Release/trellis.node');

export class TrellisIdentity {
    private _handle: InstanceType<typeof native.TrellisIdentity>;

    private constructor(handle: InstanceType<typeof native.TrellisIdentity>) {
        this._handle = handle;
    }

    static generate(): TrellisIdentity {
        const handle = native.TrellisIdentity.generate();
        return new TrellisIdentity(handle);
    }

    /** @internal */
    static _fromNative(handle: unknown): TrellisIdentity {
        return new TrellisIdentity(handle as any);
    }

    get fingerprint(): string {
        return this._handle.fingerprint;
    }

    get publicBundle(): Buffer {
        return this._handle.publicBundle;
    }

    sign(data: Buffer): Signature {
        return this._handle.sign(data);
    }

    verify(data: Buffer, signature: Signature): boolean {
        return this._handle.verify(data, signature);
    }

    backupSign(data: Buffer): Buffer {
        return this._handle.backupSign(data);
    }

    backupVerify(data: Buffer, signature: Buffer): boolean {
        return this._handle.backupVerify(data, signature);
    }

    exportIdentity(password: string): Buffer {
        return this._handle.exportIdentity(password);
    }

    static importIdentity(blob: Buffer, password: string): TrellisIdentity {
        const handle = native.TrellisIdentity.importIdentity(blob, password);
        return new TrellisIdentity(handle);
    }

    static splitSecret(
        secret: Buffer, k: number, n: number, fingerprint: string
    ): Buffer[] {
        return native.TrellisIdentity.splitSecret(secret, k, n, fingerprint);
    }

    static reconstructSecret(shares: Buffer[], secretLen: number): Buffer {
        return native.TrellisIdentity.reconstructSecret(shares, secretLen);
    }

    kemKeypair(): { pk: Buffer; sk: Buffer } {
        return this._handle.kemKeypair();
    }

    emergencyRekey(newIdentity: TrellisIdentity): Buffer {
        return this._handle.emergencyRekey((newIdentity as any)._native);
    }

    static verifyRekey(record: Buffer, slhDsaPk: Buffer): string {
        return native.TrellisIdentity.verifyRekey(record, slhDsaPk);
    }

    publicSerialize(): Buffer {
        return this._handle.publicSerialize();
    }

    static publicDeserialize(buf: Buffer): Buffer {
        return native.TrellisIdentity.publicDeserialize(buf);
    }

    static fingerprintFromPublic(publicBundle: Buffer): string {
        return native.TrellisIdentity.fingerprintFromPublic(publicBundle);
    }

    /** @internal */
    get _native(): unknown {
        return this._handle;
    }
}

export function identitySave(identity: TrellisIdentity, path: string): void {
    native.TrellisIdentity.save((identity as any)._native, path);
}

export function identityLoad(path: string): TrellisIdentity {
    const handle = native.TrellisIdentity.load(path);
    return TrellisIdentity._fromNative(handle);
}

export function identityDefaultPath(): string | null {
    return native.TrellisIdentity.defaultPath() ?? null;
}

export class TrellisHandshake {
    private _handle: InstanceType<typeof native.TrellisHandshake>;

    constructor(identity: TrellisIdentity, role: HandshakeRole) {
        this._handle = new native.TrellisHandshake(
            (identity as any)._native, role
        );
    }

    createMsg1(): Buffer {
        return this._handle.createMsg1();
    }

    processMsg1(msg: Buffer): Buffer {
        return this._handle.processMsg1(msg);
    }

    processMsg2(msg: Buffer): Buffer {
        return this._handle.processMsg2(msg);
    }

    processMsg3(msg: Buffer): void {
        this._handle.processMsg3(msg);
    }

    get state(): HandshakeState {
        return this._handle.state;
    }

    sessionKey(): Buffer {
        return this._handle.sessionKey();
    }

    remoteIdentity(): Buffer {
        return this._handle.remoteIdentity();
    }

    remoteEphKem(): { x25519Pk: Buffer; mlKemPk: Buffer } {
        return this._handle.remoteEphKem();
    }

    localEphKem(): { x25519Pk: Buffer; x25519Sk: Buffer; mlKemPk: Buffer; mlKemSk: Buffer } {
        return this._handle.localEphKem();
    }

    /** @internal */
    get _native(): unknown {
        return this._handle;
    }
}
