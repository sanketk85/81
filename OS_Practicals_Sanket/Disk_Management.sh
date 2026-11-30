#!/bin/bash
echo "===== DISK MANAGEMENT ====="
echo "Disk space:"
df -h
echo
echo "Disk usage status (warning at 80%):"
df -P | awk 'NR>1 {
    usage=$5
    gsub("%","",usage)
    if (usage >= 80) print $6, "WARNING"
    else print $6, "OK"
}'
