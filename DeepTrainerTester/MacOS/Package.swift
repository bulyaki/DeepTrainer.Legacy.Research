// swift-tools-version: 5.9
//***************************************************************************
//  copyright : (C) 2019 by Peter Bulyaki
//  macOS port via Swift Package Manager (no Xcode required)
//***************************************************************************

import PackageDescription

// MARK: - Target definitions

// DeepTrainerStaticGraph is the C++ core library.
// Its sources live in Sources/DeepTrainerStaticGraph/, which build.sh
// creates as a symlink to ../../DeepTrainerLib/StaticGraph/.
let staticGraphTarget: Target = .target(
    name: "DeepTrainerStaticGraph",
    path: "Sources/DeepTrainerStaticGraph",
    exclude: [
        // Non-source files that SPM must not try to compile
        "DeepTrainer.StaticGraph.vcxproj",
        "DeepTrainer.StaticGraph.vcxproj.filters",
        "DeepTrainer.StaticGraph.vcxproj.user",
        "ReadMe.txt",
        // targetver.h includes <SDKDDKVer.h> (Windows-only SDK header).
        // No .cpp file includes it directly, but we list it to be explicit.
        "targetver.h",
    ],
    // All headers in this directory are public so DeepTrainerBridge can see them.
    publicHeadersPath: "."
)

// DeepTrainerBridge is a thin pure-C shim compiled as C++.
// The public header (include/DeepTrainerBridge.h) is pure C so Swift can
// import it without any Objective-C or C++ interop magic.
let bridgeTarget: Target = .target(
    name: "DeepTrainerBridge",
    dependencies: ["DeepTrainerStaticGraph"],
    path: "Sources/DeepTrainerBridge",
    publicHeadersPath: "include"
)

// DeepTrainerMac is the SwiftUI executable.
let appTarget: Target = .executableTarget(
    name: "DeepTrainerMac",
    dependencies: ["DeepTrainerBridge"],
    path: "Sources/DeepTrainerMac"
)

let package = Package(
    name: "DeepTrainerMac",
    platforms: [.macOS(.v14)],
    targets: [
        staticGraphTarget,
        bridgeTarget,
        appTarget,
    ],
    cxxLanguageStandard: .cxx17
)
