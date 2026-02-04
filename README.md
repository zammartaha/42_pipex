*This project has been created as part of the 42 curriculum by tzammar.*

# Pipex

## Description

**Pipex** is a project at 42 designed to deepen your understanding of Unix mechanisms, specifically **pipes** and **redirections**.

The objective is to create a program that mimics the behavior of the shell pipe operator `|`. It takes a file as input, sends it through two (or more) commands, and outputs the result to another file. This requires careful management of file descriptors, process creation using `fork()`, and program execution using `execve()`.

Effectively, the program `pipex` replicates the following shell command:
`< file1 cmd1 | cmd2 > file2`

## Instructions

### Requirements
**External Dependencies:** This project relies on my previously created libraries. The following must be present and included:
* `libft`
* `ft_printf`
* `get_next_line`

### Compilation
**To compile the mandatory part of the project:**
```bash
make
```
**To compile the bonus part (handling multiple pipes and here_doc):**
```Bash
make bonus
```

### Usage
**Mandatory Usage:**

```Bash
./pipex file1 cmd1 cmd2 file2
```
* file1: The input file.
* cmd1: The first command to execute.
* cmd2: The second command to execute.
* file2: The output file.

**Bonus Usage (Multiple Pipes): Supports an unlimited number of commands:**

```Bash
./pipex file1 cmd1 cmd2 cmd3 ... cmdN file2
```
Equivalent to: < file1 cmd1 | cmd2 | cmd3 ... | cmdN > file2

**Bonus Usage (Here_doc): Supports the "here document" feature using <<:**

```Bash
./pipex here_doc LIMITER cmd1 cmd2 file2
```
Equivalent to: cmd1 << LIMITER | cmd2 >> file2

## Features
* ***Process Management:** Uses fork() to create child processes for command execution.
* **Pipes:** Uses pipe() to establish communication channels between processes.
* **Redirection:** Uses dup2() to redirect standard input and output to the appropriate files or pipes.
* **Execution:** Uses execve() to replace the current process image with the requested command (handling paths and environment variables).
* **Error Handling:** Properly handles errors (file not found, permission denied, command not found) and ensures no zombie processes remain.

### Bonus Capabilities:
* ***Multi-pipe:** Handles N commands instead of just two.
* **Here_doc:** Implements input redirection reading from stdin until a specific delimiter is found.

## Resources
### References
* **[Man7.org - Pipe](https://man7.org/linux/man-pages/man2/pipe.2.html)** - Manual for creating pipes.
* **[Man7.org - Fork](https://man7.org/linux/man-pages/man2/fork.2.html)** - Manual for creating child processes.
* **[Man7.org - Dup2](https://man7.org/linux/man-pages/man2/dup.2.html)** - Manual for duplicating file descriptors.
* **[Man7.org - Execve](https://man7.org/linux/man-pages/man2/execve.2.html)** - Manual for executing programs.
