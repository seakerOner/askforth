#if defined( TARGET_LINUX )
    #define _GNU_SOURCE

    #define RAW_RAM_START_ADDRESS           0x0
    #define ASKFORTH_BLOCKS_MAX             1024
    #define ASKFORTH_BLOCKS_SIZE            1024
#elif defined( TARGET_WINDOWS )
    #define WIN32_LEAN_AND_MEAN  \\ found out this is a thing, very funny 

    #define RAW_RAM_START_ADDRESS           0x0
    #define ASKFORTH_BLOCKS_MAX             1024
    #define ASKFORTH_BLOCKS_SIZE            1024
#else
    #define RAW_RAM_START_ADDRESS           POISON
    #define ASKFORTH_BLOCKS_MAX             64
    #define ASKFORTH_BLOCKS_SIZE            1024
#endif

#include "inttype.h"
#include "./memory/backend_blob.h"
#include "./memory/blocks.h"
#include "./stack/stack.h"
#include "./stack/input_stack.h"
#include "./library/library.h"
#include "./input/input.h"
#include "./input/tokenizer.h"
#include "./vm/forth_vm.h"
#include "./errors/errors.h"
#include "./errors/error_thrower.h"
#include "./words/askforth_words.h"
#include "./fallback_loop/fallback.h"
#include "./cmd_args/cmd_args.h"

#include "./loader/loader.h"

#define ASKFORTH_RAW_RAM_START_ADDRESS  NULL
#define ASKFORTH_INPUT_BUFFER_MAX_CHARS 1024

#define ASKFORTH_ERROR_TRACER_CAPACITY  64

