#!/bin/bash

DESKTOP_DIR=$(xdg-user-dir DESKTOP)
DEST="$DESKTOP_DIR/Shifr_RGR"
DESKTOP_FILE="$DESKTOP_DIR/Shifr_RGR.desktop"

echo "[×] Удаление Shifr_RGR..."

deleted_any=false

if [ -d "$DEST" ]; then
    rm -rf "$DEST"
    echo "Папка удалена: $DEST"
    deleted_any=true
else
    echo "Папка не найдена: $DEST"
fi

if [ -f "$DESKTOP_FILE" ]; then
    rm -f "$DESKTOP_FILE"
    echo "Ярлык удалён: $DESKTOP_FILE"
    deleted_any=true
else
    echo "Ярлык не найден: $DESKTOP_FILE"
fi

if [ "$deleted_any" = true ]; then
    echo "[✓] Удаление завершено."
else
    echo "[!] Программа не была установлена."
fi
