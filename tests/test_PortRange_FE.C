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
#include <string.h>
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

// A setting of the range is not a decimal number from 0 to 65535: the network
// must not be created (the OS must not silently pick the ports instead), and
// the error must name the setting and its value.  If in_env is true the bad
// value comes through the environment, otherwise through the attrs map.
static int test_invalid_setting( const char* topology, const char* backend_exe,
                                 const char* name, const char* value,
                                 bool in_env, unsigned int good_base )
{
    char good_base_str[16];
    snprintf( good_base_str, sizeof(good_base_str), "%u", good_base );

    // An invalid count needs a valid base to be looked at.
    bool bad_base = ( strcmp( name, "MRNET_PORT_BASE" ) == 0 );
    std::map< std::string, std::string > attrs;
    if( in_env ) {
        if( ! bad_base )
            setenv( "MRNET_PORT_BASE", good_base_str, 1 );
        setenv( name, value, 1 );
    }
    else {
        if( ! bad_base )
            attrs["MRNET_PORT_BASE"] = good_base_str;
        attrs[name] = value;
    }

    const char* dummy_argv = NULL;
    Network* net = Network::CreateNetworkFE( topology, backend_exe,
                                             &dummy_argv, &attrs );
    unsetenv( "MRNET_PORT_BASE" );
    unsetenv( "MRNET_PORT_COUNT" );

    int rc = 0;
    if( net == NULL || ! net->has_Error() ) {
        fprintf( stdout, "Invalid setting test failure: network created with "
                 "%s='%s' (%s)\n", name, value, in_env ? "environment" : "attrs" );
        rc = -1;
    }
    else {
        std::string detail = net->get_ErrorDetail();
        std::string expected = std::string( "invalid " ) + name + " '" + value + "'";
        if( detail.find( expected ) == std::string::npos ) {
            fprintf( stdout, "Invalid setting test failure: error detail is "
                     "\"%s\", expected it to contain \"%s\"\n",
                     detail.c_str(), expected.c_str() );
            rc = -1;
        }
        else {
            fprintf( stdout, "Invalid setting test (%s): got the expected "
                     "error \"%s\"\n", in_env ? "environment" : "attrs",
                     detail.c_str() );
        }
    }

    if( net != NULL )
        delete net;
    return rc;
}

// How the range reaches MRNet.
enum RangeSource {
    FROM_ATTRS,         // in the attrs map only
    FROM_ENVIRONMENT,   // in the environment only
    ATTRS_OVER_ENV,     // in the attrs map, with a different range in the environment
    ATTRS_LEADING_ZERO, // in the attrs map, base written with a leading zero
    ATTRS_BASE_ONLY     // only a base in the attrs map, a count of 1 in the environment
};

// The range is free: the front end and the comm processes must listen on
// distinct ports inside it.
static int test_free_range( const char* topology, const char* backend_exe,
                            unsigned int base, unsigned int count,
                            RangeSource source )
{
    char base_str[16];
    char count_str[16];
    // A leading zero must not make the base octal: 020345 is 20345 here.
    snprintf( base_str, sizeof(base_str),
              source == ATTRS_LEADING_ZERO ? "0%u" : "%u", base );
    snprintf( count_str, sizeof(count_str), "%u", count );
    std::map< std::string, std::string > attrs;
    if( source != FROM_ENVIRONMENT ) {
        attrs["MRNET_PORT_BASE"] = base_str;
        // The attrs give the range as a pair, so a count left in the
        // environment must not be mixed with a base from the attrs.
        if( source != ATTRS_BASE_ONLY )
            attrs["MRNET_PORT_COUNT"] = count_str;
    }
    if( source == FROM_ENVIRONMENT ) {
        setenv( "MRNET_PORT_BASE", base_str, 1 );
        setenv( "MRNET_PORT_COUNT", count_str, 1 );
    }
    else if( source == ATTRS_BASE_ONLY ) {
        // A count of 1 would leave no port for the comm processes if it were
        // taken from the environment.
        setenv( "MRNET_PORT_COUNT", "1", 1 );
    }
    else if( source == ATTRS_OVER_ENV ) {
        // A range that must be ignored because the attrs give one.
        char decoy[16];
        snprintf( decoy, sizeof(decoy), "%u", base + 1000 );
        setenv( "MRNET_PORT_BASE", decoy, 1 );
        setenv( "MRNET_PORT_COUNT", "4", 1 );
    }

    const char* dummy_argv = NULL;
    Network* net = Network::CreateNetworkFE( topology, backend_exe,
                                             &dummy_argv, &attrs );
    unsetenv( "MRNET_PORT_BASE" );
    unsetenv( "MRNET_PORT_COUNT" );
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

    static const char* const source_name[] =
        { "attrs", "environment", "attrs over environment",
          "attrs, base with a leading zero",
          "attrs with a base only, environment with a count" };
    if( rc == 0 )
        fprintf( stdout, "Free range test (%s): %d listening nodes, all in "
                 "the range %u to %u\n", source_name[source], num_parents,
                 base, base + count - 1 );

    // Deleting the network shuts down the comm processes and back ends.
    delete net;
    return rc;
}

int main( int argc, char** argv )
{
    if( argc != 3 && argc != 5 ) {
        fprintf( stderr, "Usage: %s <topology file> <backend_exe> "
                 "[<port base> <port count>]\n", argv[0] );
        return EXIT_FAILURE;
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

    if( test_busy_range( argv[1], argv[2] ) == -1 )
        return EXIT_FAILURE;
    // A different range for each source, so that a failure to honor one
    // cannot be hidden by the ports another one used.
    if( test_free_range( argv[1], argv[2], base, count, FROM_ATTRS ) == -1 )
        return EXIT_FAILURE;
    if( test_free_range( argv[1], argv[2], base + 100, count,
                         FROM_ENVIRONMENT ) == -1 )
        return EXIT_FAILURE;
    if( test_free_range( argv[1], argv[2], base + 200, count,
                         ATTRS_OVER_ENV ) == -1 )
        return EXIT_FAILURE;
    if( test_free_range( argv[1], argv[2], base + 300, count,
                         ATTRS_LEADING_ZERO ) == -1 )
        return EXIT_FAILURE;
    if( test_free_range( argv[1], argv[2], base + 400, count,
                         ATTRS_BASE_ONLY ) == -1 )
        return EXIT_FAILURE;

    // Settings that are not decimal numbers from 0 to 65535 are errors, not
    // reasons to let the OS pick the ports.
    static const char* const bad_values[] =
        { "abc", "-1", "2000x", "", "70000", "65536", " 20000", "+20000" };
    for( size_t i = 0; i < sizeof(bad_values)/sizeof(bad_values[0]); i++ ) {
        if( test_invalid_setting( argv[1], argv[2], "MRNET_PORT_BASE",
                                  bad_values[i], false, base ) == -1 )
            return EXIT_FAILURE;
    }
    if( test_invalid_setting( argv[1], argv[2], "MRNET_PORT_BASE", "abc",
                              true, base ) == -1 )
        return EXIT_FAILURE;
    if( test_invalid_setting( argv[1], argv[2], "MRNET_PORT_COUNT", "abc",
                              false, base ) == -1 )
        return EXIT_FAILURE;
    if( test_invalid_setting( argv[1], argv[2], "MRNET_PORT_COUNT", "70000",
                              false, base ) == -1 )
        return EXIT_FAILURE;
    if( test_invalid_setting( argv[1], argv[2], "MRNET_PORT_COUNT", "-1",
                              true, base ) == -1 )
        return EXIT_FAILURE;

    fflush( stdout );
    return EXIT_SUCCESS;
}
