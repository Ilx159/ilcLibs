#!/bin/sh

DEST="/usr/local/include/ilcLibs"

mkdir -p "$DEST" || { echo "Erro: sem permissão para criar $DEST. Use sudo."; exit 1; }

count=0
for f in libs/ilc*/*.h; do
    cp -f "$f" "$DEST/$(basename "$f")" && count=$((count + 1))
done

echo "$count lib(s) instalada(s) em $DEST"
