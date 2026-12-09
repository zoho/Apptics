//
//  ZAPIIManager.h
//  JAnalytics
//
//  Created by Saravanan S on 26/02/18.
//  Copyright Â© 2018 zoho. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Apptics/ZAConstants.h>
#import <Apptics/ZAEnums.h>
#import <Apptics/ZAMacros.h>
#import <Apptics/MultipleDC.h>

typedef NS_ENUM(NSInteger, CARType) // Crash Authorization Result Type
{
  CARTypeSend = 0,
  CARTypeDonotSend
};
@class APDeviceInfo;

NS_ASSUME_NONNULL_BEGIN

@interface ZAPIIManager : NSObject 

@property (copy) void(^ _Nullable crashAlertCompletion) (CARType type);

@property (copy) void(^ _Nullable setBaseUrl) (NSString *url);

@property (nonatomic,strong) NSString *zauid;//Zoho Analytics User Id

@property (nonatomic,strong) NSString *customergroupid;//Zoho Analytics Group Id

@property (nonatomic,strong) NSString *regDeviceId;//Registered Device Id

@property (nonatomic,strong) NSString *anonid;//Anonymous Id

@property (nonatomic,strong) NSNumber *devicestatus;

@property (nonatomic,strong) APDeviceInfo *_Nullable apDeviceInfo;

@property (nonatomic,strong) NSString *_Nullable dc;

@property (nonatomic,strong) NSString *_Nullable mam;//Encrypted email id (Mail id)

@property (nonatomic,strong) NSString *_Nullable groupID;//OrganizationID (optional)

@property (nonatomic,strong) NSString *_Nullable mamKey;//Encrypted email id (Mail id) and dc value

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamInfo;//Encrypted email id (Mail id)

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamProps;//Encrypted email id (Mail id)

@property (nonatomic,strong) NSMutableDictionary *_Nullable userids;//users associated with this device

@property (nonatomic,strong) NSMutableDictionary *_Nullable groupids;//user groups associated with the respective users

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamTrackingInfo;//Here we save all Tracking info

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamCrashInfo;//Here we save all Crash info

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamLogInfo;//Here we save all Log info

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamPIIInfo;//Here we save all PII info

@property (nonatomic,strong) NSMutableDictionary *_Nullable mamDCInfo;//Here we save all DC info

@property (nonatomic,strong) NSMutableDictionary *_Nullable processQueue;//Pending process will be handled here.

@property (nonatomic, strong) NSMutableArray *regSuccessblocks;

@property (nonatomic, strong) NSMutableArray *regAppVersionSuccessblocks;


@property BOOL regDeviceInprogress;
/// Old-to-new SDK migration: bearertoken gave a migration token, so device/add must be sent (with the device id)
/// even when the device info hasn't changed. Cleared once device/add succeeds.
@property (atomic) BOOL migrationPending;

@property BOOL regAppVersionInProgress;


@property BOOL shouldSendPersonalizedData;

@property BOOL shouldCollectData;

@property BOOL shouldSendCrashData;

@property BOOL shouldSendLogData;

@property (readonly) BOOL shouldCollectCustomProps;

+ (ZAPIIManager* _Nonnull) getInstance;

- (void) collectCustomProps : (BOOL) status;

- (void) initializer;

- (void) saveData;

- (void) removeAllUsers;
-(void) removeOnlyUsers;

/// Resets all in-memory properties of ZAPIIManager to their default values.
/// Call this after clearing keychain/storage to ensure stale ivar state is also wiped.
- (void) clearData;

- (void) updateShouldCollectDataForCurrentUser;

- (void) setUser:(NSDictionary *) userInfo;

- (void)setUser:(NSDictionary *)userInfo dc:(AppticsDC _Nullable)dc;


- (void) setCurrentUser:(NSString * _Nullable)email groupId:(NSString * _Nullable)groupID userProperities : (NSDictionary * _Nullable) userProps;

- (void) newRegisterDevice:(void (^_Nullable)(NSString* deviceId))success;

// Force-resets `regDeviceInprogress` and drains stale `regSuccessblocks` inside
// the same za_stateWrite: lock used by newRegisterDevice:. Required by APAAAUtil's
// retry-exhaustion recovery so the next [registerDevice:] call doesn't short-
// circuit at the early-return guard. Direct property assignment from outside
// the lock is not visible to subsequent locked reads.
- (void) forceResetRegDeviceInprogressForRecovery;

