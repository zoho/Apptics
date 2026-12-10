//
//  AppticsFeatureFlags.h
//  AppticsFeatureFlag
//

//  read the same:
//
//      AppticsFeatureFlags.getBoolean("new_checkout", default: false)
//      AppticsFeatureFlags.fetch(force: true, flagKeys: nil) { result in ... }
//
//  The module works only when AppticsConfig.defaultConfig.enableFeatureFlag is true. getsdkconfig's module 21 is the
//  server kill switch. Flags are evaluated after getupdates and getsdkconfig finish at launch, then on user, customer
//  group, data center and consent changes, and when the app returns to the foreground (at most every 5 minutes).
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// How to parse a flag's value.
typedef NS_ENUM(NSInteger, AppticsFeatureFlagType) {
    AppticsFeatureFlagTypeBoolean = 1,
    AppticsFeatureFlagTypeString  = 2,
    AppticsFeatureFlagTypeNumber  = 3,
    AppticsFeatureFlagTypeJSON    = 4
} NS_SWIFT_NAME(FeatureFlagType);

/// One served flag: the variation the server picked for this device.
@interface AppticsFeatureFlag : NSObject

/// The flag key with the server's casing.
@property (readonly, nonatomic, copy) NSString *key;
/// The served variation's name, for example "on" or "variant-b".
@property (readonly, nonatomic, copy) NSString *variation;
/// The served value, always a string; "" means the server could not resolve a variation.
@property (readonly, nonatomic, copy) NSString *value;
@property (readonly, nonatomic) AppticsFeatureFlagType type;

/// Typed readers. Each returns nil on a type mismatch, an empty value or a parse failure.
/// Boolean: exactly "true" / "false".
@property (readonly, nonatomic, nullable) NSNumber *booleanValue;
/// String: as-is, non-empty.
@property (readonly, nonatomic, nullable) NSString *stringValue;
/// Number: decimal parse, as a double.
@property (readonly, nonatomic, nullable) NSNumber *numberValue;
/// JSON: a single JSON object.
@property (readonly, nonatomic, nullable) NSDictionary *jsonObjectValue;
/// JSON: a single JSON array.
@property (readonly, nonatomic, nullable) NSArray *jsonArrayValue;

/// Builds a flag from one `featureflags` entry ({"variation", "value", "type"}). Returns nil for an entry that is not
/// an object or has an unknown type.
- (nullable instancetype)initWithKey:(NSString *)key info:(id)info;
/// The entry in the server's shape.
- (NSDictionary *)dictionaryRepresentation;

- (instancetype)init NS_UNAVAILABLE;

@end

typedef NS_ENUM(NSInteger, AppticsFeatureFlagFetchStatus) {
    /// Evaluated; `changed` says whether the served values changed.
    AppticsFeatureFlagFetchStatusSuccess = 0,
    /// No call was made (or it was held); see `skipReason`.
    AppticsFeatureFlagFetchStatusSkipped,
    /// The call failed; see `errorCode`. The cached flags are kept.
    AppticsFeatureFlagFetchStatusFailure
} NS_SWIFT_NAME(FeatureFlagFetchStatus);

typedef NS_ENUM(NSInteger, AppticsFeatureFlagSkipReason) {
    AppticsFeatureFlagSkipReasonNone = 0,
    /// NOT_INITIALIZED: Apptics hasn't finished loading, or enableFeatureFlag is off.
    AppticsFeatureFlagSkipReasonNotInitialized,
    /// NOT_DUE: inside the minimum interval, the backoff window or the local rate cap.
    AppticsFeatureFlagSkipReasonNotDue,
    /// MODULE_DISABLED: getsdkconfig has not enabled module 21. The cache is still served.
    AppticsFeatureFlagSkipReasonModuleDisabled,
    /// NO_CONSENT: usage tracking is off. Defaults are served; the cache is kept and served again when consent returns.
    AppticsFeatureFlagSkipReasonNoConsent,
    /// ANONYMOUS: no user is set and the identity isn't allowed (pseudo-anonymous without personal-data consent).
    /// Defaults are served; the cache is kept. Setting a user (setCurrentUser) or allowing personal data is enough to
    /// evaluate.
    AppticsFeatureFlagSkipReasonAnonymous,
    /// HELD: data is held for the user's data center; fetched once the hold ends.
    AppticsFeatureFlagSkipReasonHeld,
    /// LOCKED_OUT: the server throttled this device; no calls for 5 minutes.
    AppticsFeatureFlagSkipReasonLockedOut,
    /// STOPPED: a configuration error; no calls until the next launch or data center switch.
    AppticsFeatureFlagSkipReasonStopped
} NS_SWIFT_NAME(FeatureFlagSkipReason);

