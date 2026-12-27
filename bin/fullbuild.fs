\ must run from root of project 

\ many of the files depend on eachother somewhat, this is the order I used to build AskForth 
\ fullbuild.fs includes foreign words (Shared objects on Linux/Dynamic-Linked Library in Windows)

cr cr
." ================================" cr
."        Building full vm         " cr
." ================================" cr
INCLUDE ./EXTENSIONS/Core-Extended.fs
cr ." Core-Extended.fs included!"   cr
INCLUDE ./EXTENSIONS/String.fs
." String.fs included!"             cr
INCLUDE ./EXTENSIONS/Programming-Tools.fs
." Programming-Tools.fs included!"  cr
INCLUDE ./EXTENSIONS/Memory-Allocation.fs
." Memory-Allocation.fs included!"  cr
INCLUDE ./EXTENSIONS/File-Access.fs
." File-Access.fs included!"        cr

PROGRAM ./bin/askforth_full
." Full build completed!..." cr cr

