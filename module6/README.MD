## Problem Statement

The goal was to change two commands in GNU Coreutils 9.7. Running `ls` should show the same details as `ls -l`. Running `whoami` should print “You are: ” followed by the current username.

## Describe the Solution

In `ls.c`, I changed the default format for `LS_LS` to `long_format`. This uses the existing code that prints permissions, link count, owner, group, size, modification time and name. An explicit format option like `-1` still takes priority.

In `whoami.c`, I kept the existing user lookup and changed the last output statement to `printf ("You are: %s\n", pw->pw_name);`. The username comes from the effective user ID, so it changes depending on who runs the command.

To test the changes, replace both files in the Coreutils 9.7 `src` directory and rebuild. From the source directory, run `src/ls`, `src/ls -l` and `src/whoami`. Using the path runs the modified programs instead of the system commands.

![Terminal showing the modified commands](output.png)

## Pros and Cons of your solution

The long listing makes it easier to check permissions and file sizes without typing an extra option. It also takes up more space when a folder has a lot of files. The new message makes the username easy to read, but a script that expects only the username would need to account for the extra words.
