# List of TODOS

## portable compilation across executions

When compiling a threaded word that compiles in its body a foreign word one can simply do: 
```forth
: REMOVE-FILE core
    remove
;
```
This works when in the same execution that this word was created.. but when creating a new executable with an 
image that includes this example it will crash.
This does not happen with normal threaded words or native words.

A temporary solution is manually compile the address with the `RLITERAL` word:
```forth
: REMOVE-FILE core
    [FROM] foreign [FIND] remove RLITERAL EXECUTE
;
```

With the previous example the word will work across executions. 
Ofc this is not the best since it creates a lot of boilerplate..like [this](./EXTENSIONS/Memory-Allocation.fs) anand [this](./EXTENSIONS/File-Access.fs).
Code like this should not be necessary, the VM should be able to create a proper execution.

## add a threaded code optimizer

## add test cases for the optional word sets
