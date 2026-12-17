set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
gcc -std=c11 -Wall -Wextra -Werror editor.c -o "$d/editor"
cd "$d"
printf 'insert 1 A\ninsert 2 C\ninsert 2 B\ndelete 1\nreplace 2 Z\ndelete 4\nprint\nsave notes\nquit\n' | ./editor > result
printf 'No such line\n1  B\n2  Z\nSaved\n' | diff - result
printf 'B\nZ\n' | diff - notes
cat result
