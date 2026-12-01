#!/bin/csh
#FORMATO csh ./script_gen.sh $ejecutable $ini $fin $salto
set ini = $2
set fin = $3
set inc = $4
set ejecutable = $1
set salida = "$1.dat"

echo "" >>  $salida
echo "Información dada en $salida"
while ( $ini < $fin )
    ./$ejecutable 42 $ini >> $salida
    echo "- Iteración $ini, realizado."
    @ ini = $ini + $inc
end


