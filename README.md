# Simple Shell

A simple UNIX command interpreter written in C.

## Compilation

```
gcc -Wall -Wextra -Werror -pedantic -o hsh main.c helpers.c
```

## Usage

Interactive: `./hsh`
Non-interactive: `echo "/bin/ls" | ./hsh`

## Features

- Runs commands given with a full path or found through `PATH`
- Builtins: `exit [status]` and `env`
- Prints `not found` errors for unknown commands

## Files

- `main.h`: header with prototypes and includes
- `main.c`: main loop and builtins
- `helpers.c`: parsing, path lookup and execution
