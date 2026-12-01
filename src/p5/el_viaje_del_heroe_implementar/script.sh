#!/bin/csh
#FORMATO csh ./script_gen.sh $ejecutable $salida.dat $ini $fin $salto
set ini = $3
set fin = $4
set inc = $5
set ejecutable = $1
set salida = $2

echo "" >>  $salida
echo "Información dada en $salida"
while ( $ini < $fin )
    ./generador $ini mapa.txt
    ./$ejecutable mapa.txt >> $salida
    echo "- Iteración $ini, realizado."
    @ ini = $ini + $inc
end


