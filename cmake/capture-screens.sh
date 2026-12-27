#!/bin/zsh
set -euo pipefail

repo=${0:A:h:h}
binary="$repo/build/release/kantos.app/Contents/MacOS/kantos"
output="$repo/docs/screenshots"
mkdir -p "$output"

capture() {
    local name=$1
    shift
    "$binary" "$@" --capture
    sips -s format jpeg -s formatOptions 88 /private/tmp/kantos-home.png --out "$output/$name.jpg" >/dev/null
}

"$binary" --capture-hd --capture-screen=home
sips -s format jpeg -s formatOptions 88 /private/tmp/kantos-hd.png --out "$output/home-full-hd.jpg" >/dev/null
capture home-preview
capture control-centre --capture-screen=controlCentre
capture settings --capture-screen=settings
capture screen-sharing --capture-screen=sharing
capture notification --capture-notification
capture authorization-dialog --capture-dialog=sharing
capture power-dialog --capture-dialog=power
capture fullscreen --capture-fullscreen
capture launch-transition --capture-launch-frame
capture return-transition --capture-return-frame
