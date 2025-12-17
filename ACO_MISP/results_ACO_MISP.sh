
#!/usr/bin/env bash
set -euo pipefail

OUT="results_ACO_MISP.csv"
ACO_ALGORITHM="./ACO_MISP.exe"
DATASET_ROOT="./dataset_grafos_no_dirigidos"
echo "Size,Density,Number,ACO_Value,ACO_Time" > "$OUT"

for X in 1000 2000 3000; do
  for Y in 0.{1..9}; do
    for Z in {1..30}; do
      echo "Size $X ; Density $Y ; Iteration $Z :"
      FILE=./dataset_grafos_no_dirigidos/new_"$X"_dataset/erdos_n"$X"_p0c"$Y"_"$Z".graph
      IFS=, read -r R1 R2 < <(./ACO_MISP.exe -i "$FILE" -t 10 -a 4 -b 2 -p 0.2)
      echo "$X,$Y,$Z,$R1,$R2" >> "$OUT"
    done
  done
done
