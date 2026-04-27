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

#ifndef TRELLIS_NODE_GREENHOUSE_H
#define TRELLIS_NODE_GREENHOUSE_H

#include <napi.h>

extern "C" {
#include <trellis/trellis.h>
}

namespace trellis {

class Greenhouse {
public:
    static void Init(Napi::Env env, Napi::Object exports);

private:
    static Napi::Value ParseBloomAddr(const Napi::CallbackInfo& info);
    static Napi::Value BloomAddrFromFingerprint(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorIsExpired(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorSerialize(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorDeserialize(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorSign(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorVerify(const Napi::CallbackInfo& info);
    static Napi::Value DescriptorKey(const Napi::CallbackInfo& info);
    static Napi::Value Connect(const Napi::CallbackInfo& info);
    static Napi::Value ConnectWithRouter(const Napi::CallbackInfo& info);
    static Napi::Value DispatchMsg(const Napi::CallbackInfo& info);
    static Napi::Value RendezvousConnPair(const Napi::CallbackInfo& info);
};

class GreenhouseService : public Napi::ObjectWrap<GreenhouseService> {
public:
    static void Init(Napi::Env env, Napi::Object exports);

    GreenhouseService(const Napi::CallbackInfo& info);
    ~GreenhouseService();

    trellis_greenhouse_t* Raw() const { return gh_; }

private:
    static Napi::FunctionReference constructor_;

    Napi::Value Start(const Napi::CallbackInfo& info);
    Napi::Value StartWithLoop(const Napi::CallbackInfo& info);
    Napi::Value Stop(const Napi::CallbackInfo& info);
    Napi::Value GetAddress(const Napi::CallbackInfo& info);
    Napi::Value AclAdd(const Napi::CallbackInfo& info);
    Napi::Value AclRemove(const Napi::CallbackInfo& info);
    Napi::Value SetFederation(const Napi::CallbackInfo& info);
    Napi::Value SetRouter(const Napi::CallbackInfo& info);

    static void OnConnection(trellis_conn_t* conn,
                             const trellis_fingerprint_t* client,
                             void* ctx);

    trellis_greenhouse_t* gh_;
    Napi::ObjectReference identity_ref_;
    Napi::ObjectReference mesh_ref_;
    Napi::ThreadSafeFunction conn_tsfn_;
};

class Surb : public Napi::ObjectWrap<Surb> {
public:
    static void Init(Napi::Env env, Napi::Object exports);
    static Napi::Object WrapRaw(Napi::Env env, trellis_surb_t *raw);
    Surb(const Napi::CallbackInfo& info);
    ~Surb();
    trellis_surb_t* raw() { return surb_; }

private:
    static Napi::FunctionReference constructor_;
    trellis_surb_t* surb_;

    static Napi::Value Build(const Napi::CallbackInfo& info);
    Napi::Value Serialize(const Napi::CallbackInfo& info);
    Napi::Value Reply(const Napi::CallbackInfo& info);
    Napi::Value DecryptReply(const Napi::CallbackInfo& info);
    Napi::Value IsUsed(const Napi::CallbackInfo& info);
    Napi::Value EntryHop(const Napi::CallbackInfo& info);
    Napi::Value RvFingerprint(const Napi::CallbackInfo& info);
};

class GreenhouseReverseProxy : public Napi::ObjectWrap<GreenhouseReverseProxy> {
public:
    static void Init(Napi::Env env, Napi::Object exports);

    GreenhouseReverseProxy(const Napi::CallbackInfo& info);
    ~GreenhouseReverseProxy();

private:
    static Napi::FunctionReference constructor_;

    Napi::Value Start(const Napi::CallbackInfo& info);
    Napi::Value Stop(const Napi::CallbackInfo& info);

    trellis_reverse_proxy_t* rp_;
    Napi::ObjectReference gh_ref_;
};

class Rendezvous : public Napi::ObjectWrap<Rendezvous> {
public:
    static void Init(Napi::Env env, Napi::Object exports);
    Rendezvous(const Napi::CallbackInfo& info);
    ~Rendezvous();

private:
    static Napi::FunctionReference constructor_;
    Napi::Value Establish(const Napi::CallbackInfo& info);
    Napi::Value Join(const Napi::CallbackInfo& info);
    Napi::Value Bridge(const Napi::CallbackInfo& info);
    void Destroy(const Napi::CallbackInfo& info);
    trellis_rendezvous_t* rv_;
};

class Onion : public Napi::ObjectWrap<Onion> {
public:
    static void Init(Napi::Env env, Napi::Object exports);

    Onion(const Napi::CallbackInfo& info);
    ~Onion();

private:
    static Napi::FunctionReference constructor_;

    Napi::Value AddHop(const Napi::CallbackInfo& info);
    Napi::Value Wrap(const Napi::CallbackInfo& info);
    static Napi::Value Peel(const Napi::CallbackInfo& info);

    trellis_onion_circuit_t* circuit_;
};

}  // namespace trellis

#endif
