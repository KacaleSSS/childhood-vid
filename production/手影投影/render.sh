#!/bin/bash
# Use inside the film project; rendering is entirely on CPU.
set -euo pipefail
cd "$(dirname "$0")"
here="$PWD"
if [[ -f ../tools/post.mm && -f ../env.sh ]]; then
    cd .. && source env.sh
    cd "$here"
fi
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 VECLIB_MAXIMUM_THREADS=1 PYTHONDONTWRITEBYTECODE=1
export TMPDIR="$here/scratch" CLANG_MODULE_CACHE_PATH="$here/scratch/modules"
mkdir -p "$TMPDIR"
bash build.sh
nice -n 8 ./caster "$@" --csv motion.next.csv |
    nice -n 8 ffmpeg -hide_banner -v error -xerror -nostdin -y -threads 1 -filter_threads 1 \
        -f rawvideo -framerate 24 -pixel_format gray16le -video_size 1920x1080 -i pipe:0 \
        -map 0:v:0 -an -fps_mode passthrough -c:v ffv1 -threads 1 -level 3 -g 1 \
        -slices 4 -slicecrc 1 -coder 1 -context 1 -pix_fmt gray16le -color_range pc occlusion.next.mkv
python validate.py occlusion.next.mkv motion.next.csv data.next.json
mv motion.next.csv motion.csv
mv data.next.json data.json
mv occlusion.next.mkv occlusion.mkv
