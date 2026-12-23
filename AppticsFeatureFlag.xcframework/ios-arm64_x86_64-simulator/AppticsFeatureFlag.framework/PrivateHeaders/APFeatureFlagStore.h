//
//  APFeatureFlagStore.h
//  AppticsFeatureFlag
//
//  Internal (private header). The persisted cache of the last successful evaluate and the rules for applying a new
//

#import <Foundation/Foundation.h>

@class AppticsFeatureFlag;

NS_ASSUME_NONNULL_BEGIN

/// What a request was built for: dc, apid, mapid, appversionid, userid, customergroupid ("" when missing).
@interface APFeatureFlagContext : NSObject
@property (readonly, nonatomic, copy) NSDictionary<NSString *, NSString *> *values;
- (instancetype)initWithValues:(NSDictionary<NSString *, NSString *> *)values;
/// Same apid and mapid (same project and mode).
- (BOOL)isSameProjectAs:(nullable APFeatureFlagContext *)other;
/// Same dc, userid and customergroupid (flags fetched for this user, group and data center).
- (BOOL)isSameIdentityAs:(nullable APFeatureFlagContext *)other;
- (BOOL)isEqualToContext:(nullable APFeatureFlagContext *)other;
@end

/// A saved flag set: the context it was fetched for, when the last full fetch for it ran, and the flags by lowercased key.
@interface APFeatureFlagSnapshot : NSObject
@property (readonly, nonatomic, nullable) APFeatureFlagContext *context;
@property (readonly, nonatomic, nullable) NSDate *fetchedAt;
@property (readonly, nonatomic, copy) NSDictionary<NSString *, AppticsFeatureFlag *> *flags;
@end

@interface APFeatureFlagStore : NSObject

/// The flags the getters serve.
@property (readonly, nonatomic) APFeatureFlagSnapshot *active;
/// activateOnNextLaunch: an answer waiting for the next cold start.
@property (readonly, nonatomic, nullable) APFeatureFlagSnapshot *pending;

- (instancetype)initWithFileURL:(NSURL *)fileURL;

/// Cold start: loads the file and makes a pending set active. Flags saved for another user, customer group or data
/// center than `currentContext` are dropped, so one user's flags are never served to another.
- (void)loadActivatingPending:(BOOL)activatePending currentContext:(nullable APFeatureFlagContext *)currentContext;

/// Saves a successful answer. `requestedKeys` nil = full fetch. Returns the keys (server casing) whose served value
/// changed; empty when the answer was saved as pending.
- (NSSet<NSString *> *)applyFlags:(NSDictionary *)featureflags
                    requestedKeys:(nullable NSArray<NSString *> *)requestedKeys
                          context:(APFeatureFlagContext *)context
             activateOnNextLaunch:(BOOL)activateOnNextLaunch
                              now:(NSDate *)now;

/// Drops everything and deletes the file (user change, consent revoked, anonymous). Returns the keys that were served.
- (NSSet<NSString *> *)clear;

+ (NSDictionary<NSString *, AppticsFeatureFlag *> *)parseFlags:(NSDictionary *)featureflags;

@end

/// What a failed evaluate leads to.
typedef NS_ENUM(NSInteger, APFeatureFlagErrorAction) {
    /// Network error, timeout, OTHER_EXCEPTION, INVALID_DEVICEID, 5xx, anything unknown: retry with backoff (30 s → 15 min).
    APFeatureFlagErrorActionBackoff = 0,
    /// SESSION_TOKEN_EXPIRED: refresh the token and retry once.
    APFeatureFlagErrorActionRefreshToken,
    /// Throttled (HTTP 429 or a *THROTTLE* code): no calls for 5 minutes.
    APFeatureFlagErrorActionLockout,
    /// A configuration error (INVALID_API_KEY, INVALID_PROJECTID, INVALID_PLATFORM, INVALID_PARAM, INVALID_DATA,
    /// ENDPOINT_NOT_FOUND, …): no calls until the next launch or data center switch.
    APFeatureFlagErrorActionStop
};

/// The evaluate failure rules, kept pure so they can be tested.
@interface APFeatureFlagErrorPolicy : NSObject
/// The error code to report: the body's error_code, or ENDPOINT_NOT_FOUND for an HTTP 404 or a non-JSON 200 page.
+ (nullable NSString *)errorCodeForBody:(nullable NSDictionary *)body status:(NSInteger)status notJSON:(BOOL)notJSON;
/// `tokenRetried`: the request already refreshed its token once (a second expiry backs off).
+ (APFeatureFlagErrorAction)actionForErrorCode:(nullable NSString *)errorCode status:(NSInteger)status tokenRetried:(BOOL)tokenRetried;
@end

NS_ASSUME_NONNULL_END
