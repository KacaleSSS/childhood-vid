#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
clang++ -std=c++17 -O3 -Wall -Wextra -Wpedantic -Werror -fno-fast-math caster.cpp -o caster
