# List of TODOS

## create a hooks table

The VM should have a hook table where the function address of some funcionalities should live.
The hook can be a native C function or a Forth word. The VM should be able to run both, and detect if a hook was updated to sync the codebase calls.
With this we can bootstrap askforth even further.
NOTE: I dont know how much this could impact the runtime performance

## forth words for C like structs

## float stack
This should be a seperate stack. obvious reasons why we would want this; ( with the hooks table it could be a Forth implementation )

## accept diferent word sizes/float numbers on FFI calls
for now FFI only accepts 64bit words and ofc addresses. this works fine for most function calls 
    (using 64bits also works on 32bits arguments since it stores the least signtificant bits on the correct register either way... on x86_64 atleast...);
would be nice to expand the capabilities of the FFI, having the option of float arguments would make possible to do 
graphical/mathematical related stuff...

## add a threaded code optimizer

## add test cases for the optional word sets
