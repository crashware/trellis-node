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

import { describe, it } from 'node:test';
import assert from 'node:assert';
import { TrellisIdentity } from '../lib/identity';

describe('TrellisIdentity', () => {
    it('should generate a valid identity', () => {
        const id = TrellisIdentity.generate();
        assert.ok(id.fingerprint);
        assert.strictEqual(id.fingerprint.length, 64);
    });

    it('should produce unique fingerprints', () => {
        const a = TrellisIdentity.generate();
        const b = TrellisIdentity.generate();
        assert.notStrictEqual(a.fingerprint, b.fingerprint);
    });

    it('should serialize public bundle', () => {
        const id = TrellisIdentity.generate();
        const bundle = id.publicBundle;
        assert.ok(Buffer.isBuffer(bundle));
        assert.ok(bundle.length > 0);
    });

    it('should sign and verify', () => {
        const id = TrellisIdentity.generate();
        const msg = Buffer.from('test message');
        const sig = id.sign(msg);

        assert.ok(Buffer.isBuffer(sig.ed25519));
        assert.ok(Buffer.isBuffer(sig.mlDsa));
        assert.strictEqual(sig.ed25519.length, 64);
        assert.strictEqual(sig.mlDsa.length, 4627);

        assert.ok(id.verify(msg, sig));
    });

    it('should fail verification with wrong message', () => {
        const id = TrellisIdentity.generate();
        const sig = id.sign(Buffer.from('original'));
        assert.strictEqual(id.verify(Buffer.from('tampered'), sig), false);
    });

    it('should fail verification with wrong key', () => {
        const id1 = TrellisIdentity.generate();
        const id2 = TrellisIdentity.generate();
        const msg = Buffer.from('test');
        const sig = id1.sign(msg);
        assert.strictEqual(id2.verify(msg, sig), false);
    });

    it('should backup sign and verify', () => {
        const id = TrellisIdentity.generate();
        const data = Buffer.from('backup test message');
        const sig = id.backupSign(data);
        assert.ok(Buffer.isBuffer(sig));
        assert.ok(sig.length > 0);
        assert.ok(id.backupVerify(data, sig));
    });

    it('should fail backup verify with wrong data', () => {
        const id = TrellisIdentity.generate();
        const sig = id.backupSign(Buffer.from('original'));
        assert.strictEqual(id.backupVerify(Buffer.from('tampered'), sig), false);
    });

    it('should export and import identity', () => {
        const id = TrellisIdentity.generate();
        const password = 'test-password-123';
        const blob = id.exportIdentity(password);
        assert.ok(Buffer.isBuffer(blob));
        assert.ok(blob.length > 0);

        const imported = TrellisIdentity.importIdentity(blob, password);
        assert.strictEqual(imported.fingerprint, id.fingerprint);
    });

    it('should fail import with wrong password', () => {
        const id = TrellisIdentity.generate();
        const blob = id.exportIdentity('correct');
        assert.throws(() => {
            TrellisIdentity.importIdentity(blob, 'wrong');
        });
    });

    it('should split and reconstruct a secret', () => {
        const id = TrellisIdentity.generate();
        const secret = Buffer.from('my-secret-data-for-shamir');
        const shares = TrellisIdentity.splitSecret(secret, 2, 3, id.fingerprint);
        assert.strictEqual(shares.length, 3);

        const reconstructed = TrellisIdentity.reconstructSecret(
            [shares[0], shares[2]], secret.length
        );
        assert.deepStrictEqual(reconstructed, secret);
    });

    it('should create and verify emergency rekey', () => {
        const oldId = TrellisIdentity.generate();
        const newId = TrellisIdentity.generate();

        const record = oldId.emergencyRekey(newId);
        assert.ok(Buffer.isBuffer(record));
        assert.ok(record.length > 0);

        const slhDsaPk = oldId.publicBundle.slice(
            32 + 2592 + 32 + 1568, 32 + 2592 + 32 + 1568 + 64
        );
        const newFingerprint = TrellisIdentity.verifyRekey(record, slhDsaPk);
        assert.strictEqual(newFingerprint, newId.fingerprint);
    });
});
