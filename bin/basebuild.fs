\ must run from root of project 

\ many of the files depend on eachother somewhat, this is the order I used to build AskForth 
\ basebuild.fs does not include foreign words ( Shared objects on Linux/Dynamic-Linked Libraries in Windows )
cr cr
." ================================" cr
."        Building base vm         " cr
." ================================" cr
INCLUDE ./EXTENSIONS/Core-Extended.fs
cr ." Core-Extended.fs included!"   cr
INCLUDE ./EXTENSIONS/String.fs
." String.fs included!"             cr
INCLUDE ./EXTENSIONS/Programming-Tools.fs
." Programming-Tools.fs included!"  cr

PROGRAM ./bin/askforth_base
." Base build completed!..." cr cr
