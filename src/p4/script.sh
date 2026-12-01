#!/bin/bash
ejecutable=$1
salida="${ejecutable}.dat"
max_colores=4

echo "Limpiando archivo $salida..."
echo "" > $salida

for fichero in data/*.txt; do
    echo "- Evaluando $fichero..."
    ./$ejecutable $fichero $max_colores >> $salida
done

echo "¡Todos los datos guardados correctamente!"