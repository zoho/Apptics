//
//  APDBManager.h
//  Apptics
//
//  Created by Saravanan Selvam on 06/01/25.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class APDatabase;

@interface APDBManager : NSObject{

@private
    NSString *logDirectory;
    NSMutableArray *pendingLogEntries;
    
    APDatabase *database;
    
@protected
    NSUInteger saveThreshold;
    NSTimeInterval saveInterval;
    NSTimeInterval maxAge;
    NSTimeInterval deleteInterval;
    BOOL deleteOnEverySave;
    
    BOOL saveTimerSuspended;
    NSUInteger unsavedCount;
    dispatch_time_t unsavedTime;
    dispatch_source_t saveTimer;
    dispatch_time_t lastDeleteTime;
    dispatch_source_t deleteTimer;
}

// Coordinator / DC routing API.
// `shared` returns the instance for the currently active DC (resolved via
// NSUserDefaults key "ap_apptics_activeDC" ?: AppticsConfig.defaultConfig.multipleDC.defaultDC).
// All existing callers keep working unchanged — their reads/writes are
// routed to whichever DC is active at call time.
+ (instancetype)shared;
+ (instancetype)activeInstance;
+ (instancetype)instanceForDC:(NSString *)dc;
// Returns the DC string that [APDBManager shared] would resolve to right now:
// activeDC → defaultDC → @"". Used to capture DC identity before
// async work so stale responses can be detected and discarded.
+ (NSString *)resolveActiveDC;
// DCs for which `apptics-<DC>.sqlite` exists on disk, plus the active DC.
// Used by the flush pipelines to iterate every DC that might have pending
// rows.
+ (NSArray<NSString *> *)allKnownDCs;
+ (void)closeAllConnections;
/// Waits until the database work already queued on every instance has finished, optionally closing each connection
/// (new writes are then parked until the database is reopened when the app becomes active). `completion` runs on
/// the main queue exactly once: when the work is done, or after `timeout` seconds, whichever comes first. Call it
/// before ending a background task or letting the app suspend, so no transaction (and file lock) is left open.
+ (void)quiesceAllConnectionsClosing:(BOOL)close
                             timeout:(NSTimeInterval)timeout
                          completion:(void (^ _Nullable)(void))completion;
// Synchronous barrier on a specific DC's serial queue. Used before flipping
// activeDC on logout / setCurrentUserWithDC so every pending write lands on
// disk before the switch.
+ (void)drainWritesForDC:(NSString *)dc;

// Moves user-collected rows (engagement / non-fatal / console-log / crashes /
// session-info / API-tracking / temp queues (including TEMPHEATMAP) / feedback) from the default-DC
// SQLite slot (apptics.sqlite) into the target DC's slot (apptics-<DC>.sqlite).
// Intended for the FIRST setCurrentUserWithDC call on a fresh install where
// preferUserDCForEngagements is YES and the user's chosen DC differs from
// defaultDC — without this, the pre-login data stays orphaned in the
// default slot and never reaches any server.
//
// Server-pushed config tables (APPUPDATE, RATEUS, REMOTECONFIG, CRITERIAS,
// PARAMETERCONDITIONS, ALLPARAMETER, ALLCONDITION, APPREGVERSIONDETAILS,
// VERSION, DEVICEDETAILS) and per-DC user identity (USERINFO, USERREGCACHE)
// are deliberately NOT migrated — they belong to the source DC's server.
//
// No-ops (returns success=YES) when:
//   - targetDC is empty
//   - defaultDC is unset
//   - targetDC == defaultDC (data already in the correct slot)
//
// completion fires on the main queue once all table copies have been
// attempted. success=YES means the whole migration committed; NO means the
// migration was aborted before any row was deleted from the source (so no
// data loss even on failure).
+ (void)migrateUserDataTablesFromDefaultDCTo:(NSString *)targetDC
                                  completion:(void (^ _Nullable)(BOOL success))completion;

