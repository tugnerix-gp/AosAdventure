#!/usr/bin/env bash
set -e

# Pfad zum projects-Ordner (dort, wo dieses Skript liegt)
REPO_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ARDUINO_LIBS="$HOME/Arduino/libraries"

mkdir -p "$ARDUINO_LIBS"

echo "Suche Libraries in: $REPO_DIR"
echo "Zielverzeichnis:    $ARDUINO_LIBS"
echo "----------------------------------------"

# Alle library.properties finden (ignoriert versteckte .git/.svn Ordner)
find "$REPO_DIR" -not -path '*/.*' -name "library.properties" | while read -r prop_file; do
    lib_dir="$(dirname "$prop_file")"
    lib_name="$(basename "$lib_dir")"
    target="$ARDUINO_LIBS/$lib_name"

    if [ -L "$target" ]; then
        # Bestehenden Symlink aktualisieren
        rm "$target"
        ln -s "$lib_dir" "$target"
        echo "[AKTUALISIERT] $lib_name -> $lib_dir"
    elif [ -e "$target" ]; then
        # Warnung, falls bereits ein echter Ordner existiert
        echo "[ÜBERSPRUNGEN] $lib_name existiert bereits als echter Ordner!"
    else
        ln -s "$lib_dir" "$target"
        echo "[VERLINKT]     $lib_name -> $lib_dir"
    fi
done

echo "----------------------------------------"
echo "Fertig!"
