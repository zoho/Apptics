//
//  APCustomHandler.h
//  JAnalytics
//
//  Created by Saravanan S on 26/07/18.
//  Copyright © 2018 zoho. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Apptics/ZAEnums.h>

#if !TARGET_OS_OSX
#import <UIKit/UIKit.h>
#else
#import <Cocoa/Cocoa.h>
#endif
NS_ASSUME_NONNULL_BEGIN
@protocol FKCustomHandler <NSObject>

@optional

-(void) feedbackScreenWillOpen: (id) viewController;
-(void) feedbackScreenWillClose;

-(void) sendFeedbackBegan;
-(void) sendFeedbackEndWithSuccess;
-(void) sendFeedbackEndWithFailure;
/// Called in addition to -sendFeedbackEndWithFailure when sending fails, with what the user tried to send so the app
/// can keep it, retry or send it through its own channel. Keys: @"feedback" (NSString), @"screenName", @"email",
/// @"tag", @"subject" (NSString, when set), @"feedbackType" (NSNumber, ZBFeedbackType), @"attachLog",
/// @"attachDiagnosticInfo" (NSNumber BOOL) and @"images" (NSArray of the images passed in).
-(void) sendFeedbackEndWithFailureForFeedback:(NSDictionary *)feedbackInfo;
-(NSString*) setFeedbackTag;

-(void) sendReportBegan;
-(void) sendReportEndWithSuccess;
-(void) sendReportEndWithFailure;
/// Same as -sendFeedbackEndWithFailureForFeedback: for the report-bug flow.
-(void) sendReportEndWithFailureForFeedback:(NSDictionary *)feedbackInfo;
-(void) sendFeedbackEndWithReportBugActive;

@end

@interface FKCustomHandlerManager : NSObject
@property (nonatomic) id <FKCustomHandler> sharedCustomHandler;
+(FKCustomHandlerManager*) sharedHandlerManager;
+(void) setCustomHandler:(id <FKCustomHandler>) handler;

+(void) feedbackScreenWillOpen: (id) viewController;
+(void) feedbackScreenWillClose;

+(void) sendFeedbackBegan;
+(void) sendFeedbackEndWithSuccess;
+(void) sendFeedbackEndWithFailure;
+(void) sendFeedbackEndWithFailureForFeedback:(NSDictionary *)feedbackInfo;
+(void) sendFeedbackEndWithReportBugActive;

+(NSString* _Nullable) setFeedbackTag;

+(void) sendReportBegan;
+(void) sendReportEndWithSuccess;
+(void) sendReportEndWithFailure;
+(void) sendReportEndWithFailureForFeedback:(NSDictionary *)feedbackInfo;
@end

NS_ASSUME_NONNULL_END
