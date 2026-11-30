/****************************************************************************
 * Copyright © 2003-2015 Dorian C. Arnold, Philip C. Roth, Barton P. Miller *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/

#include "RSHFrontEndNode.h"

namespace MRN
{

// The listening port range configured through MRNET_PORT_BASE and
// MRNET_PORT_COUNT, or UnknownPort / 0 (the OS assigns the port) if none.
static Port listening_port_base( Network* n )
{
    Port base = UnknownPort;
    unsigned int count = 0;
    if( ! n->get_ListeningPortRange( base, count ) )
        return UnknownPort;
    return base;
}

static unsigned int listening_port_count( Network* n )
{
    Port base = UnknownPort;
    unsigned int count = 0;
    if( ! n->get_ListeningPortRange( base, count ) )
        return 0;
    return count;
}

RSHFrontEndNode::RSHFrontEndNode( Network* inetwork,
                                  std::string const& ihostname,
                                  Rank irank )
  : CommunicationNode( ihostname, UnknownPort, irank ),
    ParentNode( inetwork, ihostname, irank, -1, UnknownPort,
                listening_port_base( inetwork ),
                listening_port_count( inetwork ) ),
    RSHParentNode(),
    FrontEndNode( inetwork, ihostname, irank )
{
}

RSHFrontEndNode::~RSHFrontEndNode( void  )
{
}

} // namespace MRN
