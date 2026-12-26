# CPU causal attention backward

The target is train_gpt2.c on master under MIT. The README welcomes PRs and requests a simple CPU reference implementation. No AI prohibition or issue prerequisite found. No PR template. Reviewed attention and softmax PRs for competing CPU changes. GPU optimizations use a different implementation.

The CPU softmax derivative formerly evaluated every pair in each causal prefix. The replacement first forms a dot product, then accumulates the diagonal and rank-one contributions together. Keep += on the destination. The Rattle model covers the dot and a scalar accumulation, plus rational identities for splitting terms and factoring the diagonal. Compiler contraction and reassociation may change native rounding.

Run scripts/check.sh from this branch with RATTLE_DSP set and the perf/cpu-softmax-backward branch present. On the native branch use the upstream starter pack gpt2_124M.bin and gpt2_124M_debug_state.bin with make test_gpt2 train_gpt2 and OMP_NUM_THREADS=8 ./test_gpt2. Require overall okay equal to 1. The default Linux build passed the ten-step test with GCC 16.2.1. The sanitizer build of the standalone comparison passed for T=257.
