#!/bin/bash
set -e

DESKTOP_DIR=$(xdg-user-dir DESKTOP)
DEST="$DESKTOP_DIR/Shifr_RGR"
DESKTOP_FILE="$DESKTOP_DIR/Shifr_RGR.desktop"

echo "[+] Установка Shifr_RGR..."

# Проверка собранных файлов
if [ ! -f build/Shifr_RGR ]; then
    echo "Ошибка: build/Shifr_RGR не найден. Сначала выполните 'make'."
    exit 1
fi

for lib in libsimple_replacement.so libtable_cipher.so libvernam_cipher.so; do
    if [ ! -f build/$lib ]; then
        echo "Ошибка: отсутствует библиотека build/$lib"
        exit 1
    fi
done

# Удаляем старую версию
rm -rf "$DEST"
rm -f "$DESKTOP_FILE"

# Копируем build в DEST
cp -r build "$DEST"

# Скрипт запуска
echo "#!/bin/bash
cd \"\$(dirname \"\$0\")\"
./Shifr_RGR
" > "$DEST/run.sh"
chmod +x "$DEST/run.sh"

# Создаём .desktop ярлык
echo "[Desktop Entry]
Name=Shifr_RGR
Comment=Шифрование и дешифрование файлов
Exec=$DEST/run.sh
Icon=utilities-terminal
Terminal=true
Type=Application
Categories=Utility;" > "$DESKTOP_FILE"
chmod +x "$DESKTOP_FILE"

echo "[✓] Установка завершена!"
echo "Папка: $DEST"
echo "Ярлык: $DESKTOP_FILE"
