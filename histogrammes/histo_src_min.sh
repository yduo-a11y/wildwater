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

set xtics rotate by 90

plot "${DATAFILE}" using 2:xtic(strcol(1)) with boxes title "Volumes"




EOF
