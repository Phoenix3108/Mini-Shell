# Mini Shell

A Unix-like command line shell built from scratch in C++, implementing
core shell features using Linux system calls.

## Features

- **Command Execution** — Parses and executes any standard Linux command
with or without arguments (`ls -la`, `pwd`, `echo hello`)
- **Built-in Commands** — Handles `cd`, `help`, and `exit` directly in
the shell process without forking. `cd` with no argument goes to `$HOME`
- **Multi-stage Pipelines** — Chains any number of commands with `|`,
connecting each command's stdout to the next command's stdin through
`pipe()` and `dup2()` (`ls | grep o | wc -l`)
- **I/O Redirection** — Redirects stdout to a file with `>` and stdin
from a file with `<` using `open()` and `dup2()` (`ls > output.txt`, `sort < input.txt`)
- **Background Processes** — Runs processes in the background using `&`,
returning the prompt immediately (`sleep 10 &`)
- **Background Job Reaping** — Finished background jobs are collected with
`waitpid(-1, nullptr, WNOHANG)` at the start of every prompt, so they don't
stay around as zombie processes
- **Correct Foreground Waiting** — Foreground commands are waited on by their
own pid with `waitpid()`, so a finishing background job can't end the wait early
- **Error Handling** — Failed `chdir()` and `open()` calls print a clear error
instead of failing silently (`cd /nope`, `cat < missing.txt`)

## Tech Stack

- **Language:** C++17
- **System Calls:** `fork()`, `execvp()`, `waitpid()`, `pipe()`,
`dup2()`, `open()`, `close()`, `chdir()`
- **Environment:** Linux (WSL2 / Ubuntu)

## Project Structure

```
mini-shell/
├── main.cpp      ← main shell loop + background job reaping
├── parser.h      ← tokenizes user input
├── executor.h    ← fork/exec/waitpid + I/O redirection + background
├── builtins.h    ← cd, help, exit
└── pipes.h       ← multi-stage pipelines with pipe() and dup2()
```

## How to Run

```bash
g++ -std=c++17 main.cpp -o shell
./shell
```

## Sample Output

**Basic commands:**

```
myshell> ls
builtins.h executor.h main.cpp parser.h pipes.h shell
myshell> pwd
/home/ram/mini-shell
```

**Pipes (any number of stages):**

```
myshell> ls | grep .cpp
main.cpp
myshell> ls | grep o | wc -l
1
myshell> echo hello world | tr a-z A-Z | rev
DLROW OLLEH
```

**I/O Redirection:**

```
myshell> ls > output.txt
myshell> cat output.txt
builtins.h executor.h main.cpp parser.h pipes.h shell
myshell> cat < missing.txt
missing.txt: No such file or directory
```

**Background Process:**

```
myshell> sleep 5 &
[pid] 24402
myshell> ls                ← prompt returns immediately
builtins.h executor.h main.cpp parser.h pipes.h shell
```

**Built-in commands:**

```
myshell> cd /nope
cd: /nope: No such file or directory
myshell> cd
myshell> pwd
/home/ram
myshell> help
Builtin commands:
  cd [path]  - change directory (no path = home)
  help       - show this message
  exit       - exit the shell

All standard Linux commands are also supported.
```