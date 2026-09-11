# Mini Shell

A Unix-like command line shell built from scratch in C++, implementing
core shell features using Linux system calls.

## Features

- **Command Execution** — Parses and executes any standard Linux command
with or without arguments (`ls -la`, `pwd`, `echo hello`)
- **Built-in Commands** — Handles `cd`, `help`, and `exit` directly in
the shell process without forking
- **Pipes** — Chains commands using `|`, redirecting stdout of one process
to stdin of the next (`ls | grep .cpp`)
- **Background Processes** — Runs processes in the background using `&`,
returning the prompt immediately (`sleep 10 &`)
- **I/O Redirection** — Redirects stdout to a file with `>` and stdin
from a file with `<` (`ls > output.txt`, `sort < input.txt`)

## Tech Stack

- **Language:** C++17
- **System Calls:** `fork()`, `execvp()`, `wait()`, `pipe()`,
`dup2()`, `open()`, `close()`, `chdir()`
- **Environment:** Linux (WSL2 / Ubuntu)

## Project Structure

mini-shell/
├── main.cpp ← main shell loop
├── parser.h ← tokenizes user input
├── executor.h ← fork/exec/wait + I/O redirection + background
├── builtins.h ← cd, help, exit
└── pipes.h ← pipe() and dup2() based command chaining


## How to Run

```bash
g++ -std=c++17 main.cpp -o shell
./shell
```

## Sample Output

**Basic commands:**

myshell> ls
builtins.h executor.h main.cpp parser.h pipes.h shell
myshell> pwd
/home/ram/mini-shell


**Pipes:**

myshell> ls | grep .cpp
main.cpp
myshell> ls | grep .h
builtins.h executor.h parser.h pipes.h


**I/O Redirection:**

myshell> ls > output.txt
myshell> cat output.txt
builtins.h executor.h main.cpp parser.h pipes.h shell


**Background Process:**

myshell> sleep 5 &
[pid] 24402
myshell> ls ← prompt returns immediately
builtins.h executor.h main.cpp parser.h pipes.h shell


**Built-in commands:**

myshell> help
Builtin commands:
cd <path> - change directory
help - show this message
exit - exit the shell

All standard Linux commands are also supported.
