#!/bin/bash
START_MS=$(date +%s%3N)  # initialise le compteur

if [ $# -ne 3 ]; then # vérifie que le nombre d'argument est valide
    echo "Erreur : il faut exactement 3 arguments."
    END_MS=$(date +%s%3N)
    DURATION=$((END_MS - START_MS))
    echo "Le programme a mis ${DURATION} ms."

    exit 1
fi
if [ ! -f "$1" ]; then #vérifie que le fichier existe
    echo "Erreur : fichier introuvable $1 fichier introuvable"
    END_MS=$(date +%s%3N)
    DURATION=$((END_MS - START_MS))
    echo "Le programme a mis ${DURATION} ms."
    exit 5
fi
if [ "$2" != "leaks" ] && [ "$2" != "histo" ] # vérifie que le deuxième argument est valide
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
	if [ $3 != "max" ] && [ "$3" != "src" ] && [ "$3" != "real" ]; then # vérifie que le troisième argument est valide
		echo "Erreur : votre troisieme argument est invalide"
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
		exit 3
		
	fi
	# cas histo max
	if [ $3 = "max" ]
	then
		awk -F';' -v OFS=';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {print $2, $4}' $1 > vol_max.dat # selection des lignes contenants des usines en ne gardant que leur idantifiant et leur capacité max
		make clean
		make 
		./projet 2 > vol_max.tmp
		
		
		if [ $? -ne 0 ] || [ ! -s vol_max.tmp ]; then
    			echo "Erreur compilation histo"
    			END_MS=$(date +%s%3N)
    			DURATION=$((END_MS - START_MS))
    			echo "Le programme a mis ${DURATION} ms."
    			exit 1
		fi
		mv vol_max.tmp vol_max.dat
			
		head -n 1 "vol_max.dat" > vol_max.tmp 
		tail -n +2 "vol_max.dat" | sort -t";" -k1,1r >> vol_max.tmp # trie du fichier par ordre alphabétique inverse
		mv vol_max.tmp vol_max.dat
		
		tail -n +2 "vol_max.dat" | sort -t";" -k2,2nr | head -n 10 > vol_max_max.dat # selection des 10 plus grandes données
		awk -F';' 'NR>1 { print $2 ";" $0 }' vol_max.dat | sort -g | head -n 50 | cut -d';' -f2- > vol_max_min.dat # selection des 50 plus petites données	
		bash histogrammes/histo_max_max.sh vol_max_max.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_max_max.dat c'est bien passer"
   			xdg-open vol_max_max.png
		else
			echo "Erreur lors de la création de vol_max_max.dat"
		fi
		bash histogrammes/histo_max_min.sh vol_max_min.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_max_min.dat c'est bien passer"
   			xdg-open vol_max_min.png
		else
			echo "Erreur lors de la création de l'histogramme de vol_max_min.dat"
		fi
		rm vol_max_max.dat
		rm vol_max_min.dat
		
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	#cas histo src
	elif [ $3 = "src" ]
	then
		awk -F';' -v OFS=';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {print $3, $4}' $1 > vol_captation.dat # selection des lignes contenants des sources en ne gardant que le nom des usines et leur quantité capté
		
		make clean
		make 
		./projet 1 > vol_captation.tmp
		
		
		if [ $? -ne 0 ] || [ ! -s vol_captation.tmp ]; then
    			echo "Erreur compilation histo"
    			END_MS=$(date +%s%3N)
    			DURATION=$((END_MS - START_MS))
    			echo "Le programme a mis ${DURATION} ms."
    			exit 1
		fi
		
		mv vol_captation.tmp vol_captation.dat	
					
		head -n 1 "vol_captation.dat" > vol_captation.tmp
		tail -n +2 "vol_captation.dat" | sort -t";" -k1,1r  >> vol_captation.tmp
		mv vol_captation.tmp vol_captation.dat
 		
		tail -n +2 "vol_captation.dat" | sort -t";" -k2,2nr | head -n 10 > vol_src_max.dat 
		awk -F';' 'NR>1 { print $2 ";" $0 }' vol_captation.dat | sort -g | head -n 50 | cut -d';' -f2- > vol_src_min.dat
		
		bash histogrammes/histo_src_max.sh vol_src_max.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_src_max.dat c'est bien passer"
   			xdg-open vol_src_max.png
		else
			echo "Erreur lors de la création de l'histogramme devol_src_max.dat"
		fi
		bash histogrammes/histo_src_min.sh vol_src_min.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_src_min.dat c'est bien passer"
   			xdg-open vol_src_min.png
		else
			echo "Erreur lors de la création de l'histogramme de vol_src_min.dat"
		fi
		rm vol_src_max.dat
		rm vol_src_min.dat

		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	#cas histo real
	elif [ $3 = "real" ]
	then
		awk -F';' -v OFS=';' '$1=="-" && $2!="-" && $3!="-" && $4!="-" && $5!="-" {print $3, $4, $5}' $1 > vol_real.dat # selection des lignes contenants des sources en ne gardant que le nom des usines, leur quantité capté et le % de fuite
		
		
		make clean
		make 
		./projet 3 > vol_real.tmp
		
		if [ $? -ne 0 ] || [ ! -s vol_real.tmp ]; then
    			echo "Erreur compilation histo"
    			END_MS=$(date +%s%3N)
    			DURATION=$((END_MS - START_MS))
    			echo "Le programme a mis ${DURATION} ms."
    			exit 1
		fi
		
		mv vol_real.tmp vol_real.dat
		
		
		
		head -n 1 "vol_real.dat" > vol_real.tmp
		tail -n +2 "vol_real.dat" | sort -t";" -k1,1r  >> vol_real.tmp
		mv vol_real.tmp vol_real.dat
 		
 		tail -n +2 "vol_real.dat" | sort -t";" -k2,2nr | head -n 10 > vol_real_max.dat
		awk -F';' 'NR>1 { print $2 ";" $0 }' vol_real.dat | sort -g | head -n 50 | cut -d';' -f2- > vol_real_min.dat
		bash histogrammes/histo_real_max.sh vol_real_max.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_real_max.dat c'est bien passer"
   			xdg-open vol_real_max.png
		else
			echo "Erreur lors de la création de l'histogramme de vol_real_max.dat"
		fi
		bash histogrammes/histo_real_min.sh vol_real_min.dat
		if [ $? -eq 0 ]; then
   			echo "La création de l'histogramme de vol_real_min.dat c'est bien passer"
   			xdg-open vol_real_min.png
		else
			echo "Erreur lors de la création de l'histogramme de vol_real_min.dat"
		fi
		rm vol_real_max.dat
		rm vol_real_min.dat		
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."
	fi	
# cas si $2=leaks
else
	awk -F';' '$1=="-" && $2!="-" && $3=="-" && $4!="-" && $5=="-" {print $2}' $1 > verif_existence_usine.dat
	if awk -F'\t' -v id="$3" '$1==id {found=1} END {exit !found}' verif_existence_usine.dat; then #vérification de l'existence de l'identifiant de l'usine
		rm verif_existence_usine.dat
		awk -F';' -v OFS=';' -v id="$3" '$1=="-" && $2!="-" && $3==id && $4!="-" && $5!="-" { print $4, $5 }' "$1" > sources_usine_leaks.dat # création du fichier contenant les sources de l'usine souhaiter
		awk -F';' -v OFS=';' -v id="$3" '$1=="-" && $2==id && $3!="-" && $4=="-" && $5!="-" { print $2, $3, $5 }' "$1" > jonctions_leak.dat # création du fichier contenant les stockages de l'usine souhaiter
		awk -F';' -v OFS=';' -v id="$3" '$1==id && $2!="-" && $3!="-" && $4=="-" && $5!="-" { print $2, $3, $5 }' "$1" >> jonctions_leak.dat # ajout des lignes contenant les jonctions de l'usine souhaiter				
		[ -f leaks.dat ] || echo "identifiants;Leak volume (M.m3.year-1)" > leaks.dat
		make -C leaks fclean	
		make -C leaks
		./leaks/leak "$3" >> leaks.dat
								
		if [ $? -ne 0 ]; then
    			echo "Erreur compilation leak"
    			exit 1
		else
			echo "Traitement réussi regarder dans leaks.dat"
		fi
		
		
		rm sources_usine_leaks.dat
		rm jonctions_leak.dat		
		[ -f leaks.dat ] || echo "identifiants;Leak volume (M.m3.year-1)" > leaks.dat # vérifie si le fichier a déjà été créer précédemment
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."

	else
		rm verif_existence_usine.dat
		[ -f leaks.dat ] || echo "identifiants;Leak volume (M.m3.year-1)" > leaks.dat
		echo "$3;-1" >> leaks.dat
		echo "L'identifiant de l'usine passé en parametre est incorrecte"
		END_MS=$(date +%s%3N)
    		DURATION=$((END_MS - START_MS))
    		echo "Le programme a mis ${DURATION} ms."

	fi





fi

	
	


		