/// The outcome of a fetch: Success(changed), Skipped(reason) or Failure(errorCode).
NS_SWIFT_NAME(FeatureFlagFetchResult)
@interface AppticsFeatureFlagFetchResult : NSObject
@property (readonly, nonatomic) AppticsFeatureFlagFetchStatus status;
/// Success only: the served values changed.
@property (readonly, nonatomic) BOOL changed;
@property (readonly, nonatomic) AppticsFeatureFlagSkipReason skipReason;
@property (readonly, nonatomic, nullable) NSString *skipReasonName;
/// Failure only: the server's error_code, "ENDPOINT_NOT_FOUND", or nil for a network error.
@property (readonly, nonatomic, nullable) NSString *errorCode;

+ (instancetype)successWithChanged:(BOOL)changed;
+ (instancetype)skippedWithReason:(AppticsFeatureFlagSkipReason)reason;
+ (instancetype)failureWithErrorCode:(nullable NSString *)errorCode;
- (instancetype)init NS_UNAVAILABLE;
@end

/// Told on the main thread when the served flags change.
NS_SWIFT_NAME(FeatureFlagListener)
@protocol AppticsFeatureFlagListener <NSObject>
/// `changedKeys` are the keys (server casing) whose served value was added, changed or removed.
- (void)onFeatureFlagsChanged:(NSSet<NSString *> *)changedKeys NS_SWIFT_NAME(onFeatureFlagsChanged(_:));
@end

typedef void (^AppticsFeatureFlagFetchCallback)(AppticsFeatureFlagFetchResult *result);

@interface AppticsFeatureFlags : NSObject

/// Getters never throw and never block: they read the in-memory cache. Before init, while enableFeatureFlag is off,
/// and while flags aren't allowed (no user set and no identity, or usage tracking off), they return the default.
+ (BOOL)getBoolean:(NSString *)key defaultValue:(BOOL)defaultValue NS_SWIFT_NAME(getBoolean(_:default:));
+ (nullable NSString *)getString:(NSString *)key defaultValue:(nullable NSString *)defaultValue NS_SWIFT_NAME(getString(_:default:));
+ (double)getNumber:(NSString *)key defaultValue:(double)defaultValue NS_SWIFT_NAME(getNumber(_:default:));
+ (nullable NSDictionary *)getJSONObject:(NSString *)key defaultValue:(nullable NSDictionary *)defaultValue NS_SWIFT_NAME(getJSONObject(_:default:));
+ (nullable NSArray *)getJSONArray:(NSString *)key defaultValue:(nullable NSArray *)defaultValue NS_SWIFT_NAME(getJSONArray(_:default:));
/// The served variation's name; nil when the flag is unknown or its value is empty.
+ (nullable NSString *)getVariation:(NSString *)key NS_SWIFT_NAME(getVariation(_:));
/// Every served flag, keyed by the server's casing.
+ (NSDictionary<NSString *, AppticsFeatureFlag *> *)getAll NS_SWIFT_NAME(getAll());

/// Evaluates flags. Not forced, it respects the 5 minute interval. `flagKeys` nil (preferred) evaluates every active
/// flag; a key list merges its answer into the cache. The callback runs on the main thread.
+ (void)fetchWithForce:(BOOL)force
              flagKeys:(nullable NSArray<NSString *> *)flagKeys
              callback:(nullable AppticsFeatureFlagFetchCallback)callback
    NS_SWIFT_NAME(fetch(force:flagKeys:callback:))
    NS_SWIFT_ASYNC_NAME(fetchAwait(force:flagKeys:));
/// fetch(force = false, flagKeys = null, callback).
+ (void)fetch:(nullable AppticsFeatureFlagFetchCallback)callback NS_SWIFT_NAME(fetch(callback:))
    NS_SWIFT_ASYNC_NAME(fetchAwait());

+ (void)addListener:(id<AppticsFeatureFlagListener>)listener NS_SWIFT_NAME(addListener(_:));
+ (void)removeListener:(id<AppticsFeatureFlagListener>)listener NS_SWIFT_NAME(removeListener(_:));

/// Set before Apptics initializes. When on, a fetch for the same context is saved as pending and becomes active at
/// the next cold start, so values don't change while the app runs. A context change (user, group, data center, app
/// version) still applies at once.
@property (class, nonatomic) BOOL activateOnNextLaunch;

@end

NS_ASSUME_NONNULL_END
