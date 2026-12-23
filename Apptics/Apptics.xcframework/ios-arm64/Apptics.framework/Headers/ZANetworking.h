//
//  ZANetworking.h
//  BugReporterTest
//
//  Created by Saravanan Selvam & Girdhar V.C on 27/10/15.
//  Copyright © 2015 Giridhar. All rights reserved.
//

#import <Apptics/Analytics.h>
#import <Apptics/ZAConstants.h>
#import <Apptics/APAAAUtil.h>

NS_ASSUME_NONNULL_BEGIN

/// What to do with stored rows after an upload attempt.
typedef NS_ENUM(NSInteger, APUploadVerdict) {
    /// The server accepted them: delete the rows.
    APUploadVerdictSent,
    /// Nothing reached the server, or it failed for a reason that can pass (no network, timeout, unreadable
    /// response, 401, 429, 5xx, token errors): keep the rows and send them again.
    APUploadVerdictRetry,
    /// The server rejected the data itself: sending it again won't help, so the rows are dropped.
    APUploadVerdictDiscard
};

/// Called once per upload attempt with what came back (nil JSON when the body was not JSON).
typedef void (^APUploadResultHandler)(NSURLResponse * _Nullable response, NSDictionary * _Nullable json, NSError * _Nullable error);

@interface ZANetworking : NSObject <NSURLSessionDelegate>

//@property (nonatomic, strong) NSOperationQueue *operationQueue;
//@property (nonatomic, strong) NSString *baseUrl;
//@property (nonatomic, assign) BOOL isNetrowkReachable;
@property (strong, nonatomic) NSString* dclPfx;
@property (strong, nonatomic) NSString* dclBD;
@property (strong, nonatomic) NSString* is_pfx;
@property (strong, nonatomic) NSString *trackViewUrl;
@property (strong, nonatomic) NSString *apiToken;
@property (strong, nonatomic) NSString *userAgent;

+(ZANetworking*) sharedManager;
-(BOOL) isReachable;
-(BOOL) isApprovedForFlushing;
- (NSString*)setNewDefaultParams;
- (NSString*)setDefaultParams;
- (NSString*)setIdentificationParams : (NSString*) _params userID : (NSString* _Nullable) userId anonID : (NSString* _Nullable) anonid;
- (APAAAUtil*)getAuthindicatorForUserID : (NSString* _Nullable) userId anonID : (NSString* _Nullable) anonid;

//- (void) sendData:(NSDictionary*)payload toUrlPath:(JURLPath) urlPath success:(void (^)(NSURLResponse *response, id responeObject))success failure:(void (^)(NSURLResponse *reponse, NSError *error))failure;
//- (void) sendData:(id)payload toUrlPath:(JURLPath) urlPath success:(void (^)(NSURLResponse *response, id responeObject))success failure:(void (^)(NSURLResponse *reponse, NSError *error))failure;
//-(void) setTimeZone:(NSString*)timeZone;

-(NSString*) getDCFromBaseDomain:(NSString*)BD;

-(void) setBaseDomain:(NSString*)BD forKey : (NSString*) key;

//- (void) flush:(JURLPath)type withData:(NSArray*) dataArray withDeviceInfo:(NSDictionary*)deviceInfo success:(void (^ _Nullable)(NSArray *batch, id responeObject))success failure:(void (^ _Nullable)(NSURLResponse *reponse, NSError *error))failure;

//- (void) flushHistoricData:(JURLPath)type withPayload:(ZAPayloadObject*) payloadObject success:(void (^)(NSArray *batch, id responeObject))success failure:(void (^)(NSURLResponse *reponse, NSError *error))failure;

//- (void) flushHistoricData:(JURLPath)type withPayload:(NSArray*) payloadObject success:(void (^)(NSArray *batch, id responeObject))success failure:(void (^)(NSURLResponse *reponse, NSError *error))failure;

- (NSString*)setNewUrlForType:(NSString*)type andParms:(NSString*)params userID : (NSString*) userID;

- (NSString*)setUrlForType:(NSString*)type apiVersion : (NSString*) apiVersion andParms:(NSString*) params userID: (NSString*) userID;

- (void)POSTWith:(JURLPath )path
         rawBody: (NSData* _Nullable) data parameters:(id _Nullable)parameters
         success:(void (^)(NSURLResponse *response, id responseObject))success
         failure:(void (^)(NSURLResponse *response, NSError *error))failure;

- (void)POSTWith:(JURLPath )path
         rawBody: (NSData* _Nullable) data parameters:(id)parameters
          userID : (NSString* _Nullable) userID success:(void (^)(NSURLResponse *response, id responseObject))success
         failure:(void (^)(NSURLResponse *response, NSError *error))failure;

- (void)POST:(NSString *)URLString
     rawBody: (NSData*) data parameters:(id)parameters
     success:(void (^)(NSURLResponse *response, id responseObject))success
     failure:(void (^)(NSURLResponse *response, NSError *error))failure;

-(NSString*) getBaseUrlForKey : (NSString*) key;
-(NSString*) getBaseUrlForUserID : (NSString*) userID;
- (void)setHTTPHeaderField : (NSMutableURLRequest*) request forPath : (JURLPath) path;
- (void)setHTTPHeaderField : (NSMutableURLRequest*) request forPath : (JURLPath) path aaautils : (APAAAUtil*  _Nullable) aaautils;
+(void) processError : (NSDictionary*) response aaaUtil : (APAAAUtil*) aaautil;

