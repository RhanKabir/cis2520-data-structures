## Build instructions
Run 'make' to build. Use `make clean` to remove object files. Run the program with 'LD_LIBRARY_PATH=./lib ./bin/test0'.

## What I learned about compilation and dynamic linking


I learned that arrays provide faster access but inserting or removing elements in the middle require shifting
many values. Additionally, I learned that linked lists make insertion and deletion more efficient as you only
need to adjust pointers but require extra memory. 

## Any issues or surprises encountered

Implementing list_append was more difficult than I expected as you need to loop though the entire list until you
find the tail.

## Disclosure

"I completed this assignment entirely on my own."
