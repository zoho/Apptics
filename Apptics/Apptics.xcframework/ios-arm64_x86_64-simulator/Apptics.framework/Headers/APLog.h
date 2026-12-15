//
//  APLog.h
//  JAnalytics
//
//  Created by Giridhar on 18/04/16.
//  Copyright © 2016 zoho. All rights reserved.
//


#import <Foundation/Foundation.h>
#import <Apptics/ZAEnums.h>
#import <Apptics/ZAObject.h>

/**
 *  Use these method in your own application to log, isntead of NSLog.
 *  This does the same thing as NSLog, but typically, we developers use NSLog during development.
 Don't use this macro for printing URLs with Authtoken, but use it efficiently to track your app's logs.
 So that, we can send these logs to you!
 *  @param msg NSLog message
 *  @param ... NSLog arguments
 *
 *  @return prints on the console.
 */

#define APLogVerbose(args...) ZLogExtension(__FILE__,__LINE__,__func__,"(V)","verbose",args);
#define APLogDebug(args...) ZLogExtension(__FILE__,__LINE__,__func__,"(D)","debug",args);
#define APLogInfo(args...) ZLogExtension(__FILE__,__LINE__,__func__,"(I)","info",args);
#define APLogWarn(args...) ZLogExtension(__FILE__,__LINE__,__func__,"(W)","warning",args);
#define APLogError(args...) ZLogExtension(__FILE__,__LINE__,__func__,"(E)","error",args);

// Key logs are concise runtime status logs shown even when verbose is disabled (ASCII bracket tags only).
#define APLogKey(args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-","key",args);

// Status-declaring variants. The call site knows its own outcome, so it states it instead of
// leaving ZLogKeyExtension to infer one from the message text. Prefer these for any message
// whose tag could otherwise be decided by an interpolated runtime value (a customer screen or
// event name, an NSError domain, a server status string). Plain APLogKey above still works and
// still falls back to text classification.
#define APLogKeyOK(args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-","key-ok",args);
#define APLogKeyFail(args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-","key-fail",args);
#define APLogKeySkip(args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-","key-skip",args);
#define APLogKeyProgress(args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-","key-progress",args);

// For the few sites whose outcome is only known at runtime (a server status field, a completion
// BOOL). Keeps the tag tied to a real condition instead of to the rendered message text.
// Pass `ok` as a plain BOOL variable computed on the line above: the preprocessor splits
// macro arguments on commas and square brackets do NOT protect them, so an inline
// [obj doThing:a, b] condition would be torn in half.
#define APLogKeyResult(ok, args...) ZLogKeyExtension(__FILE__,__LINE__,__func__,"-",((ok) ? "key-ok" : "key-fail"),args);



//For Framework use only
#define IVLog(args...) ZLogExtensionInternal(__FILE__,__LINE__,__func__,"(-SDK)","apptics-log",args);
#define IVLogWarn(args...) ZLogExtensionInternal(__FILE__,__LINE__,__func__,"(SDK-W)","apptics-warning",args);
NS_ASSUME_NONNULL_BEGIN
/**
 *  A Custome Logger for logging both Apptics data and your own app data.
 */

@interface APLog : NSObject

/**
 *  Shows Apptics logs, collected data, and other network calls when set as YES. Apptics doesn't log in Release mode.
 */
@property (nonatomic) BOOL shouldLog;

@property BOOL shouldPrint;

@property (nonatomic) BOOL shouldKeyLog;

//@property (nonatomic, retain) NSDateFormatter *dateFormatter;

@property (nonatomic, retain) NSString *dirLogsPath;

@property (nonatomic) NSStringEncoding logEncoding;

/**
 *  Returns shared APLog instance.
 */

@property (nonatomic) APLogLevel defaultLogLevel;

@property (nonatomic, strong, readonly) dispatch_queue_t loggerQueue;

@property (nonatomic, retain) NSString *logsDirectory;

@property (readwrite, assign, nonatomic) NSUInteger maximumNumberOfLogFiles;

+ (APLog *) getInstance;

+ (dispatch_queue_t)zlogQueue;

