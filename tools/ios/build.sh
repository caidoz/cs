#!/bin/sh
# Actual Apple SDK build. No upload, store submission or signing changes.
set -eu
if [ "$(uname -s)" != Darwin ]; then
    echo "Apple SDK verification requires macOS and Xcode; this is not an iOS build." >&2
    exit 2
fi
root=$(CDPATH= cd -- "$(dirname -- "$0")/../.." && pwd)
case "${1:---device}" in
    --device) sdk=iphoneos; destination='generic/platform=iOS';;
    --simulator) sdk=iphonesimulator; destination='generic/platform=iOS Simulator';;
    *) echo 'Usage: sh tools/ios/build.sh [--device|--simulator]' >&2; exit 2;;
esac
cd "$root"
python3 tools/ios/prepare_engine.py --write
python3 tools/store/apply_apple_tls_fix.py
python3 tools/ios/project_audit.py
python3 tools/ios/webview_audit.py
if [ "$sdk" = iphonesimulator ] && [ "$(uname -m)" = arm64 ]; then
    python3 tools/ios/library_audit.py --require-arm64-simulator
fi
xcodebuild -version
xcodebuild -project proj.ios_mac/cs.xcodeproj -scheme cs-mobile \
    -configuration Debug -sdk "$sdk" -destination "$destination" \
    -derivedDataPath "$root/output/ios-native/$sdk" \
    CODE_SIGNING_ALLOWED=NO build
