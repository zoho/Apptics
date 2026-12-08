//
//  ZAGlobalQueue.h
//  JAnalytics
//
//  Created by Giridhar on 09/02/17.
//  Copyright © 2017 zoho. All rights reserved.
//


// This singleton queue contains all the arrays that needs to be accessed globally.
// This is put in a single file to minimize singletons later on
// Ideally, JAnalytics.h and this file will be the only singletons needed
// In the current pattern, every ZAObject would need to be a singleton in-order to follow a global mutable state for tracking data
// Please use this if there's a new data set you want to keep track of

#import <Foundation/Foundation.h>
#import <Apptics/ZASession.h>
#import <Apptics/ZAEnums.h>
#import <Apptics/ZAEngagementsUploadOperation.h>
#import <Apptics/ZANonFatalsUploadOperation.h>
#import <Apptics/ZAConsoleLogsUploadOperation.h>

#import <Apptics/ZAAppupdatePopupInfo.h>

#import <Apptics/ZAScreenObject.h>

NS_ASSUME_NONNULL_BEGIN
@class APTimerManager;

#define maxDataRetentionTime ((24 * 60 * 60 * 1000) * 7)

@interface ZAGlobalQueue : NSObject

//@property (strong,nonatomic) NSMutableArray *screensQueue, *sessionsQueue, *eventsQueue, *nonfatalQueue, *apisQueue, *remoteconfigQueue, *rateusQueue, *appupdatePopupQueue, *appupdateDetailQueue, *crosspromoQueue, *consoleLogsQueue;
@property (strong,nonatomic) NSMutableArray *eventsQueue;

@property (nonatomic) long long dataSize;
@property (nonatomic) long long nonfatalDataSize;
@property (nonatomic) long long logsDataSize;
@property (strong,nonatomic) ZASession *currentSession;

@property (strong,nonatomic) ZAScreenObject * _Nullable currentScreen;

//@property (strong,nonatomic) ZAAppupdatePopupInfo * _Nullable currentAppupdatePopup;

@property (nonatomic, strong) NSOperationQueue *operationQueue;
@property (nonatomic, strong) NSOperationQueue *bgOperationQueue;

@property (strong,nonatomic) NSNumber *prevENGFlushTime;
@property (strong,nonatomic) NSNumber *prevNFFlushTime;
@property (strong,nonatomic) NSNumber *prevRLFlushTime;
//Debug API variable
@property (nonatomic, strong) NSString * argumentDebug;
@property (nonatomic, strong) APTimerManager * timerManager;
//ScreenTracking Timestamp
@property (nonatomic, strong) NSMutableDictionary<NSNumber*, NSString*> *screenTimestamps;


typedef void (^bgEngagementRequestSuccessBlock)(void);
typedef void (^bgNonFatalRequestSuccessBlock)(void);
typedef void (^bgConsoleLogsRequestSuccessBlock)(void);

+ (ZAGlobalQueue*) sharedQueue;
+ (NSNumber*) sessionStartTime;
+ (NSNumber*) sessionStatus;
- (void) refreshCrashSessionStatus;
+ (NSString*) currentScreenName;

- (void)setTimestamp:(NSNumber *)timestamp forScreenName:(NSString *)screenName;
- (nullable NSString *)screenNameForTimestamp:(NSNumber *)timestamp;
- (void)removeScreenNameForTimestamp:(NSNumber *)timestamp;




- (void) addToNonfatalQueue:(id)errorObject;
- (void) addToQueue:(ZAObject*)object;
- (void) addLogsToQueue:(ZAObject*)object;
- (void) removeAllData;
- (void) removeConsoleLogsData;
- (void) removeNonFatalData;

- (void) purgeHistoricEngagementsData;
- (void) purgeHistoricNonFatalsData;
- (void) purgeHistoricConsoleLogsData;

- (void) flushHistoricEngagementsDataToServer;
/// Queue a flush when the request queue can take it (foreground, queue enabled). NO means the caller sends directly.
- (BOOL) enqueueEngagementFlushIfPossible;
- (BOOL) enqueueNonFatalFlushIfPossible;
- (BOOL) enqueueConsoleLogFlushIfPossible;
- (void) flushHistoricDataToServerisBG : (BOOL) isBg completionBlock:(bgEngagementRequestSuccessBlock)success;

- (void) flushHistoricNonFatalsDataToServer;
- (void) flushNonFatalsToServerisBG : (BOOL) isBg completionBlock:(bgNonFatalRequestSuccessBlock)success;

- (void) flushHistoricConsoleLogsDataToServer;
- (void) flushConsoleLogsToServerisBG : (BOOL) isBg completionBlock:(bgConsoleLogsRequestSuccessBlock)success;

- (void) sendEngagementDataFromQueueWithSuccess:(bgEngagementRequestSuccessBlock)success;
- (void) sendNonFatalDataFromQueueCompletionBlock:(bgNonFatalRequestSuccessBlock)success;
- (void) sendConsoleLogDataFromQueueCompletionBlock:(bgConsoleLogsRequestSuccessBlock)success;

- (void) dispatchOnNetworkQueue:(void (^)(void))dispatchBlock;

- (void) trackViewEnter:(NSString*) screenName;
- (void) trackViewExit:(NSString*) screenName;
- (void) startWithTime:(NSNumber*) startTime;
- (void) endWithTime:(NSNumber*)endTime;
/// A crash was saved for the session that started at startTime; a crash makes its session valid at any length,
/// so a session of a killed process is sent even when it was shorter than minSessionDuration.
+ (void) noteCrashForSession:(NSNumber*)startTime;
- (void) saveData;
- (void) saveDataFromTempQueue;
- (void) saveSessionData:(ZASession*) session completionHandler:(void (^)(bool status))completionBlock;
/// Saves `session` for upload under `appVersion` (CFBundleShortVersionString) instead of the running
/// app's version, e.g. a session registered for a crash from an earlier app version.
- (void) saveSessionData:(ZASession*) session appVersion:(NSString * _Nullable) appVersion completionHandler:(void (^)(bool status))completionBlock;
/// Registers an earlier app version (CFBundleShortVersionString, with its CFBundleVersion when known) through the
/// request queue so its crashes and sessions upload under it. No-op for the running or an already registered version.
+ (void) registerAppVersionIfNeeded:(NSString *) appVersion build:(NSString * _Nullable) build;
- (void) saveNonFatalData:(ZASession*) session completionHandler:(void (^)(bool status))completionBlock;
//- (void) saveBgSessionData:(NSNumber*) sessionId;
@end

NS_ASSUME_NONNULL_END
