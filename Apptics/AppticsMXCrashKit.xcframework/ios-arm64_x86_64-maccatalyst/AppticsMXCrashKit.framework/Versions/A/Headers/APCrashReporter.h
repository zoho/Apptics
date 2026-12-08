//
//  APCrashReporter.h
//  AppticsCrashKit
//
//  Created by Saravanan S on 12/06/24.
//

#import <Foundation/Foundation.h>


#if !TARGET_OS_OSX
#import <UIKit/UIKit.h>
#else
#import <Cocoa/Cocoa.h>
#endif

#import "APCrash.h"
#import "APAppState.h"

#import <MetricKit/MetricKit.h>

NS_ASSUME_NONNULL_BEGIN

API_AVAILABLE(ios(14.0), macos(12.0))
#if TARGET_OS_OSX
@interface APCrashReporter : NSObject <MXMetricManagerSubscriber>
#else
@interface APCrashReporter : NSObject <MXMetricManagerSubscriber, UIApplicationDelegate>
#endif

+ (instancetype)sharedInstance;

- (void) installCrashLogger;

/// Development only (no-op unless the crash kit is built with DEBUG).
/// MetricKit delivers crash diagnostics when the OS decides, so this builds a
/// MetricKit-format crash payload from the calling thread's stack (real binary
/// UUIDs and offsets) and runs it through the same processing as a real
/// delivery: report conversion, the CRASHES table and upload. A saved exception
/// from an earlier crash is attached the same way as for a real payload.
/// Launching with "-APSimulateMetricKitCrash YES" calls it after launch.
+ (void)simulateMetricKitCrashDelivery;

/// Development only. Scenario: @"auto" (the latest earlier launch that recorded a crash, else this
/// launch), @"unmatched" (no launch folder: crash before the crash kit started, so a session is
/// registered at the crash time) or @"legacy" (crash recorded by an older SDK version).
/// "-APSimulateMetricKitCrash <scenario>" runs it after launch.
+ (void)simulateMetricKitCrashDeliveryForScenario:(NSString *)scenario;

/// React Native / Flutter fatals, kept in the launch folder of the launch they happened in. The plugins look
/// these up at runtime (the KSCrash variant doesn't have them). `platform`: @"reactnative" or @"flutter".
/// The native crash of a launch with a React Native or Flutter fatal is dropped: the plugin sends the fatal instead.
/// Saves synchronously (fsynced); NO when the launch folder is unavailable or `fatal` isn't JSON.
+ (BOOL)saveHybridFatal:(NSDictionary *)fatal platform:(NSString *)platform;
/// Not yet uploaded fatals of `platform` from this app's launches: [{ path, fatal, pid, launchTime }], oldest first.
+ (NSArray<NSDictionary *> *)pendingHybridFatalsForPlatform:(NSString *)platform;
/// Marks fatals (their `path`) as handled: uploaded, or discarded when crash reporting was declined.
+ (void)finishHybridFatalsAtPaths:(NSArray<NSString *> *)paths;
    
@property (nonatomic, strong) APAppState *appState;
@property (nonatomic, strong) NSDictionary *previousAppState;
@property (nonatomic, strong) NSArray *crashReports;
@property (nonatomic, strong) NSDictionary *crashMetaInfo;
@property (nonatomic, strong) NSDate *backgroundEntryTime;
@property (nonatomic) BOOL crashedLastLaunch;
@property (nonatomic) BOOL isAppLaunched;
@property (nonatomic, strong) NSArray *previousCrash;
@property (nonatomic, strong, nullable) NSArray<MXDiagnosticPayload *> *payloads;

+(NSTimeInterval) activeDurationSinceLastCrash;

+(NSTimeInterval) backgroundDurationSinceLastCrash;
    
+(int) launchesSinceLastCrash;

+(int) sessionsSinceLastCrash;

+(NSTimeInterval) activeDurationSinceLaunch;

+(NSTimeInterval) backgroundDurationSinceLaunch;

+(int) sessionsSinceLaunch;

+(int) crashedLastLaunch;

@end


NS_ASSUME_NONNULL_END
