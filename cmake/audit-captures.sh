#!/bin/zsh
set -euo pipefail
repo=${0:A:h:h}
binary="$repo/build/release/kantos.app/Contents/MacOS/kantos"
output="$repo/docs/screenshots/release"
mkdir -p "$output"
for size in 720 1080; do
  for route in boot home applications controlCentre quickSettings sharing inputs media settings network picture environmentSchedule weather sound storage system security remoteDevices power; do
    if [[ "$size" == 1080 ]]; then
      QT_QPA_PLATFORM=offscreen "$binary" "--capture-screen=$route" --capture-hd
      sips -s format jpeg -s formatOptions 82 /private/tmp/kantos-hd.png --out "$output/$route-$size.jpg" >/dev/null
    else
      QT_QPA_PLATFORM=offscreen "$binary" "--capture-screen=$route" --capture
      sips -s format jpeg -s formatOptions 82 /private/tmp/kantos-home.png --out "$output/$route-$size.jpg" >/dev/null
    fi
  done
done
