/****************************************************************************
 * Copyright 2003-2026 Dorian C. Arnold, Philip C. Roth, Barton P. Miller   *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/

#include "mrnet/MRNet.h"
#include "test_NativeFilters.h"
#include "test_common.h"

using namespace MRN;
using namespace MRN_test;

int main(int argc, char **argv)
{
    Stream * stream;
    PacketPtr buf;
    int tag;

    Network * net = Network::CreateNetworkBE( argc, argv );

    do {
        if( net->recv(&tag, buf, &stream) != 1 ){
            fprintf(stderr, "stream::recv() failure\n");
            return EXIT_FAILURE;
        }

        DataType typ;
        buf->unpack( "%d", &typ );

        switch(tag){
        case PROT_SUM:
            switch(typ) {
            case CHAR_T:
                fprintf( stdout, "Processing CHAR_SUM ...\n");
                if( stream->send(tag, "%c", CHARVAL) == -1 ){
                    fprintf(stderr, "stream::send(%%c) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case UCHAR_T:
                fprintf( stdout, "Processing UCHAR_SUM ...\n");
                if( stream->send(tag, "%uc", UCHARVAL) == -1 ){
                    fprintf(stderr, "stream::send(%%uc) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case INT16_T:
                fprintf( stdout, "Processing INT16_SUM ...\n");
                if( stream->send(tag, "%hd", INT16VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%hd) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case UINT16_T:
                fprintf( stdout, "Processing UINT16_SUM ...\n");
                if( stream->send(tag, "%uhd", UINT16VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%uhd) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case INT32_T:
                fprintf( stdout, "Processing INT32_SUM ...\n");
                if( stream->send(tag, "%d", INT32VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%d) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case UINT32_T:
                fprintf( stdout, "Processing UINT32_SUM ...\n");
                if( stream->send(tag, "%ud", UINT32VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%ud) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case INT64_T:
                fprintf( stdout, "Processing INT64_SUM ...\n");
                if( stream->send(tag, "%ld", INT64VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%ld) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case UINT64_T:
                fprintf( stdout, "Processing UINT64_SUM ...\n");
                if( stream->send(tag, "%uld", UINT64VAL) == -1 ){
                    fprintf(stderr, "stream::send(%%uld) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case FLOAT_T:
                fprintf( stdout, "Processing FLOAT_SUM ...\n");
                if( stream->send(tag, "%f", FLOATVAL) == -1 ){
                    fprintf(stderr, "stream::send(%%f) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            case DOUBLE_T:
                fprintf( stdout, "Processing DOUBLE_SUM ...\n");
                if( stream->send(tag, "%lf", DOUBLEVAL) == -1 ){
                    fprintf(stderr, "stream::send(%%lf) failure\n");
                    return EXIT_FAILURE;
                }
                break;
            default:
                break;
            }
              if( stream->flush( ) == -1 ){
                  fprintf(stderr, "stream::flush() failure\n");
                  return EXIT_FAILURE;
              }
            break;
        case PROT_EXIT:
            fprintf( stdout, "Processing PROT_EXIT ...\n");
            break;
        default:
            fprintf(stdout, "Unknown Protocol: %d\n", tag);
            break;
        }
    } while ( tag != PROT_EXIT );

    if( stream != NULL )
        delete stream;

    // FE delete net will shut us down, wait for it
    net->waitfor_ShutDown();
    if( net != NULL )
        delete net;

    return EXIT_SUCCESS;
}
