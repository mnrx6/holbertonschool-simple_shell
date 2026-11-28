# simple_shell

A small UNIX command interpreter written in C. It reads a line, splits it into words, looks the command up in `PATH`, and runs it in a child process with `fork` and `execve`. I built it with Arif Almusharafi as a pair project at Holberton School, to see what a shell actually does between the prompt and the output.

## Features

- Interactive mode with a `($) ` prompt. The prompt only prints when input comes from a terminal (`isatty`), so piped input runs without it.
- Runs commands by name through a `PATH` search, or directly when the command contains a `/` (for example `/bin/ls` or `./script`).
- Passes arguments through to the program.
- Built-ins: `exit` and `env`.
- Prints `./hsh: 1: qwerty: not found` style errors, including the line count, and sets the status to 127 for unknown commands.
- Exits cleanly on end of file (Ctrl+D).

## Tech stack

- C (gnu89), compiled with GCC
- System calls: `fork`, `execve`, `wait`, `access`
- `getline` and `strtok` from the C library

## Getting started

### Prerequisites

Linux or another UNIX-like system with GCC.

### Installation

```bash
git clone https://github.com/mnrx6/holbertonschool-simple_shell.git
cd holbertonschool-simple_shell
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

### Run

Interactive mode:

```bash
./hsh
```

```text
($) ls -l
($) /bin/echo hello
($) env
($) exit
```

Non-interactive mode:

```bash
echo "ls -l" | ./hsh
```

A command that is not found:

```text
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

The manual page is in the repo:

```bash
man ./man_1_simple_shell
```

## How it works

```mermaid
flowchart TD
    A["Prompt ($) when stdin is a terminal"] --> B[getline reads a line]
    B -- end of file --> X[Free the line and exit with the last status]
    B --> C[get_args splits it on spaces]
    C --> D{Built-in?}
    D -- exit --> X
    D -- env --> E[Print the environment] --> A
    D -- no --> P[find_command searches PATH]
    P -- not found --> N[Print not found, status 127] --> A
    P -- found --> K[fork]
    K --> CH[Child runs execve]
    K --> PA[Parent waits for the child] --> A
```

## Project structure

```text
.
├── main.c              # read loop, prompt, built-ins, error messages
├── get_args.c          # splits the input line into arguments
├── path.c              # get_path() and find_command(): the PATH lookup
├── run_command.c       # launch_command(): fork, execve, wait
├── shell.h             # headers and prototypes
├── man_1_simple_shell  # man page
└── AUTHORS
```

## Challenges and what I learned

- **Who frees what.** `find_command` always returns a string on the heap, even when the user typed a full path, so `launch_command` can free it the same way every time.
- **Exit status.** The child's status from `wait` is not the exit code. The shell reads it with `WIFEXITED` and `WEXITSTATUS`, and returns 127 when a command can't be found, the same code `sh` uses.
- **`strtok` changes its input.** The `PATH` value is copied before splitting it on `:`. Splitting it in place would cut up the environment itself.

## Known limitations

- `env` only prints the environment the first time it runs in a session. The loop index in `main.c` is set to 0 once, before the read loop, and never reset, so later `env` calls print nothing.
- Arguments are split on spaces only. Tabs, quotes, and escape characters are not handled.
- No `;`, `&&`, `||`, pipes, redirections, variables, or aliases.
- No `cd` built-in.
- `exit` ignores arguments and exits with the status of the last command.
- The argument array has 80 slots and `get_args` does not check that limit, so a line with more than 79 words writes past it.

## Future improvements

- Fix the `env` bug by resetting the index on every call.
- Add `cd`, `setenv`, and `unsetenv`.
- Allocate the argument array to fit the line instead of using a fixed size.
- Split on tabs as well as spaces.

## Authors

- Abdulrahman Alfahad ([@mnrx6](https://github.com/mnrx6))
- Arif Almusharafi