- (void) ZLSExtension : (NSString*) file lineNumber : (int) linenumber functionName : (NSString*) functionname symbol : (NSString*) symbol type : (NSString*) type format : (NSString*) format;

FOUNDATION_EXTERN void ZLogExtension(const char *file, int lineNumber, const char *functionName, const char *symbol, const char *type, NSString *format, ...) NS_FORMAT_FUNCTION(6,7);

FOUNDATION_EXTERN void ZLogExtensionInternal(const char *file, int lineNumber, const char *functionName, const char *symbol, const char *type, NSString *format, ...) NS_FORMAT_FUNCTION(6,7);

void ZLogKeyExtension(const char *file, int lineNumber, const char *functionName, const char *symbol, const char *type, NSString *format, ...) NS_FORMAT_FUNCTION(6,7);

#pragma mark — Logger apis

/**
 *  Prints the SDK log in console when set as YES. Apptics doesn't log in Release mode.
 */

+ (void) setShouldLog:(BOOL) status;

+ (void) setShouldKeyLog:(BOOL) status;

/**
 Sets the directory path of your custom logs.
 @param dirPath string
 */

+ (void) setCustomLogsDirPath:(nonnull NSString*) dirPath;

/**
 Sets Encoding type for custom logs, .
 @param encoding NSStringEncoding
 */

+ (void) setCustomLogEncoding:(NSStringEncoding) encoding;

/**
 *  Use this method to set log levels, which will be used to filter out logs and send to the server at the time of Feedback and Crash.
 
 *  Use these methods `APLogVerbose`, `APLogDebug`, `APLogInfo`, `APLogWarn`, `APLogError` in your own application to log, isntead of NSLog.
 *  The above method does the same thing as NSLog.
 Don't use this macro for printing URLs with Authtoken or any other user PII info, but use it efficiently to track your app's logs.
 So that, we can send these logs to you!
 
 @param level APLogLevel.
 */

+ (void) setLogLevel: (APLogLevel) level;

/**
 * `setMaximumFileSize`:
 *   Maximum file size to allow log files to grow.
 *   If a log file exceeds this value,
 *   then the log file will be rolled.
 
 @param newMaximumFileSize long long in bytes.
 */

+(void) setMaximumFileSize : (unsigned long long) newMaximumFileSize;

/**
 * `setMaximumNumberOfLogFiles`:
 *   Maximum number of log files to be allowed in logs directory.
 *   If number of log files exceeds this value,
 *   then the older log files will be removed.
 
 @param maximumNumberOfLogFiles NSUInteger.
 */

+(void) setMaximumNumberOfLogFiles:(NSUInteger)maximumNumberOfLogFiles;

/**
 Clear console logs.
 */

+ (void) clearConsoleLogs;

+(BOOL) hasLogData : (NSString*) logsDirPath;

+(BOOL) logStatus;

+(void) setLogStatus:(BOOL) status;

+(BOOL) keyLogStatus;

// Returns only key-log lines captured in the current app session.
+(NSString *)currentSessionKeyLogs;

@end

@interface APLogObject : ZAObject<NSCoding,JSONAble>

-(id) initWithMessage : (NSString*) logmessage fileName : (NSString*) filename lineNumber : (NSNumber*) lineNumber functionName : (NSString*) function threadName : (NSString*) threadname queueName : (NSString*) queuename logLevel:(NSNumber*) level tag : (NSNumber*) tag;

@property (strong,nonatomic) NSString *logmessage, *filename, *function, *threadname, *queuename;
@property (strong,nonatomic) NSNumber *sessionstarttime, *level, *linenumber, *tag;

// The below properities will be available in ZAObject
//      "networkstatus"
//      "networkbandwidth"
//      "serviceprovider"
//      "orientation"
//      "batterystatus"
//      "edgetype"
//      "starttime" logtime = starttime
//      "endtime"

-(NSDictionary*)jsonify;

@end

@interface NSString (Append)

- (NSString*) ap_privacy : (APLogPrivacy) privacy;

@end


NS_ASSUME_NONNULL_END
