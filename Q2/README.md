# Question 2

## Objective
Write a C program that creates a child process using `fork()`, monitors its execution, prevents zombie processes, and terminates unresponsive children using signals.

## Commands Used

### vim
Used to write `process_monitor.c`, containing the fork, monitoring loop, and signal-handling logic.

### gcc
Compiled `process_monitor.c` into the executable `process_monitor`.

### ./process_monitor
Executed the program. The child (PID 67944) started and ran past the 5-second timeout, so the parent sent `SIGKILL` and reaped it.

### ./process_monitor > output.txt
Re-ran the program with standard output redirected to `output.txt` for logging.

## Redirection Operators Used
- `>` : Redirected the program's output into `output.txt` instead of the terminal.

## Files Created
- `process_monitor.c`
- `process_monitor` (compiled binary)
- `output.txt`

## Result
The parent (PID unshown, child PID 67944) monitored the child via `waitpid()` with `WNOHANG`. Since the child's simulated task exceeded the 5-second timeout, the parent sent `SIGKILL` and reaped it immediately afterward, leaving no zombie process.

---

## Justification

`fork()` creates the child process, which runs a simulated long task via `sleep(10)`. Rather than blocking with `wait()`, the parent polls the child's status every second using `waitpid(pid, &status, WNOHANG)`, allowing it to track elapsed time concurrently. Once the elapsed time reaches the 5-second timeout, the parent sends `SIGKILL` to terminate the unresponsive child, then calls `waitpid()` again to reap it. This reaping step is what prevents the zombie process: without it, the terminated child's exit status would remain in the process table until explicitly collected by the parent.