/// The response body as a JSON object, or nil.
+ (nullable NSDictionary *)uploadResponseJSON:(nullable NSData *)data;
/// Decides whether rows from an engagement, non-fatal or log upload are deleted, kept or dropped.
+ (APUploadVerdict)uploadVerdictForResponse:(nullable NSURLResponse *)response json:(nullable NSDictionary *)json error:(nullable NSError *)error;
/// YES when the server is rate limiting the request (URL_ROLLING_THROTTLES_LIMIT_EXCEEDED or another throttle error
/// code). It comes back as HTTP 400 but means "slow down", not "bad data": treat it like 429.
+ (BOOL)isThrottleErrorCode:(nullable NSString *)errorCode;
/// featureflag/evaluate query: deviceid (always), then userid, customergroupid and flagkeys when present (empty, nil
/// and NSNull are left out). Ids are plain, as for getupdates. Values are percent-encoded; commas in flagkeys stay as
/// they are.
+ (NSString *)featureFlagEvaluateQueryWithDeviceId:(nullable NSString *)deviceId
                                            userId:(nullable NSString *)userId
                                   customerGroupId:(nullable id)customerGroupId
                                          flagKeys:(nullable NSString *)flagKeys;
/// Wait before the next attempt after `attempts` uploads the server failed: 1 min, 5 min, 15 min, 1 h, 3 h, 6 h, then
/// 12 h. Rows are still kept; only the 7-day purge removes rows that never get through.
+ (long long)uploadRetryBackoffMillisForAttempt:(NSInteger)attempts;
/// For a retried upload: YES when the server itself answered with an error (5xx, or a body that isn't JSON), so the
/// rows back off before the next attempt. NO when the data never arrived (no network, timeout) or the token or
/// throttling was the problem (401, token error codes, 429, throttle error codes): those are retried on the normal schedule.
+ (BOOL)uploadFailureCountsAgainstData:(nullable NSURLResponse *)response json:(nullable NSDictionary *)json error:(nullable NSError *)error;

// Classifies a server `error_code` against the documented set in ZAEnums.h. Shared so the
// core and FeedbackKit do not keep separate copies. Returns Unrecognised for nil, a non-string,
// or a code the SDK has not been told about.
+(APErrorCodeCategory) categoryForErrorCode : (NSString*) errorCode;

// Short human-readable name for a category, for logs.
+(NSString*) nameForErrorCodeCategory : (APErrorCodeCategory) category;

@end

/// Network bandwidth estimated from the SDK's own requests, without extra traffic: the URLSessionTaskMetrics of
/// each finished request give the bytes it sent or received and how long that took. Requests that moved less than
/// 32 KB are skipped, since their time is mostly latency. An upload is timed from its first byte to the first byte
/// of the reply, so the estimate leans low. Kept as a moving average per network (Wi-Fi, cellular), across launches.
@interface APNetworkBandwidth : NSObject
/// Estimated bandwidth of the current network in kbps; 0 until a large enough transfer has been measured on it.
+ (NSNumber *)currentBandwidthKbps;
@end

@interface NSURLSessionTask (APNetworkBandwidth)
/// -resume, measuring this task for APNetworkBandwidth (iOS 15, macOS 12, tvOS 15, watchOS 8 and later; a task
/// that already has its own delegate isn't measured). For requests to Apptics servers only.
- (void)ap_resumeMeasured;
@end

/// Throttle hints the server reads on retried requests: `attempt` (1-5) for this batch, `firstattempttime` and `lst`,
/// the time of the previous attempt (0 on the first). Kept per batch key across relaunches. An attempt that fails with
/// an unknown host or URL throttling isn't counted: it is rolled back, so the earlier `lst` comes back.
@interface APAttemptHints : NSObject
/// Counts an attempt about to be sent and returns its hints: @{attempt, firstattempttime, lst}.
+ (NSDictionary<NSString *, NSNumber *> *)beginAttemptForKey:(NSString *)key;
/// "attempt=..&firstattempttime=..&lst=.." for `hints`.
+ (NSString *)paramsForHints:(NSDictionary<NSString *, NSNumber *> *)hints;
/// Begins an attempt for `key` and appends its hints to `params` (a query string, possibly empty).
+ (NSString *)params:(nullable NSString *)params byBeginningAttemptForKey:(NSString *)key;
/// Undoes the last attempt for `key` (unknown host, URL throttling).
+ (void)rollbackAttemptForKey:(NSString *)key;
/// Forgets `key`: the batch was sent or discarded.
+ (void)finishAttemptsForKey:(NSString *)key;
/// The one place an attempt's outcome is applied: finished on success, rolled back when the failure isn't counted
/// (see +isUncountedFailure:json:), otherwise kept for the next attempt.
+ (void)completeAttemptForKey:(NSString *)key succeeded:(BOOL)succeeded error:(nullable NSError *)error json:(nullable NSDictionary *)json;
/// YES for an unknown host (DNS) or a URL throttling answer: such an attempt doesn't count.
+ (BOOL)isUncountedFailure:(nullable NSError *)error json:(nullable NSDictionary *)json;
/// "<prefix>_<sessionid of the first row>": the key of a batch of stored rows. Batches are built oldest first, so a
/// retried batch starts with the same row. nil when there is no row.
+ (nullable NSString *)keyWithPrefix:(NSString *)prefix rows:(nullable NSArray *)rows;
/// Settles an upload attempt from its verdict (APUploadVerdict): sent or discarded → finished, retry → kept, or rolled
/// back when the failure isn't counted. Reads the key a background URL session saved when `key` is nil.
+ (void)completeUploadAttemptForKey:(nullable NSString *)key verdict:(NSInteger)verdict error:(nullable NSError *)error json:(nullable NSDictionary *)json;
/// Drops entries not touched for 7 days (batches discarded without a callback).
+ (void)pruneStaleEntries;
@end

NS_ASSUME_NONNULL_END
