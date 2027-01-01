# Installation

The way to compile this package is:

1. 'cd' to the directory containing the package's source code and type './configure' to configure the package for your system. Running 'configure' takes awhile.  While running, it prints some messages telling which features it is checking for.
2. Type 'make' to compile the package. (For Windows: 'make -f Makefile.mingw64' with mingw-w64 cross tools produces win64/descartes.exe; the legacy cygwin-based build is 'make -f Makefile.mingw'.)
3. Type 'make install' to install the program and any data files and documentation.
4. Type 'cd test.d; make' to test the program.
