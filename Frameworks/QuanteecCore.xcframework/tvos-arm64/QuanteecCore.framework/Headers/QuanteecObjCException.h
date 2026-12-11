//
//  QuanteecObjCException.h
//  Quanteec POC
//
//  Swift cannot catch Objective-C exceptions: an NSException thrown through Swift code always
//  terminates the app. The datachannel_wrapper (djinni) API reports libdatachannel errors that
//  way — for example "Invalid ICE settings from remote SDP" from -[DCPeerConnection
//  setRemoteDescription:] — so every call that can throw must go through this helper.
//
//  It is a static inline function so it needs no separate .m file: it is compiled wherever the
//  header is imported (the app's bridging header here, the framework's umbrella header in the
//  plugin).
//

#ifndef QuanteecObjCException_h
#define QuanteecObjCException_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Runs `block` and returns the Objective-C exception it raised, or nil if it completed normally.
static inline NSException * _Nullable QuanteecCatchObjCException(NS_NOESCAPE void (^block)(void)) {
    @try {
        block();
        return nil;
    } @catch (NSException *exception) {
        return exception;
    }
}

NS_ASSUME_NONNULL_END

#endif /* QuanteecObjCException_h */
