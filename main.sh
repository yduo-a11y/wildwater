#!/bin/bash
SECONDS=0  # initialise le compteur

if [ $# -ne 2 ]; then
    echo "Erreur : il faut exactement 2 arguments."
    echo "Le programme a mis $SECONDS secondes."
    exit 1
fi
if [ "$1" != "leaks" ] && [ "$1" != "histo" ]
then
    echo "Erreur : le premier argument doit être '-leaks' ou '-histo'."
    echo "Le programme a mis $SECONDS secondes."
    exit 2
fi
# cas si $1=histo
if [ "$1" = "histo" ] 
then
	if [ $2 != "max" ] && [ "$2" != "src" ] && [ "$2" != "real" ]; then
		echo "Erreur : votre deuxième armgument est invalide"
		echo "Le programme a mis $SECONDS secondes."
		exit 3
		
	fi
	# cas histo max
	if [ $2 = "max" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {OFS=" "; print $2, $4}' c-wildwater_v0.dat | sort -t" " -k1 -r > vol_max.dat
		bash histo_max.sh vol_max.dat
		echo "Le programme a mis $SECONDS secondes."
	#cas histo src
	elif [ $2 = "src" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {OFS=" "; print $3, $4}' c-wildwater_v0.dat | sed 's/.*#//' | sort -t" " -k1 > vol_captation.txt
		
		
		echo "Le programme a mis $SECONDS secondes."
	#cas histo real
	elif [ $2 = "real" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {OFS=" "; print $3, $4, $5}' c-wildwater_v0.dat | sed 's/.*#//' | sort -t" " -k1 > vol_traitement.dat
		
		
		echo "Le programme a mis $SECONDS secondes."
	fi	
# cas si $2=leaks
else
	a="$2"
	b="${2#*#}" #identifiant simplifié
	awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {OFS=" "; print $2}' c-wildwater_v0.dat | sed 's/.*#//' | sort -t" " -k1 -r > verif_exixistence_usine.dat
	if awk -F'\t' -v id="$b" '$1==id {found=1} END {exit !found}' verif_exixistence_usine.dat; then #vérification de l'existence de l'identifiant de l'usine
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {OFS=" "; print $3, $4, $5}' c-wildwater_v0.dat | sed 's/.*#//' | sort -t" " -k1 > vol_reel_usine
		awk -F';' '!(($1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" ) || ($1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-"))' c-wildwater_v0.dat > reste.tmp
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4="-" && $5!="-" {OFS=" "; print $2, $3, $5}' reste.tmp > jonction.tmp
	else
		echo "$a;-1" >> leaks.dat
		echo "Le programme a mis $SECONDS secondes."

	fi





fi

	
	


		
