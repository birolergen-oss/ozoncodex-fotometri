#!/usr/bin/env bash
set -euo pipefail

# STM32CubeIDE headless build ornegi. Kurulu ortamda path uyarlanmalidir.
# export STM32CUBEIDE=/opt/st/stm32cubeide/stm32cubeide
# bash BUILD_RELEASE_SCRIPT_TEMPLATE.sh /path/to/workspace Fotometri_FW

WORKSPACE="${1:-$PWD}"
PROJECT="${2:-Fotometri_FW}"
OUT="Release_Artifacts"
mkdir -p "$OUT"

if [ -z "${STM32CUBEIDE:-}" ]; then
  echo "HATA: STM32CUBEIDE environment variable ayarlanmadi." >&2
  exit 1
fi

"$STM32CUBEIDE" --launcher.suppressErrors -nosplash -application org.eclipse.cdt.managedbuilder.core.headlessbuild   -data "$WORKSPACE" -cleanBuild "$PROJECT/Release" | tee "$OUT/build_log.txt"

find "$WORKSPACE/$PROJECT" -name '*.elf' -o -name '*.hex' -o -name '*.bin' | while read -r f; do
  cp "$f" "$OUT/"
done

echo "[OK] Firmware release artifacts: $OUT"
