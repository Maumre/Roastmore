#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
c++ -std=c++11 -Wall -Wextra -Werror -pedantic -I firmware/include tests/test_core.cpp -o build/test_core
./build/test_core
