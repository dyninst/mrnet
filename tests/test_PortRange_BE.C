/****************************************************************************
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/

// Back end for test_PortRange_FE: it only has to connect to the network and
// stay until the front end shuts the network down.

#include "mrnet/MRNet.h"
using namespace MRN;

int main( int argc, char** argv )
{
    Network* net = Network::CreateNetworkBE( argc, argv );
    if( net == NULL || net->has_Error() )
        return EXIT_FAILURE;

    // The front end deleting its network shuts us down; wait for that.
    net->waitfor_ShutDown();
    delete net;

    return EXIT_SUCCESS;
}
