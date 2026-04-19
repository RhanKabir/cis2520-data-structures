## Build instructions
Run 'make' to build. Use `make clean` to remove object files. Run the program with `LD_LIBRARY_PATH=./lib ./bin/a0`.

## What I learned about compilation and dynamic linking


I learned that source files are compiled into object files. I also learned that the object files can be combined into 
a shared library and that the .o files can be converted into .so files by running the compiler with  -fPIC and -shared. 

## Any issues or surprises encountered

An issue I encountered was that I forgot to use -fPIC for the object file for the library which caused errors during linking. 

## Disclosure

"I completed this assignment entirely on my own."
