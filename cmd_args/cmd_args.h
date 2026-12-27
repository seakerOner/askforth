#define CMD_ARGS_H
#ifdef CMD_ARGS_H

#include "../vm/forth_vm.h"
// returns 0 to continue execution, -1 to end execution
int askf_parse_args( AskForthVm* vm, int argc, char** args );

#endif