// The DC this instance owns. nil for legacy callers that still reach the
// class before any DC is resolved.
@property (nonatomic, copy, readonly, nullable) NSString *dc;

- (void)setDBDirectory:(NSString*) aDirectory;
- (void)closeDBConnection;
/// Opens the connection again after closeDBConnection (macOS: on wake from sleep). Does nothing if it is open.
- (void)openDatabase;
/// While quitting: waits until the session end's data is archived (call after ending the session, before
/// closeDBConnection; not on the DB queue).
- (void)finishPendingWorkForTermination;
/// Set by finishPendingWorkForTermination: temp-data results are delivered on the DB queue, not the main queue.
@property (atomic, assign) BOOL deliverCompletionsOnDBQueue;

- (bool)openTestDatabase;
- (bool)createTestTable;
- (NSMutableSet*)getAllExpectedTables;
- (void)clearTables : (NSArray*) tableList;
    
- (void)archiveEngagements:(id)queue sessionId : (NSNumber*) sessionId mamId:(NSString * _Nullable)mam anonId : (NSString*) anonid status:(NSNumber *)status;
/// Whether addversion was saved for `version` (APPREGVERSIONDETAILS has its appversionid). Completion on the main queue.
- (void)isAppVersionRegistered:(NSString *)version completion:(void (^)(BOOL registered))completion;
/// Gives `toVersion` the device ids saved for `fromVersion`.
- (void)copyDeviceDetailsFromVersion:(NSString *)fromVersion toVersion:(NSString *)toVersion;
/// Moves crash and engagement rows of `fromVersion` to `toVersion`, so they upload under it.
- (void)moveRowsOfAppVersion:(NSString *)fromVersion toVersion:(NSString *)toVersion;
/// Same as above, but the batch is uploaded under `appVersion` (CFBundleShortVersionString) instead of
/// the running app's version; nil or empty uses the running app's version.
- (void)archiveEngagements:(id)queue sessionId : (NSNumber*) sessionId mamId:(NSString * _Nullable)mam anonId : (NSString*) anonid status:(NSNumber *)status appVersion:(NSString * _Nullable)appVersion;
- (void)getAllHistoricEngagementDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results))completion;
- (void)getListOfHistoricEngagementDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results, NSDictionary* meta))completion;
- (void)deleteRowFromEngagementInfoTableWithSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)updateIssyncingStatus: (bool) status forSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)getEngagementDataForSessionID:(NSNumber*) sessionId completionHandler:(void (^)(NSDictionary * engagementdata))completion;

- (void)archiveNonfatal:(id)queue sessionId : (NSNumber*) sessionId mamId:(NSString * _Nullable)mam anonId : (NSString*) anonid status:(NSNumber *)status;
- (void)getAllHistoricNonfatalDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results))completion;
- (void)getListOfHistoricNonfatalDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results, NSDictionary* meta))completion;
- (void)deleteRowFromNonfatalInfoTableWithSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)updateNonfatalIssyncingStatus: (bool) status forSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)getNonfatalDataForSessionID:(NSNumber*) sessionId completionHandler:(void (^)(NSDictionary * nonfataldata))completion;

- (void)archiveConsoleLog:(id)queue sessionId : (NSNumber*) sessionId mamId:(NSString * _Nullable)mam anonId : (NSString*) anonid status:(NSNumber *)status;
- (void)getAllHistoricConsoleLogDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results))completion;
- (void)getListOfHistoricConsoleLogDataToBeSyncedWithCompletion:(void (^)(NSMutableArray *results, NSDictionary* meta))completion;
- (void)deleteRowFromConsoleLogInfoTableWithSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)updateConsoleLogIssyncingStatus: (bool) status forSessionIDs:(NSArray<NSNumber *> *)sessionIDs;

