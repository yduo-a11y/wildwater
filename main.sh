#!/bin/bash
START_MS=$(date +%s%3N)  # initialise le compteur

if [ $# -ne 3 ]; then
    echo "Erreur : il faut exactement 3 arguments."
    END_MS=$(date +%s%3N)
    DURATION=$((END_MS - START_MS))
    echo "Le programme a mis ${DURATION} ms."

    exit 1
fi
if [ ! -f "$1" ]; then
    echo "Erreur : fichier introuvable $1 fichier introuvable"
    END_MS=$(date +%s%3N)
    DURATION=$((END_MS - START_MS))
    echo "Le programme a mis ${DURATION} ms."
    exit 5
fi
if [ "$2" != "leaks" ] && [ "$2" != "histo" ]
then
    echo "Erreur : le deuxième argument doit être 'leaks' ou 'histo'."
    END_MS=$(date +%s%3N)
    DURATION=$((END_MS - START_MS))
    echo "Le programme a mis ${DURATION} ms."
    exit 2
fi
# cas si $1=histo
if [ "$2" = "histo" ] 
then
	if [ $3 != "max" ] && [ "$3" != "src" ] && [ "$3" != "real" ]; then
		echo "Erreur : votre troisieme argument est invalide"
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
		exit 3
		
	fi
	# cas histo max
	if [ $3 = "max" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {print $2, $4}' $1 > vol_max.dat
		/
		
		/
		head -n 1 "vol_max.dat" > vol_max.tmp
		tail -n +2 "vol_max.dat" | sort -t";" -k1,1r >> vol_max.tmp
		mv vol_max.tmp vol_max.dat
		rm vol_max.tmp
		tail -n +2 "vol_max.dat" | sort -t";" -k2,2nr | head -n 10 > vol_max_max.dat
		tail -n +2 "vol_max.dat" | sort -t";" -k2,2nr | tail -n 50 > vol_max_min.dat		
		bash histo_max_max.sh vol_max_max.dat
		bash histo_max_min.sh vol_max_min.dat
		rm vol_max_max.dat
		rm vol_max_min.dat
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	#cas histo src
	elif [ $3 = "src" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {print $3, $4}' $1 > vol_captation.dat 
		
		/tail -n +2 
		
		
		/
		head -n 1 "vol_captation.dat" > vol_captation.tmp
		tail -n +2 "vol_captation.dat" | sort -t";" -k1,1r  >> vol_captation.tmp
		mv vol_captation.tmp vol_captation.dat
 		rm vol_captation.tmp
		tail -n +2 "vol_captation.dat" | sort -t";" -k2,2nr | head -n 10 > vol_src_max.dat
		tail -n +2 "vol_captation.dat" | sort -t";" -k2,2nr | tail -n 50 > vol_src_min.dat
		bash histo_src_max.sh vol_src_max.dat
		bash histo_src_min.sh vol_src_min.dat
		rm vol_src_max.dat
		rm vol_src_min.dat
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	#cas histo real
	elif [ $3 = "real" ]
	then
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {print $3, $4, $5}' $1 | sort -t";" -k1 > vol_real.dat
		/
		
		/
		head -n 1 "vol_real.dat" > vol_real.tmp
		tail -n +2 "vol_real.dat" | sort -t";" -k1,1r  >> vol_real.tmp
		mv vol_real.tmp vol_real.dat
 		rm vol_real.tmp
 		tail -n +2 "vol_real.dat" | sort -t";" -k2,2nr | head -n 10 > vol_real_max.dat
		tail -n +2 "vol_real.dat" | sort -t";" -k2,2nr | tail -n 50 > vol_real_min.dat
		bash histo_real_max.sh vol_real_max.dat
		bash histo_real_min.sh vol_real_min.dat
		rm vol_real_max.dat
		rm vol_real_min.dat		
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	fi	
# cas si $2=leaks
else
	a="$3"
	awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {print $2}' $1 | sort -t" " -k1 -r > verif_exixistence_usine.dat
	if awk -F'\t' -v id="$A" '$1==id {found=1} END {exit !found}' verif_exixistence_usine.dat; then #vérification de l'existence de l'identifiant de l'usine
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {print $3, $4, $5}' $1 | sed 's/.*#//' | sort -t" " -k1 > vol_reel_usine
		awk -F';' '!(($1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" ) || ($1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-"))' c-wildwater_v0.dat > reste.tmp
		awk -F';' '$1=="-" && $2!="-" && $3!="-" && $4="-" && $5!="-" {OFS=" "; print $2, $3, $5}' reste.tmp > jonction.tmp
	else
		echo "$a;-1" >> leaks.dat
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."

	fi





fi

	
	


		
