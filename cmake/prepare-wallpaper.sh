#!/bin/sh
# Offline asset preparation only. The television never runs FFmpeg.
set -eu
if [ "$#" -ne 3 ]; then
    echo "usage: $0 source.mp4 output.mp4 still.jpg" >&2
    exit 2
fi
command -v ffmpeg >/dev/null
command -v ffprobe >/dev/null
source_video=$1
output_video=$2
output_still=$3
source_format=$(ffprobe -v error -select_streams v:0 \
    -show_entries stream=width,height,r_frame_rate,nb_frames -of csv=p=0 "$source_video")
if [ "$source_format" != '1280,720,24/1,240' ]; then
    echo "unexpected source video: $source_format (expected 1280,720,24/1,240)" >&2
    exit 2
fi

# The supplied 240-frame clip pans throughout. A fade between its endpoints
# doubles the cottage and dock. Reverse the interior frames offline to form
# a sharp, continuous 478-frame cycle with no duplicated turning frames.
ffmpeg -hide_banner -loglevel error -i "$source_video" \
    -filter_complex '[0:v]trim=start_frame=0:end_frame=240,setpts=PTS-STARTPTS[f];[0:v]trim=start_frame=1:end_frame=239,reverse,setpts=PTS-STARTPTS[r];[f][r]concat=n=2:v=1:a=0,format=yuv420p[v]' \
    -map '[v]' -an -c:v libx264 -preset medium -crf 24 -r 24 \
    -movflags +faststart -y "$output_video"
ffmpeg -hide_banner -loglevel error -i "$output_video" -frames:v 1 \
    -q:v 2 -y "$output_still"
