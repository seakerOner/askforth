\ many of the files depend on eachother somewhat, this is the order I used to build AskForth 
INCLUDE EXTENSIONS/Core-Extended.fs
INCLUDE EXTENSIONS/String.fs
INCLUDE EXTENSIONS/Programming-Tools.fs
INCLUDE EXTENSIONS/Memory-Allocation.fs
INCLUDE EXTENSIONS/File-Access.fs
PROGRAM askf_suite bye
