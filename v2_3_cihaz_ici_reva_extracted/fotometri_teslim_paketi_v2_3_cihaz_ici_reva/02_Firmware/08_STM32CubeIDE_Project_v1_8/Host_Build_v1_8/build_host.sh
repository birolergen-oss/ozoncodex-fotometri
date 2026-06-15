#!/usr/bin/env bash
set -euo pipefail
gcc -Wall -Wextra -Werror -std=c99 photo_calc_core.c test_photo_calc_core.c -lm -o test_photo_calc_core
./test_photo_calc_core
