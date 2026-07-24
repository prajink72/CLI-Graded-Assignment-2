# Question 1

## Objective
Write a shell script that identifies duplicate submissions, backs up unique files, generates a processing report, and logs errors separately.

## Commands Used

### mkdir -p
Created the `submissions` directory to hold sample student files.

### echo
Created five sample submission files (`student1.txt`–`student5.txt`), with `student1.txt` and `student5.txt` given identical content to simulate a duplicate.

### cat
Displayed the contents of all five files to confirm the duplicate content before running the script.

### vim
Used to write `duplicate_backup_script.sh`, containing the logic for hashing, backup, reporting, and error logging.

### chmod 755
Changed the script's permissions from `rw-rw-r--` to `rwxr-xr-x`, making it executable.

### ./duplicate_backup_script.sh
Executed the script. It processed all files, detected one duplicate, and confirmed completion with a message pointing to `report.txt` and `errors.txt`.

### ls
Verified that `backup/`, `errors.txt`, and `report.txt` were generated after execution.

### cat (report and errors)
Displayed `errors.txt` (empty, no failures) and `report.txt`, confirming the duplicate detected and the final summary counts.

## Redirection Operators Used
- `>` : Created `student1.txt`–`student5.txt`, and initialized `report.txt`/`errors.txt` at script start.
- `>>` : Appended the duplicate entry and summary to `report.txt`.
- `2>>` : Redirected error output from `md5sum` and `cp` into `errors.txt`.

## Files Created
- `duplicate_backup_script.sh`
- `report.txt`
- `errors.txt`
- `submissions/` (student1.txt–student5.txt)
- `backup/` (student1.txt, student2.txt, student3.txt, student4.txt)

## Result
Out of 5 files processed, 1 duplicate was found (`student5.txt` matched `student1.txt`), and 4 unique files were backed up. No errors were logged.

---

## Justification

Duplicates are identified using `md5sum`, which generates a checksum per file; matching checksums indicate identical content regardless of filename. An associative array (`seen_hashes`) tracks checksums already seen, so only the first copy of each unique file is backed up with `cp`. Redirection builds the audit trail: `>` initializes `report.txt` and `errors.txt` at the start of each run, `>>` appends duplicate entries and the final summary as processing continues, and `2>>` isolates any command failures into `errors.txt` without disrupting the main report.
