*This project has been created as part of the 42 curriculum by ttchermu.*

# minishell

## Description
`minishell` is a lightweight Unix shell written in C.

Project goal:
- Reproduce core shell behavior: prompt loop, command parsing, environment expansion, redirections, pipes, and builtins.
- Practice process management (`fork`, `execve`, `wait`), file descriptors, and signal handling.

Overview:
- Interactive input with `readline` and history.
- Builtins: `echo`, `cd`, `pwd`, `env`, `exit`, `export`, `unset`.
- Redirections: `>`, `>>`, `<`, `<<` (heredoc).
- Pipelines with `|`.
- Environment expansion (`$VAR`, `$?`) and quote handling.

Main source layout:
- `srcs/parsing/`: tokenization, quotes, pipes, redirections, expansion, merge logic.
- `srcs/builtins/`: builtin implementations and execution helpers.
- `srcs/running/`: REPL loop and signal integration.
- `srcs/utils/`: utility and memory helper functions.
- `include/minishell.h`: shared structures and function prototypes.
- `libft/`: internal utility library used by the project.

Design choices:
- Keep parsing and execution separated to simplify debugging and future changes.
- Execute state-changing builtins in the parent process when possible (for example `cd`).
- Track and propagate the latest exit status through a `last_exit` flow.

## Instructions
### Prerequisites
- `cc` (or equivalent C compiler)
- `make`
- `readline` development package

Linux (Debian/Ubuntu):
```bash
sudo apt update
sudo apt install build-essential libreadline-dev
```

Linux (Fedora):
```bash
sudo dnf install gcc make readline-devel
```

macOS (Homebrew):
```bash
brew install readline
```

### Build
From the project root:
```bash
make
```

Cleaning targets:
```bash
make clean
make fclean
make re
```

Note about the current `Makefile`:
- It includes Homebrew default include/lib paths for `readline`.
- On Linux, override variables if needed:
```bash
make INCLUDES="-Ilibft -Iinclude -I/usr/include/readline" LIBS="-Llibft -lft -lreadline"
```

### Run
```bash
./minishell
```

Quick checks:
```bash
echo hello
pwd
ls -la | grep src
cat < Makefile | head -n 5
echo test > out.txt
```

## Resources
Classic references:
- GNU Bash Manual: https://www.gnu.org/software/bash/manual/
- POSIX Shell Command Language: https://pubs.opengroup.org/onlinepubs/9699919799/
- Readline Library docs: https://tiswww.case.edu/php/chet/readline/rltop.html
- Linux man-pages (`fork`, `execve`, `pipe`, `dup2`, `waitpid`, `signal`).

AI usage disclosure:
- AI was used for README restructuring, wording cleanup, and requirement alignment.
- AI was used as documentation support for shell-related explanations and command examples.
- Core project code design and implementation decisions remain manually developed and validated in the codebase.

## Known Limitations
- Logical operators (`&&`, `||`) are not implemented.
- No wildcard expansion (`*`) and no job control.
- Some redirection edge cases without spaces may be partially handled.
- `export` and `unset` behavior is focused on common use cases.

## Testing
- `complexe_input` can be used as a manual test scenario list.
