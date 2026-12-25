# Student Record Management System

A modular, menu-driven Student Record Management System written in C using a singly linked list, dynamic memory allocation, input validation, sorting, in-place list reversal, and plain-text file persistence (`student.dat`).

## Project Structure

| File | Responsibility |
| :--- | :--- |
| `student.h` | `struct student` (`ST`) definition, `DATA_FILE` macro, `headptr` declaration, and function prototypes. |
| `stud_main.c` | Program entry point, startup data loading, and case-insensitive main menu loop. |
| `stud_add.c` | Dynamic node allocation (`calloc`), input validation, and order-independent smallest-unused roll number assignment. |
| `stud_del.c` | Single-record deletion by roll number or name (with duplicate-name selection) and delete-all memory cleanup. |
| `stud_show.c` | Formatted tabular display of all student records. |
| `stud_mod.c` | Record modification (by roll number, name, or percentage), in-place list reversal, and sorting (by name or percentage). |
| `stud_save.c` | Saving/loading records in `student.dat` and handling the save-and-exit / exit-without-saving flow. |
| `makefile` | Builds the `student` executable with `-Wall -Wextra` and tracks `student.h` dependencies. |

## Menu Options

| Option | Action |
| :--- | :--- |
| `a/A` | Add a new student record (automatically assigns the smallest unused positive roll number). |
| `d/D` | Delete a record by roll number (`R/r`) or name (`N/n`, with roll-number confirmation on duplicates). |
| `s/S` | Display all student records in tabular format. |
| `m/M` | Modify a record by roll number (`R/r`), name (`N/n`), or percentage (`P/p`). |
| `v/V` | Save current records to `student.dat`. |
| `e/E` | Exit menu: Save and exit (`S/s`) or Exit without saving (`E/e`). |
| `t/T` | Sort the list alphabetically by name (`N/n`) or by percentage descending (`P/p`). |
| `l/L` | Delete all records from memory (leaves `student.dat` unchanged until an explicit save). |
| `r/R` | Reverse the singly linked list in place. |

## Compilation & Execution

### Using `make` (Recommended)

```bash
make
./student
```

To clean object files and the compiled binary:

```bash
make clean
```

### Manual Compilation with `gcc`

```bash
gcc -Wall -Wextra stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c -o student
./student
```

## Data Persistence (`student.dat`)

- Records are stored in `student.dat` using a pipe-delimited plain-text format (`rollno|name|percentage`), supporting multi-word student names.
- On startup, if `student.dat` exists, all saved records are automatically loaded into the linked list; otherwise, the program starts with an empty list.
- Selecting `l/L` clears only the in-memory list; `student.dat` is updated only when saving via `v/V` or `e/E` -> `S/s`.

## Memory Management

- Every node is dynamically allocated on creation and released with `free()` upon deletion.
- All remaining nodes are freed before exit on both `S/s` and `E/e` paths.
- Verified with Valgrind (`valgrind --leak-check=full ./student`) with 0 leaks and 0 memory errors.
