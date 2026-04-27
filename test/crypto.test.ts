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
import { shake256, hkdfShake256, kmac256, aes256gcmEncrypt, aes256gcmDecrypt } from '../lib/crypto';

describe('shake256', () => {
    it('should hash a known input deterministically', () => {
        const input = Buffer.from('trellis shake256 test');
        const out1 = shake256(input, 64);
        const out2 = shake256(input, 64);
        assert.ok(Buffer.isBuffer(out1));
        assert.strictEqual(out1.length, 64);
        assert.deepStrictEqual(out1, out2);
    });

    it('should produce non-zero output', () => {
        const out = shake256(Buffer.from('data'), 32);
        assert.ok(out.some(b => b !== 0));
    });

    it('should produce different output for different inputs', () => {
        const a = shake256(Buffer.from('input-a'), 32);
        const b = shake256(Buffer.from('input-b'), 32);
        assert.notDeepStrictEqual(a, b);
    });

    it('should support variable output length', () => {
        const short_ = shake256(Buffer.from('test'), 16);
        const long_ = shake256(Buffer.from('test'), 64);
        assert.strictEqual(short_.length, 16);
        assert.strictEqual(long_.length, 64);
    });
});

describe('hkdfShake256', () => {
    it('should derive a key deterministically', () => {
        const ikm = Buffer.from('input key material');
        const salt = Buffer.from('salt');
        const info = Buffer.from('context');
        const k1 = hkdfShake256(ikm, salt, info, 32);
        const k2 = hkdfShake256(ikm, salt, info, 32);
        assert.strictEqual(k1.length, 32);
        assert.deepStrictEqual(k1, k2);
    });

    it('should produce different keys for different salts', () => {
        const ikm = Buffer.from('key material');
        const info = Buffer.from('info');
        const a = hkdfShake256(ikm, Buffer.from('salt-a'), info, 32);
        const b = hkdfShake256(ikm, Buffer.from('salt-b'), info, 32);
        assert.notDeepStrictEqual(a, b);
    });

    it('should produce different keys for different info', () => {
        const ikm = Buffer.from('key material');
        const salt = Buffer.from('salt');
        const a = hkdfShake256(ikm, salt, Buffer.from('info-a'), 32);
        const b = hkdfShake256(ikm, salt, Buffer.from('info-b'), 32);
        assert.notDeepStrictEqual(a, b);
    });
});

describe('kmac256', () => {
    it('should compute a MAC deterministically', () => {
        const key = Buffer.alloc(32, 0xab);
        const data = Buffer.from('message to authenticate');
        const custom = Buffer.from('trellis-mac');
        const m1 = kmac256(key, data, custom, 32);
        const m2 = kmac256(key, data, custom, 32);
        assert.strictEqual(m1.length, 32);
        assert.deepStrictEqual(m1, m2);
    });

    it('should produce different MACs for different keys', () => {
        const data = Buffer.from('same data');
        const custom = Buffer.from('c');
        const a = kmac256(Buffer.alloc(32, 0x01), data, custom, 32);
        const b = kmac256(Buffer.alloc(32, 0x02), data, custom, 32);
        assert.notDeepStrictEqual(a, b);
    });

    it('should produce different MACs for different data', () => {
        const key = Buffer.alloc(32, 0xcd);
        const custom = Buffer.from('c');
        const a = kmac256(key, Buffer.from('data-a'), custom, 32);
        const b = kmac256(key, Buffer.from('data-b'), custom, 32);
        assert.notDeepStrictEqual(a, b);
    });
});

describe('aes256gcm', () => {
    const key = Buffer.alloc(32, 0x42);
    const nonce = Buffer.alloc(12, 0x01);
    const plaintext = Buffer.from('secret message for encryption test');

    it('should encrypt and decrypt roundtrip', () => {
        const { ciphertext, tag } = aes256gcmEncrypt(key, nonce, plaintext);
        assert.ok(Buffer.isBuffer(ciphertext));
        assert.ok(Buffer.isBuffer(tag));
        assert.strictEqual(ciphertext.length, plaintext.length);
        assert.strictEqual(tag.length, 16);

        const decrypted = aes256gcmDecrypt(key, nonce, ciphertext, tag);
        assert.deepStrictEqual(decrypted, plaintext);
    });

    it('should produce ciphertext different from plaintext', () => {
        const { ciphertext } = aes256gcmEncrypt(key, nonce, plaintext);
        assert.notDeepStrictEqual(ciphertext, plaintext);
    });

    it('should detect tampered ciphertext', () => {
        const { ciphertext, tag } = aes256gcmEncrypt(key, nonce, plaintext);
        const tampered = Buffer.from(ciphertext);
        tampered[0] ^= 0xff;
        assert.throws(() => {
            aes256gcmDecrypt(key, nonce, tampered, tag);
        });
    });

    it('should detect tampered tag', () => {
        const { ciphertext, tag } = aes256gcmEncrypt(key, nonce, plaintext);
        const badTag = Buffer.from(tag);
        badTag[0] ^= 0xff;
        assert.throws(() => {
            aes256gcmDecrypt(key, nonce, ciphertext, badTag);
        });
    });

    it('should support additional data', () => {
        const ad = Buffer.from('authenticated header');
        const { ciphertext, tag } = aes256gcmEncrypt(key, nonce, plaintext, ad);
        const decrypted = aes256gcmDecrypt(key, nonce, ciphertext, tag, ad);
        assert.deepStrictEqual(decrypted, plaintext);
    });

    it('should fail with wrong additional data', () => {
        const ad = Buffer.from('correct ad');
        const { ciphertext, tag } = aes256gcmEncrypt(key, nonce, plaintext, ad);
        assert.throws(() => {
            aes256gcmDecrypt(key, nonce, ciphertext, tag, Buffer.from('wrong ad'));
        });
    });
});
