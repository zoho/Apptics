// swift-tools-version:5.6
 import PackageDescription
 let version = "4.0.100010"
 let package = Package(
     name: "Apptics",
     defaultLocalization: "en",
     platforms: [.macOS(.v12), .iOS(.v15), .tvOS(.v15), .watchOS(.v8)],
     products: [
         .library(
             name: "AppticsFeedbackKit",
             targets: ["AppticsFeedbackKit"]
         ),
         .library(
             name: "AppticsInAppUpdate",
             targets: ["AppticsInAppUpdate"]
             
         ),
         .library(
             name: "AppticsRateUs",
             targets: ["AppticsRateUs"]
         ),
         .library(
             name: "AppticsRemoteConfig",
             targets: ["AppticsRemoteConfig"]
         ),
         .library(
             name: "AppticsFeatureFlag",
             targets: ["AppticsFeatureFlag"]
         ),
         .library(
             name: "AppticsApiTracker",
             targets: ["AppticsApiTracker"]
         ),
         .library(
             name: "AppticsExtension",
             targets: ["AppticsExtension"]
         ),
         .library(
             name: "AppticsAnalytics",
             targets: ["AppticsAnalytics"]
         ),
         .library(
             name: "AppticsAnalyticscoreWithKSCrash",
             targets: ["AppticsAnalyticscoreWithKSCrash"]
         ),
         .library(
             name: "AppticsCrossPromotion",
             targets: ["AppticsCrossPromotion"]
         ),
         .library(
             name: "AppticsFeedbackKitSwift",
             targets: ["AppticsFeedbackKitSwift"]
         ),
         .library(
             name: "AppticsFeedbackKitmacOSSwift",
             targets: ["AppticsFeedbackKitmacOSSwift"]
         ),
         .library(
             name: "AppticsAppLock",
             targets: ["AppticsAppLock"]
         ),
         .library(
             name: "AppticsPrivacyShield",
             targets: ["AppticsPrivacyShield"]
         ),
         .library(
             name: "AppticsMessaging",
             targets: ["AppticsMessaging"]
         ),
         .library(
             name: "AppticsHeatmap",
             targets: ["AppticsHeatmapWrapper"]
         ),
         .library(
             name: "AppticsNotificationServiceExtension",
             targets: ["AppticsNotificationServiceExtension"]
         ),
         .library(
             name: "AppticsNotificationContentExtension",
             targets: ["AppticsNotificationContentExtension"]
         )
     ],
     targets: [
         .binaryTarget(
             name: "JWT",
             path: "Apptics/JWT.xcframework"
         ),
         .binaryTarget(
             name: "Apptics",
             path: "Apptics/Apptics.xcframework"
         ),
         .binaryTarget(
             name: "AppticsEventTracker",
             path: "Apptics/AppticsEventTracker.xcframework"
         ),
         .binaryTarget(
             name: "AppticsScreenTracker",
             path: "Apptics/AppticsScreenTracker.xcframework"
         ),
         .binaryTarget(
             name: "AppticsCrashKit",
             path: "Apptics/AppticsCrashKit.xcframework"
         ),
         .binaryTarget(
             name: "KSCrash",
             path: "Apptics/KSCrash.xcframework"
         ),
         .binaryTarget(
             name: "AppticsMXCrashKit",
             path: "Apptics/AppticsMXCrashKit.xcframework"
         ),
         .binaryTarget(
             name: "AppticsFeedbackKit",
             path: "AppticsFeedbackKit.xcframework"
         ),
         .binaryTarget(
             name: "AppticsInAppUpdate",
             path: "AppticsInAppUpdate.xcframework"
         ),
         .binaryTarget(
             name: "AppticsRateUs",
             path: "AppticsRateUs.xcframework"
         ),
         .binaryTarget(
             name: "AppticsRemoteConfig",
             path: "AppticsRemoteConfig.xcframework"
         ),
         .binaryTarget(
             name: "AppticsFeatureFlag",
             path: "AppticsFeatureFlag.xcframework"
         ),
         .binaryTarget(
             name: "AppticsApiTracker",
             path: "AppticsApiTracker.xcframework"
         ),
         .binaryTarget(
             name: "AppticsPrivacyShield",
             path: "AppticsPrivacyShield.xcframework"
         ),
         .binaryTarget(
             name: "AppticsMessaging",
             path: "AppticsMessaging.xcframework"
         ),
         .binaryTarget(
             name: "AppticsHeatmapBinary",
             path: "AppticsHeatmap.xcframework"
         ),
         .target(
             name: "AppticsHeatmapWrapper",
             dependencies: [
                 .target(name: "AppticsHeatmapBinary", condition: .when(platforms: [.iOS]))
             ],
             path: "SwiftFiles/AppticsHeatmapWrapper"
         ),
         .binaryTarget(
             name: "AppticsNotificationServiceExtension",
             path: "AppticsNotificationServiceExtension.xcframework"
         ),
         .binaryTarget(
             name: "AppticsNotificationContentExtension",
             path: "AppticsNotificationContentExtension.xcframework"
         ),
         .target(
             name: "AppticsExtension",
             path: "SwiftFiles/AppExtension",
             resources: [
                 .process("PrivacyInfo.xcprivacy")]
         ),
         .target(
             
             name: "AppticsAnalytics",
             dependencies: [
                "Apptics",
                "JWT",
                "AppticsEventTracker",
                "AppticsScreenTracker",
                .target(name: "AppticsMXCrashKit", condition: .when(platforms: [.iOS]))
            ], path: "SwiftFiles/Analytics"
         ),
         .target(
             
             name: "AppticsAnalyticscoreWithKSCrash",
             dependencies: ["Apptics", "JWT", "AppticsEventTracker", "AppticsScreenTracker", "AppticsCrashKit", "KSCrash"], path: "SwiftFiles/AnalyticswithkSCrash"
         ),
         .target(
             name: "AppticsCrossPromotion",
             dependencies: ["AppticsAnalytics"],
             path: "SwiftFiles/CrossPromoApps",
             resources: [
                 .process("PrivacyInfo.xcprivacy"),
                 .process("PromotedAppsController.xib"),
                 .process("PromotedAppViewCell.xib"),
                 .process("Fonts/Apptics-CP.ttf")
             ]
         ),
         .target(
             name: "AppticsFeedbackKitSwift",
             dependencies: ["AppticsFeedbackKit"],
             path: "SwiftFiles/AppticsFeedbackKit",
             resources: [
                 .process("PrivacyInfo.xcprivacy"),
                 .process("AppticsSdkIcons.ttf"),
                 .process("FloatingView.xib"),
                 .process("ScreenShotEditorView.xib"),
                 .process("ScreenShotView.xib"),
                 .process("QuartzResources.bundle")
             ]
         ),
         .target(
                     name: "AppticsFeedbackKitmacOSSwift",
                     dependencies: ["AppticsFeedbackKit"],
                     path: "SwiftFiles/AppticsMacFeedbackKit",
                     resources: [
                         .process("AttachementFeed.png"),
                         .process("messageIcon.png"),
                         .process("Close.png"),
                         .process("Info.png"),
                         .process("AppticsFeedbackViewController.xib"),
                         .process("CollectionCell.xib"),
                         .process("PrivacyInfo.xcprivacy")
                     ]
                 ),
         .target(
             name: "AppticsAppLock",
             path: "SwiftFiles/AppticsAppLock",
             resources: [
                 .process("AppLockSources/Resources/locker.png")
             ],
             swiftSettings: [
                 .define("USING_SPM")
             ]
         )
     ]
)
