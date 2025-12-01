#!/bin/bash
if [ $# -ne 2 ]; then
    echo "Erreur : il faut exactement 2 arguments."
    exit 1
fi
if [ "$1" != "leaks" ] && [ "$1" != "histo" ]; then
    echo "Erreur : le premier argument doit être 'leaks' ou 'histo'."
    exit 2
fi
if [ "$1" = "histo" ] then
	if [ $2 != "max" ] && [ "$2" != "src" ] && [ "$2" != "real" ]; then
		echo "Erreur : votre deuxième armgument est invalide"
		exit 3
	fi
	if [ $2 = "max" ] then
		awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {OFS=" "; print $2, $4}' c-wildwater_v0.dat | sed 's/.*#//' > vol_max.dat
	
	fi
fi
		