/// The server answered these rows' upload with an error: count it and back them off (they're kept; only the 7-day
/// purge removes rows that never get through). Rows that are backing off are not selected for upload.
- (void)recordFailedEngagementUploadForSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)recordFailedNonfatalUploadForSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)recordFailedConsoleLogUploadForSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)recordFailedHeatmapUploadForSessionID:(NSNumber *)sessionID;
/// Clears "upload in flight" marks left by an app that was killed mid-upload. Called when the instance is created.
- (void)resetStaleSyncingFlags;
/// The current session's temp rows were marked as sent when read for a live upload that then failed: unmark them
/// so the next live upload, or the session archive, includes them again.
- (void)resetTempEngagementSyncingForSessionID:(NSNumber * _Nullable)sessionID;
- (void)resetTempNonFatalSyncingForSessionID:(NSNumber * _Nullable)sessionID;
- (void)resetTempConsoleLogSyncingForSessionID:(NSNumber * _Nullable)sessionID;
/// Delete info and data rows older than maxtime, or owned by a user not in userIDs, entirely in SQL
/// on the DB queue. Used by the foreground purge so no rows are loaded or filtered on the main thread.
- (void)purgeHistoricEngagementDataUpToTime:(NSNumber *)maxtime keepingUserIDs:(NSArray *)userIDs;
- (void)purgeHistoricNonfatalDataUpToTime:(NSNumber *)maxtime keepingUserIDs:(NSArray *)userIDs;
- (void)purgeHistoricConsoleLogDataUpToTime:(NSNumber *)maxtime keepingUserIDs:(NSArray *)userIDs;
- (void)getConsoleLogDataForSessionID:(NSNumber*) sessionId completionHandler:(void (^)(NSDictionary * consoledata))completion;

- (void)saveAPIInfoToDatabase:(NSDictionary*)APIs;
- (void)fetchDirectAndPatternMatchAPIsWithCompletion:(void (^)(NSMutableDictionary *results))completion;
- (void)deleteRowFromAPITrackingInfoTableWithAPIDs:(NSArray<NSNumber *> *)APIDs;

- (void)saveAppUpdateInfoToDatabase:(NSDictionary*)appUpdate;
- (void)getAppUpdateWithCompletion:(void (^)(NSMutableDictionary *results))completion;
- (void)deleteAllAppUpdateRecords;
    
- (void)saveRateUsInfoToDatabase:(NSDictionary*)rateUsData;
- (void)getRateUsDataWithCompletion:(void (^)(NSMutableDictionary *results))completion;
- (void)deleteAllRateUsRecords;

- (void)saveRemoteConfigInfoToDatabase:(NSDictionary *)data;
- (void)getRemoteConfigDataWithCompletion:(void (^)(NSDictionary *results))completion;
- (void)deleteFromAllRemoteConfigTables;

- (void)saveFeedbackData:(NSDictionary*) feedbackInfo;
- (void)getFeedbackDataWithCompletion:(void (^)(NSMutableArray *results))completion;
- (void)deleteFeedbackDataWithFeedbackId:(NSNumber*)feedbackId;
    
- (void)saveCrashForSessionID:(NSNumber*) sessionID crashInfo:(id) crashInfo version:(NSString*) appversion;
- (void)getCrashCountWithCompletion:(void (^)(NSInteger count))completion;
- (void)getCrashReportIDsWithCompletion:(void (^)(NSArray *iDs, NSArray *crashes, NSDictionary *meta))completion;
- (void)getCrashDataForSessionID:(NSNumber*) sessionId completionHandler:(void (^)(id crashInfo))completion;
- (void)deleteRowFromCrashesTableWithSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)deleteOldCrashesIfNeeded;
- (void)deleteAllCrashes;

- (void)saveDeviceDetails:(NSDictionary*) details;
- (void)saveAppRegVersionDetails:(NSDictionary*) details;
- (NSDictionary *)getMetaForVersion:(NSString *)version;
- (void)fetchAppRegVersionDetailsFor:(NSString *)version completionHandler:(void (^)(NSDictionary * appVersionInfo))completion;
- (void)deleteDetailsByVersion:(NSString *)version;

