#!/bin/bash
# =============================================================================
# build.sh — DeepTrainer macOS (Swift + SPM)
#
# Usage:
#   ./build.sh [--debug]   (default: release)
#
# Requirements:
#   - swift (5.9+)
#   - cmake (3.16+)  -- only needed to pre-validate the C++ library; SPM
#                       compiles it directly via the symlink.
#   - Xcode Command Line Tools (clang++)
# =============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
STATICGRAPH_SRC="$REPO_ROOT/DeepTrainerLib/StaticGraph"
SYMLINK_PATH="$SCRIPT_DIR/Sources/DeepTrainerStaticGraph"
CONFIG="release"

for arg in "$@"; do
  case "$arg" in
    --debug) CONFIG="debug" ;;
  esac
done

echo "╔═══════════════════════════════════════════════╗"
echo "║  DeepTrainer macOS Build                      ║"
echo "╚═══════════════════════════════════════════════╝"
echo ""
echo "→ Repo root:    $REPO_ROOT"
echo "→ Configuration: $CONFIG"
echo ""

# ─── 1. Create symlink so SPM can see the C++ library sources ─────────────────
echo "[1/2] Setting up source symlink..."
mkdir -p "$SCRIPT_DIR/Sources"
if [ -L "$SYMLINK_PATH" ]; then
    if [[ ! "$SYMLINK_PATH" -ef "$STATICGRAPH_SRC" ]]; then
        echo "ERROR: The source link points to a different checkout." >&2
        exit 1
    fi
elif [ -e "$SYMLINK_PATH" ]; then
    echo "ERROR: $SYMLINK_PATH exists but is not a symlink. Please remove it."
    exit 1
else
    ln -sf "$STATICGRAPH_SRC" "$SYMLINK_PATH"
    echo "  Created: $SYMLINK_PATH → $STATICGRAPH_SRC"
fi

# ─── 2. Build the Swift application (SPM compiles C++ directly) ──────────────
echo ""
echo "[2/2] Building Swift application (swift build -c $CONFIG)..."
cd "$SCRIPT_DIR"
BUILD_ROOT="${DEEPTRAINER_BUILD_DIR:-$SCRIPT_DIR/.build}"
swift build --scratch-path "$BUILD_ROOT" -c "$CONFIG" -j 4
BUILD_DIR="$(swift build --scratch-path "$BUILD_ROOT" -c "$CONFIG" --show-bin-path)"
EXECUTABLE="$BUILD_DIR/DeepTrainerMac"

# ─── 3. Create a minimal .app bundle for proper macOS window/menu behaviour ───
APP_BUNDLE="$BUILD_DIR/DeepTrainer.app"
echo ""
echo "[3/3] Packaging $APP_BUNDLE ..."
mkdir -p "$APP_BUNDLE/Contents/MacOS"
cp "$EXECUTABLE" "$APP_BUNDLE/Contents/MacOS/DeepTrainerMac"

cat > "$APP_BUNDLE/Contents/Info.plist" << 'PLIST'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleExecutable</key>       <string>DeepTrainerMac</string>
    <key>CFBundleIdentifier</key>       <string>com.bulyaki.deeptrainer-mac</string>
    <key>CFBundleName</key>             <string>DeepTrainer</string>
    <key>CFBundleDisplayName</key>      <string>DeepTrainer</string>
    <key>CFBundleVersion</key>          <string>1.0.0</string>
    <key>CFBundleShortVersionString</key><string>1.0</string>
    <key>CFBundlePackageType</key>      <string>APPL</string>
    <key>CFBundleSignature</key>        <string>????</string>
    <key>NSHighResolutionCapable</key>  <true/>
    <key>NSPrincipalClass</key>         <string>NSApplication</string>
    <key>NSHumanReadableCopyright</key> <string>Copyright © 2019 Peter Bulyaki</string>
    <key>LSMinimumSystemVersion</key>   <string>14.0</string>
</dict>
</plist>
PLIST

echo ""
echo "╔═══════════════════════════════════════════════╗"
echo "║  ✅  Build complete!                           ║"
echo "╚═══════════════════════════════════════════════╝"
echo ""
echo "  Run:   open \"$APP_BUNDLE\""
echo "  or:    \"$EXECUTABLE\""
echo ""
