# Question 4

## Objective
Design a command pipeline that monitors a log file, extracts ERROR entries in real time, maintains a separate report file, and suppresses unnecessary output using pipes, `grep`, `tail`, redirection, and `/dev/null`.

## Commands Used

### vim
Used to create `server.log` with 6 initial entries (4 INFO, 2 ERROR).

### echo (append)
Added 4 more log entries to `server.log` using `>>`, simulating new activity being logged over time.

### tail -n 20 server.log 2>/dev/null | grep --line-buffered "ERROR:" | tee -a error_report.txt
Executed the monitoring pipeline. It read the last 20 lines of `server.log`, filtered out everything except `ERROR:` entries, and displayed them on screen while simultaneously appending them to `error_report.txt`.

### ls
Verified that `error_report.txt` and `server.log` were present in the directory.

### cat error_report.txt
Displayed the report file, confirming only the 4 ERROR lines were captured.

### cat server.log
Displayed the full log, confirming both INFO and ERROR lines were present in the original source.

## Redirection / Pipe Operators Used
- `>>` : Appended new log entries to `server.log` without overwriting existing content.
- `|` : Passed output from `tail` into `grep`, and from `grep` into `tee`.
- `2>/dev/null` : Discarded any error output from `tail` (e.g. missing file), keeping the terminal output clean.
- `tee -a` : Displayed matched lines on screen while also appending them to `error_report.txt`.

## Files Created
- `server.log`
- `error_report.txt`

## Result
`server.log` contained 10 total entries (6 initial + 4 appended), of which 4 were ERROR lines. The pipeline correctly extracted all 4 ERROR entries to the terminal and to `error_report.txt`, while INFO entries were filtered out entirely.

---

## Justification

`tail -n 20 server.log` retrieves the most recent entries from the log, representing newly added activity without needing to scan the entire file. `2>/dev/null` discards any error messages `tail` might produce (e.g. a missing file), preventing irrelevant noise from cluttering the output. The pipe `|` passes this filtered stream into `grep --line-buffered "ERROR:"`, which extracts only lines matching the ERROR pattern; `--line-buffered` ensures each match is printed immediately rather than held in a buffer. A second pipe sends the ERROR lines into `tee -a error_report.txt`, which displays them on screen while simultaneously appending them to a separate report file — satisfying both the real-time visibility and persistent-reporting requirements in a single command chain.
