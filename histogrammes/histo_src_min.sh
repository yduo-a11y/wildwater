#!/bin/bash

# Vérification des arguments



DATAFILE="$1"


# Préparation fichiers

BASENAME="${DATAFILE%.*}"
OUTPNG="${BASENAME}.png"



gnuplot <<EOF
set terminal pngcairo size 1200,700 enhanced font 'Arial,12'
set output "${OUTPNG}"

set title "Histogramme des 50 plus petits volumes d'eau venant des sources "
set xlabel "Identifiants"
set ylabel "Volume (en millions de m³)"
set datafile separator ";"
set boxwidth 0.5
set style fill solid 1.0

unset xtics
set grid ytics

plot "${DATAFILE}" using 2 with boxes lc rgb "#7FFFD4" notitle,"" using 0:(0):(strcol(1)) with labels rotate by 90 offset 0,7 notitle
     




EOF
