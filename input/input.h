#ifndef ASKF_INPUT_H
#define ASKF_INPUT_H
#include "../vm/forth_vm.h"
//#include "../stack/stack.h"

void askf_read_input_blocking( AskForthVm* vm  );

// if len is set to -1 it will traverse the string for a null terminator to figure out the length of the string. 
// if the string length + input buffer index >= input buffer capacity returns FALSE
boolean askf_inject_to_input_buffer( ascii* str, u64 len, AskForthVm* vm );

u32 askf_read_input_blocking_tobuff( AskForthVm* vm, ascii* buffer, u64 cap );

void askf_print( ascii* buff, u32 len );
void askf_print_char( ascii _char );
void askf_print_unum( u64 num );

void askf_print_cell( AskForth_Cell* cell );
#endif
