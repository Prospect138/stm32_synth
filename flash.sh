#!/usr/bin/env bash
# Сборка + прошивка synth на Blue Pill (ST-LINK, st-flash) + проверка.
# Использование: ./flash.sh
set -euo pipefail

# Тулчейн: сначала тот, что внутри CubeIDE (flatpak), иначе ARM GNU 12.2.
# Важно: makefile'ы CubeIDE содержат -fcyclomatic-complexity, который есть
# только у GCC от ST (10.3), у обычного ARM GNU 12.x его нет.
TOOLCHAIN="$(ls -d /var/lib/flatpak/app/com.st.STM32CubeIDE/x86_64/stable/*/files/stm32cubeide/plugins/com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.*/tools/bin 2>/dev/null | head -1)"
[ -n "$TOOLCHAIN" ] || TOOLCHAIN="/home/prospect/src/storage/arm-gnu-toolchain-12.2.mpacbti-rel1-x86_64-arm-none-eabi/bin"
export PATH="$TOOLCHAIN:$PATH"
echo "==> toolchain: $TOOLCHAIN"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ELF="$ROOT/Debug/synth.elf"
BIN="/tmp/opencode/synth.bin"
CHIP_HEAD="/tmp/opencode/chip_head.bin"

echo "==> 1/4 сборка"
make -C "$ROOT/Debug" -j"$(nproc)" all

echo "==> 2/4 elf -> bin"
mkdir -p "$(dirname "$BIN")"
arm-none-eabi-objcopy -O binary "$ELF" "$BIN"

echo "==> 3/4 прошивка в 0x08000000"
st-flash --reset write "$BIN" 0x08000000

echo "==> 4/4 проверка: чип против свежего elf"
SZ=$(stat -c%s "$BIN")
st-flash read "$CHIP_HEAD" 0x08000000 "$SZ" >/dev/null 2>&1
if cmp "$BIN" "$CHIP_HEAD"; then
    echo "OK: в чипе свежая прошивка ($ELF, $SZ байт)"
else
    echo "MISMATCH: в чипе НЕ та прошивка, что собралась!" >&2
    exit 1
fi