int main( int argc, char** argv ) {
//int main( void ) {


    AskForthVm          vm                          = {0};
    AskForth_Ram        ram                         = {0};
    AskForth_Stack      stack                       = {0};
    AskForth_Stack      cf_stack                    = {0};
    AskForth_Stack      r_stack                     = {0};
    AskForth_InputStack i_stack                     = {0};
    AskForthInputBuffer input_buffer                = {0};
    AskForthInputBuffer fallback_input_buffer       = {0};

    #if   defined( ARQBITS64 )
        AskForth_CellSize   initial_cell_base_scale     = ASKF_BITS64;
    #elif defined( ARQBITS32 )
        AskForth_CellSize   initial_cell_base_scale     = ASKF_BITS32;
    #elif defined( ARQBITS16 )
        AskForth_CellSize   initial_cell_base_scale     = ASKF_BITS16;
    #elif defined( ARQBITS8  )
        AskForth_CellSize   initial_cell_base_scale     = ASKF_BITS8;
    #endif

    AskForthErrorTrace  tracer                      = {0};
    AskForthTokenizer   fallback_tokenizer          = {0};
    AskForthBlocks      blocks                      = {0};
    AskForthThreadedFramesStack tframe_stack        = {0};

    ascii scratch[ASKFORTH_INPUT_BUFFER_MAX_CHARS]  = {0};
    input_buffer.base                               = scratch;
    input_buffer.capacity                           = ASKFORTH_INPUT_BUFFER_MAX_CHARS;
    input_buffer.index                              = 0;

    ascii scratch_fallback[ASKFORTH_INPUT_BUFFER_MAX_CHARS / 2]  = {0};
    fallback_input_buffer.base                        = scratch_fallback;
    fallback_input_buffer.capacity                    = ASKFORTH_INPUT_BUFFER_MAX_CHARS / 2;
    fallback_input_buffer.index                       = 0;


    u64 ram_size = 0;

    #if defined( TARGET_LINUX ) || defined( TARGET_WINDOWS )
        ram_size = MB( 16 );
    #else
        ram_size = MB( 4 );
    #endif

    if ( RAW_RAM_START_ADDRESS == POISON ) {
        // Something is not quite right..
    }

    if ( !askf_create_backend_blob( ram_size, ( void* )RAW_RAM_START_ADDRESS, &ram ) )  {
        askf_print( (ascii*)"Failed to allocate VM's RAM", 27 );
        return 1;
    }

    askf_start_stack( initial_cell_base_scale, &stack );
    askf_start_stack( initial_cell_base_scale, &cf_stack );
    askf_start_stack( initial_cell_base_scale, &r_stack );
    askf_start_istack( &i_stack, input_buffer.base, input_buffer.capacity );

    tframe_stack.index      = 0;
    tframe_stack.capacity   = ASKF_THREADEDFRAMES_STACK_CAPACITY;


    vm.ram                  = &ram;
    vm.stack                = &stack;
    vm.cf_stack             = &cf_stack;
    vm.rstack               = &r_stack;
    vm.istack               = &i_stack;
    vm.tframes_stack        = &tframe_stack;
    vm.input_buffer         = &input_buffer;
    vm.fallback_input       = &fallback_input_buffer;
    vm.blocks               = &blocks;
    vm.outer_state          = ASKF_VM_OUTER_STATE_EXECUTE;
    vm.interpret_state      = ASKF_INTERPRET;
    vm.num_base             = ASKF_DECIMAL;
    vm.error_tracer         = &tracer;
    vm.fallback_tokenizer   = &fallback_tokenizer;
    vm.comment_state        = ASKF_COMMENT_STATE_NONE;
    askf_vm_to_global_state( &vm );

    askf_start_error_tracer( &ram, &tracer, ASKFORTH_ERROR_TRACER_CAPACITY );

    askf_align_ram( &vm );
    vm.foreign_manager              = ( AskForthForeignManager* )askf_alloc( sizeof(AskForthForeignManager) );
    vm.foreign_manager->objects                   = NULL;
    vm.foreign_manager->recent_obj                = NULL;
    vm.foreign_manager->ctxs.main_ctx.rsp         = NULL;
    vm.foreign_manager->ctxs.main_ctx.stack       = NULL;
    vm.foreign_manager->ctxs.trampoline_ctx.rsp   = NULL;
    vm.foreign_manager->ctxs.trampoline_ctx.stack = NULL;
    vm.foreign_manager->ctxs.state                = ASKF_CTX_MAIN;

    askf_tokenizer_new( &fallback_tokenizer, ( ASKFORTH_INPUT_BUFFER_MAX_CHARS / 4 ));

    askf_initialize_core();

    if ( askf_image_is_available() ) {
        askf_set_recoverable_blob_offset( &vm );
        askf_addr_t delta = (askf_addr_t)vm.ram->start_ptr;
        AskForthFooter* bin_footer = askf_get_footer();
        if ( !askf_load_image( &vm, bin_footer ) ) {
            askf_print( ( ascii* )"Failed to load program image.. aborting", 39 );
            askf_print_char('\n');
            return 1;
        } 

        if ( bin_footer->has_starter ) {
            askf_addr_t starter_addr = bin_footer->starter_offset + delta;
            AskForth_Cell cell = askf_new_cell_payload(vm.stack);
            cell.val._addr_t = starter_addr;
            askf_stack_push( &cell, vm.stack );
            askf_inject_to_input_buffer( FSTR("EXECUTE bye\n"), 12, &vm );
            goto starter_path; 
        } else {
            askf_print( ( ascii* )"AskForth image loaded\n", 22 );
            goto main_path;
        }

    } else {
        vm.shadow_lib           = ( void* )askf_create_shadowlibrary( &vm );
        vm.lib                  = ( void* )askf_create_library( &vm );
        askf_add_core_words();
        goto main_path;
    }

    starter_path:
        askf_exec( &vm );
        goto forth_end;

    // normal forth execution if no starter word was declared
    main_path:
        if ( askf_parse_args( &vm, argc, argv ) == -1 )  
            goto forth_end;

        askf_blocks_start( ASKFORTH_BLOCKS_MAX , ASKFORTH_BLOCKS_SIZE );

        askf_print( ( ascii* )"Welcome to the Agnostic Seaker's Forth :D ", 42 );
        while ( vm.outer_state != ASKF_VM_OUTER_STATE_SHUTDOWN_REQUEST ) {

            switch ( vm.outer_state ) {
                case ASKF_VM_OUTER_STATE_EXECUTE:
                    askf_exec( &vm );
                    break;
                case ASKF_VM_OUTER_STATE_FAILED_CRITICAL:
                case ASKF_VM_OUTER_STATE_INNER_FAILED_CRITICAL:
                    askforth_fallbackloop_run( &vm );
                    break;
                case ASKF_VM_OUTER_STATE_SHUTDOWN_REQUEST:
                default:
                    goto forth_end;
            }
        };

    forth_end:
    askf_blocks_close();

    if ( vm.outer_state == ASKF_VM_OUTER_STATE_FAILED_CRITICAL || vm.outer_state == ASKF_VM_OUTER_STATE_INNER_FAILED_CRITICAL )
        return 1;
    else
        return 0;
}

