/****************************************************************************
 *  Copyright 2003-2026 Dorian C. Arnold, Philip C. Roth, Barton P. Miller  *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/

#include "utils.h"
#include "mrnet/Error.h"

namespace MRN
{

ErrorDef errors[] = {
    { ERR_NONE, ERR_INFO, ERR_IGNORE, "MRNet: No Error"},
    { ERR_TOPOLOGY_FORMAT, ERR_CRIT, ERR_ABORT, "MRNet: Topology error: file has incorrect format"},
    { ERR_TOPOLOGY_CYCLE, ERR_CRIT, ERR_ABORT, "MRNet: Topology error: cycle exists"},
    { ERR_TOPOLOGY_NOTCONNECTED, ERR_CRIT, ERR_ABORT, "MRNet: Topology error: not fully connected"},
    { ERR_NETWORK_FAILURE, ERR_CRIT, ERR_ABORT, "MRNet: Network failure"},
    { ERR_FORMATSTR, ERR_ERR, ERR_ALERT, "MRNet: Format string mismatch"},
    { ERR_PACKING, ERR_CRIT, ERR_ABORT, "MRNet: Packet encoding/decoding failure"},
    { ERR_INTERNAL, ERR_CRIT, ERR_ABORT, "MRNet: Internal failure"},
    { ERR_SYSTEM, ERR_ERR, ERR_ABORT, "MRNet: System/library call failure"},
    { ERR_CODE_LAST, ERR_LEVEL_LAST, ERR_RESPONSE_LAST, "MRNet: Bad error code"}
};


void Error::error( ErrorCode e, Rank, const char * fmt, ... ) const
{
    // The buffer is on the stack, not static, so that two threads can raise
    // an error at the same time without overwriting each other's text.  They
    // do: every connection to a parent or child has its own send thread and
    // receive thread (PeerNode::send_thread_main() and recv_thread_main()),
    // which raise ERR_PACKING while they encode and decode packets, and the
    // event detection thread and the application's threads, which share the
    // Network, raise errors as well.  The message printed below is what a
    // user has to go on when a tree breaks, and with a shared buffer it could
    // be a mix of two messages, or change while it is being printed.
    char buf[1024];

    MRN_errno = e;

    va_list arglist;
    va_start( arglist, fmt );
    vsnprintf( buf, sizeof(buf), fmt, arglist );
    va_end( arglist );

    // Print with the text of e, not through perror(): perror() reads
    // MRN_errno, which another thread using the same object (a Network is
    // shared by threads) can change after we set it above, and the message
    // would then be printed under the name of the other error.
    ErrorResponse resp = errors[e].response;
    switch( resp ) {
    case ERR_ABORT:
        mrn_dbg( 1, mrn_printf(FLF, stderr, "%s: %s\n", errors[e].msg, buf) );
        //TODO: really abort? exit(-1);
        break;
    case ERR_ALERT:
        mrn_dbg( 1, mrn_printf(FLF, stderr, "%s: %s\n", errors[e].msg, buf) );
        //TODO: really report? Event::new_Event( ERROR_EVENT, e, r, string(buf) );
        break;
    default:
        break;
    }
}

void Error::perror(const char *str) const
{
    mrn_dbg(1, mrn_printf(FLF, stderr, "%s: %s\n", errors[MRN_errno].msg, str) );
}

} // namespace MRN
