#include "mrnet_lightweight/MRNet.h"
#include "IntegerAddition_lightweight.h"

int main(int argc, char **argv)
{
    Stream_t * stream;
    Packet_t* p = (Packet_t*)malloc(sizeof(Packet_t));
    int tag=0, recv_val=0, num_iters=0;
    Network_t * net = Network_CreateNetworkBE( argc, argv );
    do {
        if( Network_recv(net, &tag, p, &stream) != 1 ) {
            printf("BE: stream::recv() failure\n");
            break;
        }
        switch(tag) {
        case PROT_SUM:
            Packet_unpack(p, "%d %d", &recv_val, &num_iters );
            // Send num_iters waves of integers
            unsigned int i;
            for( i=0; i<num_iters; i++ ) {
                printf("BE: Sending wave %u ...\n", i);
                if( Stream_send(stream,tag, "%d",
                            recv_val*i) == -1 ){
                    printf("BE: stream::send(%%d) failure\n");
                    tag = PROT_EXIT;
                    break;
                }
                if( Stream_flush(stream ) == -1 ){
                    printf("BE: stream::flush() failure\n");
                    tag = PROT_EXIT;
                    break;
                }
                sleep(2); // stagger sends
            }
            break;
        case PROT_EXIT:
            if( Stream_send(stream,tag, "%d", 0) == -1 ) {
                printf("BE: stream::send(%%s) failure\n");
                break;
            }
            if( Stream_flush(stream ) == -1 ) {
                printf("BE: stream::flush() failure\n");
            }
            break;

        default:
            fprintf(stderr, "BE: Unknown Protocol: %d\n", tag);
            tag = PROT_EXIT;
            break;
        }
    } while ( tag != PROT_EXIT );

    if ( p != NULL )
        free (p);

    Network_waitfor_ShutDown(net);
    delete_Network_t(net);
    return 0;
}
