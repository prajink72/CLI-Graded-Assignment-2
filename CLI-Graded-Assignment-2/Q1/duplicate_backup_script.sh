#!/bin/bash

# Directories and output files
SUBMISSIONS_DIR="./submissions"
BACKUP_DIR="./backup"
REPORT_FILE="report.txt"
ERROR_FILE="errors.txt"

mkdir -p "$BACKUP_DIR"
> "$REPORT_FILE"
> "$ERROR_FILE"

total_processed=0
total_duplicates=0
total_backed_up=0

declare -A seen_hashes

for file in "$SUBMISSIONS_DIR"/*; do
    if [ -f "$file" ]; then
        total_processed=$((total_processed + 1))
        hash=$(md5sum "$file" 2>>"$ERROR_FILE" | awk '{print $1}')

        if [ -z "$hash" ]; then
            echo "Error hashing file: $file" >> "$ERROR_FILE"
            continue
        fi

        if [ -n "${seen_hashes[$hash]}" ]; then
            total_duplicates=$((total_duplicates + 1))
            echo "Duplicate found: $file (matches ${seen_hashes[$hash]})" >> "$REPORT_FILE"
        else
            seen_hashes[$hash]="$file"
            cp "$file" "$BACKUP_DIR/" 2>>"$ERROR_FILE"
            if [ $? -eq 0 ]; then
                total_backed_up=$((total_backed_up + 1))
            else
                echo "Error backing up file: $file" >> "$ERROR_FILE"
            fi
        fi
    fi
done

{
    echo "Submission Processing Report"
    echo "-----------------------------"
    echo "Total files processed: $total_processed"
    echo "Duplicate files found: $total_duplicates"
    echo "Unique files backed up: $total_backed_up"
} >> "$REPORT_FILE"

echo "Processing complete. See $REPORT_FILE and $ERROR_FILE for details."
