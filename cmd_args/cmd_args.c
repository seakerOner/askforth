#include "../inttype.h"
#include "../forth_version.h"
#include "cmd_args.h"
#include "../input/input.h"

static boolean _strequal( ascii* str, ascii* to_compare, u64 len ) {
    u64 x;

    for ( x = 0; x <= len; x++ )
        if ( str[x] != to_compare[x] )
            return FALSE;

    return TRUE;
}

int askf_parse_args( AskForthVm* vm, int argc, char** args ) {
    if ( argc <= 1 )
        return 0;

    boolean c_exec = FALSE;

    for ( int x = 1; x < argc; x++ ) {
        if ( _strequal( FSTR(args[x]), FSTR("-V"), 2 ) 
                || _strequal( FSTR(args[x]), FSTR("-version"), 8 ) 
                || _strequal( FSTR(args[x]), FSTR("-v"), 2 ) ) {

            askf_print( FSTR("AskForth v"), 10 );
            askf_print_unum( ASKFORTH_VERSION_MAJOR );
            askf_print_char( '.' );
            askf_print_unum( ASKFORTH_VERSION_MINOR );
            askf_print_char( '.' );
            askf_print_unum( ASKFORTH_VERSION_PATCH );
            askf_print_char( '\n' );

        } else if ( _strequal( FSTR(args[x]), FSTR("-i"), 2 ) 
                || _strequal( FSTR(args[x]), FSTR("-include"), 8 ) 
                || _strequal( FSTR(args[x]), FSTR("-I"), 2 ) ) {

            for ( int z = x+1; z < argc; z++ ) {
                askf_inject_to_input_buffer( FSTR(" INCLUDE "), 9, vm );
                askf_inject_to_input_buffer( FSTR(args[z]), -1, vm);
            }
            //askf_inject_to_input_buffer( FSTR(" bye \n"), 7, vm );
            askf_inject_to_input_buffer( FSTR(" bye\n"), 5, vm );

            c_exec = TRUE;
            break;
        } else if ( _strequal( FSTR(args[x]), FSTR("-ix"), 3 ) 
                || _strequal( FSTR(args[x]), FSTR("-includex"), 9 ) 
                || _strequal( FSTR(args[x]), FSTR("-Ix"), 2 ) ) {

            for ( int z = x+1; z < argc; z++ ) {
                askf_inject_to_input_buffer( FSTR(" INCLUDE "), 9, vm );
                askf_inject_to_input_buffer( FSTR(args[z]), -1, vm);
            }
            askf_inject_to_input_buffer( FSTR(" \n"), 2, vm );
            c_exec = TRUE;
            break;
        } else if ( _strequal( FSTR(args[x]), FSTR("-H"), 2 ) 
                    || _strequal( FSTR(args[x]), FSTR("-help"), 5 ) 
                    || _strequal( FSTR(args[x]), FSTR("-h"), 2 ) ) {

            askf_print( FSTR("AskForth cmd flags: \n"), 21 );
            askf_print( FSTR("    -H | -h | -help       : Displays AskForth's command line flag options.\n"), 75 );
            askf_print( FSTR("    -V | -v | -version    : Displays AskForth's version  ( Format: MAJOR.MINOR.PATCH )\n"), 87 );
            askf_print( FSTR("    -I | -i | -include    : Include AskForth source from .fs file and ends execution right after. Must be the last flag\n"), 120 );
            askf_print( FSTR("                          -->    Sintax : -i ./path/file.fs ./path/dir/file.fs \n"), 80 );
            askf_print( FSTR("    -Ix | -ix | -includex : Include AskForth source from .fs file and continue execution right after. Must be the last flag\n"), 124 );
            askf_print( FSTR("                          -->    Sintax : -ix ./path/file.fs ./path/dir/file.fs \n"), 81 );
        } else {
            askf_print( FSTR("Unknown command: "), 17 );
            askf_print( FSTR(args[x]), 128 );
            askf_print_char( '\n' );
            return -1;
        }

    }

    if ( c_exec )
        return 0;
    else
        return -1;
}