/// YES when device/add has to be sent: no device id yet, the device info changed, or an anonymous id is missing.
- (BOOL) isRegisterDeviceCallNeeded;
/// Sends device/add (and anondevice/update) if needed and saves the result. `sent` is NO when no call was needed.
/// The completion runs on the main queue.
- (void) sendRegisterDeviceRequestWithCompletion:(void (^_Nonnull)(BOOL sent, NSDictionary * _Nullable deviceInfo, NSError * _Nullable error))completion;
/// Calls and clears the callbacks waiting for device registration.
- (void) executeRequestSuccessCallbacksWithResponse:(NSString* _Nullable) deviceId;

- (void) setTrackingStatus:(APTrackingStatus)status;

- (void) setCrashStatus:(APCrashStatus)status;

- (void) setLogStatus:(APLogStatus)status;

- (void) setSendPersonalizedData:(APPrivacyStatus)status;

- (void) trackLogIn:(NSString* _Nullable)email groupId:(NSString * _Nullable)groupID;

- (void) trackLogOut:(NSString* _Nullable)email groupId:(NSString * _Nullable)groupID withDc : (NSString*_Nullable) dc;

- (NSString *) getMamIdFor : (NSString *)mamKey;

- (NSString *_Nonnull) getCurrentMamId;

- (NSString *_Nonnull) getDeviceMamId;

- (NSString *_Nonnull) getMamForRequest;

- (NSString *) getCurrentUserId;

- (NSString *) getUserGroupId : (NSString*) userId;
    
- (NSString *_Nullable) getUserIdForMamId : (NSString*) mamId;

- (void) regMamInfoForKey : (NSString*_Nonnull) key;

- (void) showPrivacyConsent : (id _Nullable) viewController;

- (APPrivacyStatus) getPrivacyStatusForUser : (NSString* _Nonnull) email withDc : (NSString*_Nullable) dc;

- (APPrivacyStatus) getPrivacyStatusForUser : (NSString* _Nonnull) email;

- (APPrivacyStatus) getPIIStatusForCurrentUser;

- (BOOL) engagementtracking;

- (BOOL) errortracking;

- (BOOL) customergrouptracking;

- (BOOL) quartzenabled;

// Per-module tracking gates driven by the getsdkconfig / getupdates v2 tracking_status map.
- (BOOL) trackingEnabled; // global getsdkconfig "tracking_enabled" switch (default YES)
- (BOOL) isModuleEnabled:(NSInteger)moduleId;
// Like isModuleEnabled: but a module with no stored entry counts as OFF (used by opt-in modules such as feature flags).
- (BOOL) isModuleExplicitlyEnabled:(NSInteger)moduleId;
- (BOOL) mergeTrackingStatus:(NSDictionary * _Nullable)trackingStatus;
- (BOOL) eventTrackingEnabled;
- (BOOL) apiTrackingEnabled;
- (BOOL) screenTrackingEnabled;
- (BOOL) sessionTrackingEnabled;
- (BOOL) feedbackEnabled;
- (BOOL) crashTrackingEnabled;
- (BOOL) nonFatalTrackingEnabled;
- (BOOL) jsErrorTrackingEnabled;
- (BOOL) remoteLoggerEnabled;
- (BOOL) heatmapEnabled;


- (BOOL) isUserLoggedIn;

- (BOOL) isAnonymousUser;

- (void) setSendDataInMobileNetwork : (BOOL) sendData;

- (BOOL) sendDataInMobileNetwork;

- (void) askPermissionToSendCrashReport : (void(^_Nullable ) (CARType type)) crashAlertCompletion;

- (BOOL) shouldAskPermissionForCrashReport;

- (void) setCrashReportPermissionStatus : (BOOL) status;

- (BOOL) shouldSendCrashReport;

- (BOOL) shouldSendLog;

- (void) registerForCrash;

-(void) clearCrashUserInfo;

-(void) setDCInfoForKey : (NSString*_Nonnull) key withBaseUrl : (NSString*_Nullable) baseUrl;

- (NSString *) getBaseUrl;

-(NSString*_Nullable) getDCInfoForKey : (NSString* _Nonnull) key;

-(NSString*) regDeviceId : (NSString*_Nonnull) mam;

-(void) registerIfCurrentUserIsNotRegisteredWithDeviceId : (NSString*) deviceId;

-(void) migrateUserPreferenceToDevice;

- (void)setCurrentUser:(NSString * _Nullable)email
               groupId:(NSString * _Nullable)groupID
       userProperities:(NSDictionary * _Nullable)userProps
                    DC:(NSString * _Nullable)dc;

@end

NS_ASSUME_NONNULL_END
