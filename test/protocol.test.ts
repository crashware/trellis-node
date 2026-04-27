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
import { serializeMessage, deserializeMessage, createGarden, sealSender, gardenIssueCredential } from '../lib/protocol';
import { TrellisIdentity } from '../lib/identity';
import { GardenType } from '../lib/types';

describe('Message serialization', () => {
    it('should serialize and deserialize a message', () => {
        const msg = {
            version: 1,
            type: 0x0012,
            flags: 0x01,
            sequence: 42,
            timestamp: Date.now(),
            source: '00'.repeat(32),
            target: 'ff'.repeat(32),
            payload: Buffer.from('hello garden'),
        };

        const buf = serializeMessage(msg);
        assert.ok(Buffer.isBuffer(buf));
        assert.ok(buf.length > 0);

        const decoded = deserializeMessage(buf);
        assert.strictEqual(decoded.version, msg.version);
        assert.strictEqual(decoded.type, msg.type);
        assert.strictEqual(decoded.flags, msg.flags);
        assert.strictEqual(decoded.sequence, msg.sequence);
        assert.strictEqual(decoded.source, msg.source);
        assert.strictEqual(decoded.target, msg.target);
    });

    it('should preserve payload through roundtrip', () => {
        const payload = Buffer.from('roundtrip payload test');
        const msg = {
            version: 1,
            type: 0x0012,
            flags: 0,
            sequence: 1,
            timestamp: Date.now(),
            source: 'aa'.repeat(32),
            target: 'bb'.repeat(32),
            payload,
        };

        const buf = serializeMessage(msg);
        const decoded = deserializeMessage(buf);
        assert.ok(decoded.payload);
        assert.deepStrictEqual(decoded.payload, payload);
    });

    it('should handle message without payload', () => {
        const msg = {
            version: 1,
            type: 0x0020,
            flags: 0,
            sequence: 0,
            timestamp: Date.now(),
            source: '00'.repeat(32),
            target: '00'.repeat(32),
        };

        const buf = serializeMessage(msg);
        const decoded = deserializeMessage(buf);
        assert.strictEqual(decoded.type, 0x0020);
    });
});

describe('Garden creation', () => {
    it('should create a public garden', () => {
        const id = TrellisIdentity.generate();
        const garden = createGarden('general', GardenType.Public, id);
        assert.strictEqual(garden.name, 'general');
        assert.strictEqual(garden.type, GardenType.Public);
        assert.strictEqual(garden.memberCount, 1);
    });

    it('should create a private garden', () => {
        const id = TrellisIdentity.generate();
        const garden = createGarden('secret', GardenType.Private, id);
        assert.strictEqual(garden.name, 'secret');
        assert.strictEqual(garden.type, GardenType.Private);
    });

    it('should create an ephemeral garden', () => {
        const id = TrellisIdentity.generate();
        const garden = createGarden('temp', GardenType.Ephemeral, id);
        assert.strictEqual(garden.type, GardenType.Ephemeral);
    });

    it('should create a persistent garden', () => {
        const id = TrellisIdentity.generate();
        const garden = createGarden('archive', GardenType.Persistent, id);
        assert.strictEqual(garden.type, GardenType.Persistent);
    });
});

describe('Sealed Sender', () => {
    it('should produce a sealed prefix buffer', () => {
        const sender = TrellisIdentity.generate();
        const recipient = TrellisIdentity.generate();

        const msg = {
            version: 1,
            type: 0x0012,
            flags: 0,
            sequence: 1,
            timestamp: Date.now(),
            source: sender.fingerprint,
            target: recipient.fingerprint,
        };

        const sealedPrefix = sealSender(msg, recipient.publicBundle);
        assert.ok(Buffer.isBuffer(sealedPrefix));
        assert.ok(sealedPrefix.length > 0);
    });
});

describe('Anonymous Garden Credentials', () => {
    it('should issue a credential', () => {
        const owner = TrellisIdentity.generate();
        const member = TrellisIdentity.generate();
        const cred = gardenIssueCredential(
            'test-garden', GardenType.Private, owner, member.fingerprint
        );
        assert.ok(Buffer.isBuffer(cred.credential));
        assert.strictEqual(cred.credential.length, 96);
        assert.ok(Buffer.isBuffer(cred.rScalar));
        assert.strictEqual(cred.rScalar.length, 32);
    });
});
