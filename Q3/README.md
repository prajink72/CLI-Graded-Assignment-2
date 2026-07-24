# Question 3

## Objective
Design the logic of a program using low-level Linux system calls (`open()`, `read()`, `write()`, `lseek()`, `close()`) to create a file, write employee records, update a specific record without rewriting the whole file, and retrieve records efficiently.

## Commands Used

### vim
Used to write `employee_records.c`, defining the `Employee` struct and the read/write/update logic.

### gcc
Compiled `employee_records.c` into the executable `employee_records`.

### ./employee_records
Executed the program. It wrote 3 records (Alia, Karan, Rishi), updated Karan's salary in place, then read and printed all records from the start of the file.

### ./employee_records > output.txt
Re-ran the program with output redirected into `output.txt`.

## Redirection Operators Used
- `>` : Redirected the program's printed output into `output.txt`.

## Files Created
- `employee_records.c`
- `employee_records` (compiled binary)
- `employees.dat` (binary record file)
- `output.txt`

## Result
3 employee records were written to `employees.dat`. Karan's salary was updated from 52000.00 to 60000.00 using `lseek()` to jump directly to that record's offset, without touching Alia's or Rishi's records. All 3 records were then read back correctly, confirming the update.

---

## Justification

`open()` with `O_CREAT | O_RDWR | O_TRUNC` creates `employees.dat` and opens it for reading and writing. `write()` appends each fixed-size `Employee` struct sequentially. Because every record occupies the same number of bytes, `lseek(fd, 1 * sizeof(Employee), SEEK_SET)` calculates Karan's exact byte offset and moves the file pointer there directly, so `write()` overwrites only that record instead of rewriting the file. `lseek(fd, 0, SEEK_SET)` then resets the pointer to the start, and `read()` retrieves records sequentially into `emp` for display. `close()` releases the file descriptor once all operations are complete.
