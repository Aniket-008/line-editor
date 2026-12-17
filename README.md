# Line editor
Team members pending confirmation. GitHub account for staging is Aniket-008.

Build on Linux with gcc -std=c11 -Wall -Wextra editor.c -o editor
Run ./editor and type help. See HELP.md for insert, replace, delete, print, save and quit.
Run sh test.sh for a repeatable smoke test.

## Paper design guide
Draw head pointing to a box for each line. Each box owns its text and a link to the next box. The last link is NULL. A singly linked list avoids shifting later lines. Locating line n takes O(n) time.

Start with a pointer to the head slot. Advance to the next slot n-1 times, stopping if the list ends. Reject invalid positions. For insertion, point the new node at the old target, then put the new node in the slot. For deletion, save the target, copy its successor into the slot and free the target text and node. Trace insertion before the first line and removal of the only line on paper.
