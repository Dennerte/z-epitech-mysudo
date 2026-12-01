# My Sudo

An Epitech systems-programming exercise in C inspired by the Unix `sudo` command. The source separates argument processing, authentication, user lookup, authorization policy, and command execution. It is an educational implementation.

Completed as part of the Epitech Barcelona minor.

## Build and run

From the repository root in a Linux shell, with Make, Clang, and the crypt development library installed:

```sh
make
./my_sudo -h
```

This runs the built-in help without elevated privileges.
