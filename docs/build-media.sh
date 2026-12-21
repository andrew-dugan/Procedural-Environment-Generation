#!/usr/bin/env bash
set -euo pipefail
out="$(cd "$(dirname "$0")" && pwd)/images"
mkdir -p "$out"
command -v ffmpeg >/dev/null || { echo 'Install FFmpeg to convert captures.' >&2; exit 1; }
ff=(ffmpeg -nostdin -n -loglevel error -filter_complex_threads 1)
if [[ ${1:-} == gif && $# == 2 ]]; then
  "${ff[@]}" -t 8 -i "$2" -filter_complex 'fps=12,scale=720:-1:flags=lanczos,split[a][b];[a]palettegen=stats_mode=diff[p];[b][p]paletteuse=dither=bayer' -loop 0 "$out/simulation.gif"
elif [[ ${1:-} == grid && $# == 5 ]]; then
  args=()
  filters=''
  shift
  for i in 0 1 2 3; do
    args+=(-i "$1")
    shift
    filters+="[${i}:v]scale=600:600:force_original_aspect_ratio=decrease,pad=620:670:(ow-iw)/2:60:color=0x142e43,drawtext=text='$((8*i)) obstacles':fontsize=28:fontcolor=white:x=(w-tw)/2:y=15[v$i];"
  done
  "${ff[@]}" "${args[@]}" -filter_complex "${filters}[v0][v1][v2][v3]xstack=inputs=4:layout=0_0|620_0|0_670|620_670" -frames:v 1 "$out/environments.png"
else
  echo 'Usage: bash build-media.sh gif clip.mp4 OR bash build-media.sh grid 0.png 8.png 16.png 24.png' >&2
  exit 2
fi
