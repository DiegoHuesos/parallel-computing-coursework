#!/usr/bin/env bash
set -euo pipefail

size=${1:-1000000}
binary=${2:-./build/parallel_array_sum}
printf 'mean_seconds,threads,chunk,checksum\n'
for chunk in 1 10 20 40 80 160 320 640 1280; do
    for mode in 1 2 3; do
        "$binary" "$size" "$chunk" "$mode"
    done
done
