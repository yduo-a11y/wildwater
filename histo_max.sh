#!/bin/bash

# Vérification des arguments



DATAFILE="$1"


# Préparation fichiers

BASENAME="${DATAFILE%.*}"
OUTPNG="${BASENAME}.png"

TMPFILE=$(mktemp)

# Tri + extraction
sort -k3,3n "$DATAFILE" | head -n 5 > "$TMPFILE"
sort -k3,3n "$DATAFILE" | tail -n 5 >> "$TMPFILE"

# Vérification contenu
echo "[INFO] Données sélectionnées :"
cat "$TMPFILE"

# Génération du PNG


gnuplot <<EOF
set terminal pngcairo size 1200,700 enhanced font 'Arial,12'
set output "${OUTPNG}"

set title "Histogramme des 5 plus petits et 5 plus grands volumes"
set xlabel "Identifiants"
set ylabel "Volume (en milliers de m³)"

set boxwidth 0.5
set style fill solid 1.0


plot "${TMPFILE}" using 3:xtic(strcol(1) . " " . strcol(2)) with boxes title "Volumes"
EOF

# Nettoyage
rm "$TMPFILE"


