#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/prove.sh
scratch=${SCRATCH:-$HOME/scratch}
mkdir -p "$scratch"
work=$(mktemp -d "$scratch/attention-XXXXXX")
trap 'rm -rf "$work"' EXIT
cp scripts/bench.{c,py} "$work"
git -C .. archive HEAD llmc | tar -x -C "$work"
git -C .. show HEAD:train_gpt2.c > "$work/base.c"
git -C .. show "${TOPIC:-perf/cpu-softmax-backward}:train_gpt2.c" > "$work/opt.c"
cd "$work"
for a in base opt; do
    gcc -Ofast -march=native -fopenmp -DOMP -DTESTING -fstack-usage -c "$a.c" -o "$a.o"
    gcc -O3 -fopenmp bench.c "$a.o" -lm -o "$a"
    size -A "$a" | grep '^.text'
    grep attention_backward "$a.su"
done
python3 bench.py
