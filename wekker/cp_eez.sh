#!/bin/sh
# Generate the UI code with EEZ Studio and copy it into the firmware.
set -e
cd "$(dirname "$0")/.."
STUDIO="${EEZ_STUDIO:-/Applications/EEZ Studio.app/Contents/MacOS/EEZ Studio}"
[ -x "$STUDIO" ] && "$STUDIO" --build-project "$PWD/eezflow/wekker/wekker.eez-project" | grep -iE 'error|warning|finished'
cp eezflow/wekker/src/ui/*.c eezflow/wekker/src/ui/*.h wekker/src/
