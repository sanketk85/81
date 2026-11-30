#!/bin/bash

echo "=============================================="
echo "        DISK SPACE USAGE MONITORING"
echo "=============================================="

read -p "Enter usage threshold (%): " threshold

if ! [[ "$threshold" =~ ^[0-9]+$ ]] || [ "$threshold" -gt 100 ]
then
    echo "Invalid threshold."
    exit 1
fi

printf "%-25s %-10s %-10s %-10s %-10s %-20s\n" \
"File System" "Total" "Used" "Available" "Usage" "Mount Point"

df -h | tail -n +2 | while read filesystem total used available usage mountpoint
do
    usage_value=${usage%\%}

    printf "%-25s %-10s %-10s %-10s %-10s %-20s\n" \
    "$filesystem" "$total" "$used" "$available" "$usage" "$mountpoint"

    if [ "$usage_value" -gt "$threshold" ]
    then
        echo "WARNING: $filesystem usage is above $threshold%."
    fi
done
