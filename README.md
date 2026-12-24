Requires GCC. Run from the repository root.

```sh
sudo apt update && sudo apt install git gcc libc6-dev
git clone <(https://github.com/ShadowErik/c-data-structures-vfs)> project
cd project
gcc 01-dynamic-array/*.c -o array && ./array
gcc 02-linked-list/*.c -o list && ./list
gcc 03-vfs/*.c -o vfs && ./vfs
```

```Terminal commands

| Command | Action |
|---|---|
| `pwd` | Show current path |
| `ls` | List folders |
| `mkdir name` | Create a folder |
| `cd path` | Change folder (`..` is parent, `/` is root) |
| `rmdir name` | Delete a folder and its contents |
| `rename old new` | Rename a folder |
| `tree` | Show folders as a tree |
| `history` | Show entered commands |
| `exit` | Quit |
```
