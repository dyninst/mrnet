/****************************************************************************
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/

// Tests the listening port range (MRNET_PORT_BASE and MRNET_PORT_COUNT) of the
// RSH network: the front end, and the comm processes of any internal nodes,
// must listen on ports inside the range, and when every port of the range is
// busy the network creation must fail with an error that names the range.
//
// Like the other front end tests, a failure is reported by printing the word
// "failure", which mrnet_tests.sh looks for.

#include "mrnet/MRNet.h"
#include "test_common.h"
#include "xplat/SocketUtils.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <map>
#include <set>
#include <string>

using namespace MRN;

// A range this wide holds the front end and every comm process of the
// topologies mrnet_tests.sh uses, with room to skip ports that are busy.
static const unsigned int default_count = 64;

// Add the ports of the non-leaf nodes of the subtree at node to ports.  Only
// non-leaf nodes (the front end and the comm processes) bind a listening
// socket from the range; back ends connect out.
static void collect_parent_ports( NetworkTopology::Node* node,
                                  std::set< Port >& ports, int& num_parents )
{
    const std::set< NetworkTopology::Node* >& children = node->get_Children();
    if( children.empty() )
        return;

    num_parents++;
    ports.insert( node->get_Port() );
    std::set< NetworkTopology::Node* >::const_iterator i;
    for( i = children.begin(); i != children.end(); i++ )
        collect_parent_ports( *i, ports, num_parents );
}

// Every port of the range is busy: the network must not be created, and the
// error must name the range.
static int test_busy_range( const char* topology, const char* backend_exe )
{
    // Hold a listening socket on a port the OS picks, so that a range of
    // exactly that one port is completely busy.
    XPlat_Socket sock = 0;
    XPlat_Port busy_port = UnknownPort;
    if( bindPort( &sock, &busy_port ) == -1 ) {
        fprintf( stdout, "Busy range test failure: could not bind a port\n" );
        return -1;
    }

    char base_str[16];
    snprintf( base_str, sizeof(base_str), "%u", (unsigned int) busy_port );
    std::map< std::string, std::string > attrs;
    attrs["MRNET_PORT_BASE"] = base_str;
    attrs["MRNET_PORT_COUNT"] = "1";

    const char* dummy_argv = NULL;
    Network* net = Network::CreateNetworkFE( topology, backend_exe,
                                             &dummy_argv, &attrs );

    int rc = 0;
    if( net == NULL || ! net->has_Error() ) {
        fprintf( stdout, "Busy range test failure: network created although "
                 "port %s is busy and is the whole range\n", base_str );
        rc = -1;
    }
    else {
        std::string detail = net->get_ErrorDetail();
        char expected[64];
        snprintf( expected, sizeof(expected), "no free port in the range %s to %s",
                  base_str, base_str );
        if( detail.find( expected ) == std::string::npos ) {
            fprintf( stdout, "Busy range test failure: error detail is \"%s\", "
                     "expected it to contain \"%s\"\n", detail.c_str(),
                     expected );
            rc = -1;
        }
        else {
            fprintf( stdout, "Busy range test: got the expected error \"%s\"\n",
                     detail.c_str() );
        }
    }

    if( net != NULL )
        delete net;
    XPlat::SocketUtils::Close( sock );
    return rc;
}

// The range is free: the front end and the comm processes must listen on
// distinct ports inside it.
static int test_free_range( const char* topology, const char* backend_exe,
                            unsigned int base, unsigned int count )
{
    char base_str[16];
    char count_str[16];
    snprintf( base_str, sizeof(base_str), "%u", base );
    snprintf( count_str, sizeof(count_str), "%u", count );
    std::map< std::string, std::string > attrs;
    attrs["MRNET_PORT_BASE"] = base_str;
    attrs["MRNET_PORT_COUNT"] = count_str;

    const char* dummy_argv = NULL;
    Network* net = Network::CreateNetworkFE( topology, backend_exe,
                                             &dummy_argv, &attrs );
    if( net == NULL || net->has_Error() ) {
        fprintf( stdout, "Free range test failure: could not create the "
                 "network with ports %u to %u: %s\n", base, base + count - 1,
                 net == NULL ? "" : net->get_ErrorDetail().c_str() );
        return -1;
    }

    int rc = 0;
    std::set< Port > ports;
    int num_parents = 0;
    collect_parent_ports( net->get_NetworkTopology()->get_Root(), ports,
                          num_parents );

    // Each front end or comm process has its own port.
    if( (int) ports.size() != num_parents ) {
        fprintf( stdout, "Free range test failure: %d listening nodes share "
                 "only %d distinct ports\n", num_parents, (int) ports.size() );
        rc = -1;
    }
    std::set< Port >::const_iterator p;
    for( p = ports.begin(); p != ports.end(); p++ ) {
        if( *p < base || *p >= base + count ) {
            fprintf( stdout, "Free range test failure: a node listens on port "
                     "%u, outside the range %u to %u\n", (unsigned int) *p,
                     base, base + count - 1 );
            rc = -1;
        }
    }
    if( net->get_LocalPort() < base || net->get_LocalPort() >= base + count ) {
        fprintf( stdout, "Free range test failure: the front end listens on "
                 "port %u, outside the range %u to %u\n",
                 (unsigned int) net->get_LocalPort(), base, base + count - 1 );
        rc = -1;
    }

    if( rc == 0 )
        fprintf( stdout, "Free range test: %d listening nodes, all in the "
                 "range %u to %u\n", num_parents, base, base + count - 1 );

    // Deleting the network shuts down the comm processes and back ends.
    delete net;
    return rc;
}

int main( int argc, char** argv )
{
    if( argc != 3 && argc != 5 ) {
        fprintf( stderr, "Usage: %s <topology file> <backend_exe> "
                 "[<port base> <port count>]\n", argv[0] );
        return -1;
    }

    // By default pick the base from the process id, below the ephemeral
    // ports (32768 and up on Linux) that the OS hands out.  A port of the
    // range that happens to be busy is skipped, so this need not be exact.
    unsigned int base = 20000 + (unsigned int)(getpid() % 10000);
    unsigned int count = default_count;
    if( argc == 5 ) {
        base = (unsigned int) strtoul( argv[3], NULL, 10 );
        count = (unsigned int) strtoul( argv[4], NULL, 10 );
    }

    fprintf( stdout, "\n"
             " ##########################################\n"
             " # MRNet Listening Port Range Test        #\n"
             " ##########################################\n\n" );
    fflush( stdout );

    int rc = 0;
    if( test_busy_range( argv[1], argv[2] ) == -1 )
        rc = -1;
    if( test_free_range( argv[1], argv[2], base, count ) == -1 )
        rc = -1;

    fflush( stdout );
    return rc;
}
