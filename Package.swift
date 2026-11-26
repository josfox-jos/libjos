// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "libjos",
    platforms: [.macOS(.v13), .iOS(.v16)],
    products: [
        .library(name: "CLibJos", targets: ["CLibJos"]),
        .library(name: "JosSwift", targets: ["JosSwift"]),
    ],
    targets: [
        .target(name: "CLibJos", path: ".", sources: ["src/libjos.c"], publicHeadersPath: "include"),
        .target(name: "JosSwift", dependencies: ["CLibJos"], path: "Sources/JosSwift"),
    ]
)
