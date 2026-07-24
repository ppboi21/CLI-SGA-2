#!/bin/bash

processed=0
duplicates=0
backedup=0

mkdir -p backup
> report.txt
> errors.log

declare -A hashes

for file in submissions/*
do
    if [ -f "$file" ]; then
        ((processed++))

        hash=$(md5sum "$file" 2>>errors.log | awk '{print $1}')

        if [[ -z "${hashes[$hash]}" ]]; then
            hashes[$hash]=1
            cp "$file" backup/ 2>>errors.log
            ((backedup++))
        else
            ((duplicates++))
        fi
    fi
done

echo "Files Processed: $processed" > report.txt
echo "Duplicate Files: $duplicates" >> report.txt
echo "Files Backed Up: $backedup" >> report.txt

echo "Process Completed."