- (void)saveSessionInfo:(NSDictionary *)sessionInfo;
- (void)updateSessionEndTime:(NSNumber *)endTime forSession: (NSNumber *)startTime;
- (void)getSessionInfo : (NSNumber*) sessionID completionHandler:(void (^)(NSDictionary * sessionInfo))completion;
- (void)getAllSessionStartTimes:(void (^)(NSMutableArray<NSNumber *> * sessions))completion;
- (void)deleteRowsFromSessionInfoTableWithSessionIDs:(NSArray<NSNumber *> *)sessionIDs;
- (void)deleteHistoricSessionData : (NSNumber*) maxtime;

- (void)saveUserInfo : (NSDictionary*) userInfo;
- (void)getUserJSONByUser:(NSString *)user withGroup:(NSString * _Nullable)group status : (Boolean) status completionHandler:(void (^)(NSDictionary * userInfo))completion;

- (void)saveUserRegCache:(NSDictionary *)cacheData;
- (void)fetchUserRegCacheForUser:(NSString *)user group:(NSString * _Nullable)group completionHandler:(void (^)(NSDictionary * _Nullable cacheData))completion;

- (void)insertTempEngagementWithSessionID:(NSNumber *)sessionID
                                  data:(NSData *)data
                                  type:(NSString *)type
                                status:(NSNumber *)status;
-(void) getTempEngagementDataToBeSavedForSessionID : (NSNumber*) sessionID shouldDiscard : (bool) shouldDiscard completionHandler:(void (^)(NSMutableDictionary * sessionData, NSNumber * batchStatus))completion;
- (void)getAllSessionStartTimesFromTempEngagements:(void (^)(NSMutableArray<NSNumber *> * sessions))completion;

- (void)insertTempNonFatalDataWithSessionID:(NSNumber *)sessionID
                                       data:(NSData *)data
                                     status:(NSNumber *)status;
-(void) getTempNonFatalDataToBeSavedForSessionID : (NSNumber*) sessionID shouldDiscard : (bool) shouldDiscard completionHandler:(void (^)(NSMutableArray * nonfatals, NSNumber * batchStatus))completion;
- (void)getAllSessionStartTimesFromTempNonfatals:(void (^)(NSMutableArray<NSNumber *> * sessions))completion;

- (void)insertTempConsoleLogDataWithSessionID:(NSNumber *)sessionID
                                       data:(NSData *)data
                                     status:(NSNumber *)status;
-(void) getTempConsoleLogDataToBeSavedForSessionID : (NSNumber*) sessionID shouldDiscard : (bool) shouldDiscard completionHandler:(void (^)(NSMutableArray * consoleLogs, NSNumber * batchStatus))completion;
- (void)getAllSessionStartTimesFromTempConsoleLogs:(void (^)(NSMutableArray<NSNumber *> * sessions))completion;

- (void)insertTempHeatmapDataWithSessionID:(NSNumber *)sessionID
                                      data:(NSData *)data
                                    status:(NSNumber *)status;
- (void)getTempHeatmapDataForSessionID:(NSNumber *)sessionID
                         markAsSyncing:(BOOL)markAsSyncing
                     completionHandler:(void (^)(NSMutableArray *heatmaps))completion;
- (void)getAllSessionStartTimesFromTempHeatmap:(void (^)(NSMutableArray<NSNumber *> *sessions))completion;
- (void)updateTempHeatmapSyncingStatus:(BOOL)status forSessionID:(NSNumber *)sessionID;
- (void)deleteTempHeatmapDataForSessionID:(NSNumber *)sessionID;

- (void)deleteTempDataWithoutSessionDetails:(NSArray *) sessionIds;

@end

NS_ASSUME_NONNULL_END

