#!/bin/bash

cmd="./out/edger big.ppm out.ppm"
runs=100
times=()

for i in $(seq 1 $runs); do
    total=$( { /usr/bin/time -f "%e" $cmd >/dev/null; } 2>&1 )
    total=${total/,/.}
    echo "$total"
    times+=("$total")
done

min=${times[0]}
max=${times[0]}
sum=0

for t in "${times[@]}"; do
    if (( $(echo "$t < $min" | bc -l) )); then
        min=$t
    fi
    if (( $(echo "$t > $max" | bc -l) )); then
        max=$t
    fi
    sum=$(echo "$sum + $t" | bc -l)
done

avg=$(echo "scale=6; $sum / $runs" | bc -l)

echo "Runs: $runs"
echo "Average: $avg s"
echo "Min:     $min s"
echo "Max:     $max s"