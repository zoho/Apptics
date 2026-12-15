//
//  APAAAUtil.h
//  JAnalytics
//
//  Created by Saravanan S on 10/11/20.
//  Copyright © 2020 zoho. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface APAAAUtil : NSObject

@property (nonatomic, strong) dispatch_queue_t serialDispatchQueue;
//@property (nonatomic, strong) NSOperationQueue *operationQueue;
@property (nonatomic) BOOL operationinProgress;
@property (nonatomic, strong) NSMutableArray *successblocks;
@property (nonatomic, strong) NSMutableArray *failureblocks;
@property int retryCount;
@property bool shouldMigrate;
/// Set when the server said SESSION_TOKEN_EXPIRED although the local expiry has not passed yet.
@property (atomic) BOOL forceRefresh;

typedef void (^requestSuccessBlock)( NSString * _Nullable token);
typedef void (^requestFailureBlock)(NSError *error);

typedef void (^ apiRequestSuccessBlock)(NSURLResponse *response, id responseObject);
typedef void (^ apiRequestFailureBlock)(NSURLResponse *response, NSError *error);

+ (APAAAUtil* _Nonnull) sharedManager;
+ (APAAAUtil* _Nonnull) sharedManagerForDevice;
+ (APAAAUtil* _Nonnull) sharedManagerForAnonymousUser;
+ (APAAAUtil* _Nonnull) sharedManagerForUser;

- (void) getTokenWithSuccess:(requestSuccessBlock)success;// andFailure:(requestFailureBlock)failure;
/// Token for device/add. Old-to-new SDK migration (JWT doc, "iOS migration"): bearertoken with the signed UUID and
/// "migration: true" returns a token valid for 30 s that only device/add may use, with "migration: true" and the
/// original UUID in its headers. A held migration token is returned here; otherwise a normal fetch, whose migration
/// token (if it comes to that) goes to this caller only.
- (void) getTokenForDeviceAddWithSuccess:(requestSuccessBlock)success;
/// YES while a migration token waits for device/add.
- (BOOL) hasMigrationTokenForDeviceAdd;
/// Ends the device migration's hold on token requests (device/add finished, whatever the outcome).
+ (void) openDeviceMigrationGate;
/// device/add finished a migration: whether its reply carried the device token. Without one, INVALID_UUID is no
/// longer retried as a migration in this launch (that only issued another token-less device/add, every ~20 s);
/// the UUID reset and re-registration recovery runs instead.
+ (void) noteMigrationDeviceAddReturnedToken:(BOOL)gotToken;
- (void) setHeaderFields:(NSMutableURLRequest*) request migrateDevice : (bool) migrate;
- (void) removeRefreshToken;
- (void) removeTokenTime;
- (void) updateToken : (NSString*_Nullable) refresh_token;
- (void) updateToken : (NSString*_Nullable) refresh_token time : (NSNumber* _Nullable) token_time;
- (void) fetchRefreshTokenFromServerWithSuccess :(requestSuccessBlock)success;

/// The server rejected the token as expired (SESSION_TOKEN_EXPIRED). Keeps the session token so the next
/// getTokenWithSuccess: refreshes with it, as the spec asks, instead of resetting with the UUID.
- (void) markTokenExpired;

/// Seconds left of the pause after a fetch gave up on a server error; 0 when a new fetch may start. The request
/// queue waits this long instead of counting each "no token" during the pause as a failed attempt.
- (NSTimeInterval) fetchCooldownRemaining;

/// The device id registered on this server (its device record in the keychain), nil when there is none.
+ (nullable NSString *)registeredDeviceIdForBaseURL:(NSString *)baseURL;

/// Resets internal state (retryCount, operationInProgress, successblocks)
/// for a clean start during DC switch. Call on all 3 singletons before
/// starting the registerDevice flow on the new DC.
- (void) resetStateForDCSwitch;

@end

NS_ASSUME_NONNULL_END
