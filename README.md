# Simple Shell

## Description
This project is a simple UNIX command interpreter written in C.
It was created to understand how a shell works and how commands are
executed using system calls.

## Features
- Works in interactive and non-interactive mode
- Reads and executes commands
- Handles command arguments
- Searches for commands using PATH
- Handles EOF
- Supports the `exit` built-in
- Supports the `env` built-in
- Handles command execution errors

## How It Works
The shell reads a command from the user, splits it into arguments,
searches for the command in PATH, and executes it using `fork`,
`execve`, and `wait`.

## Compilation
Compile all files with:

gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh

## Usage
Interactive mode:

./hsh

Example:

($) ls -l
($) pwd
($) env
($) exit

Non-interactive mode:

echo "ls" | ./hsh

## Built-ins
- `exit` - exits the shell
- `env` - prints the current environment

## Authors
See the AUTHORS file for the project contributors.
