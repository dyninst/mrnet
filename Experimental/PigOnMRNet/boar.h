/****************************************************************************
 *  Copyright 2003-2026 Dorian C. Arnold, Philip C. Roth, Barton P. Miller  *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/


#if !defined( boar_h )
#define boar_h 1

#include <string>
using std::string;

#include <vector>
using std::vector;

#include "mrnet/Types.h"

#define uint uint32_t

// boar-specific defines, types, etc...

typedef enum
{
    EXIT=FirstApplicationTag,
    DATA,
    START,
    DONE
}
Protocol;

typedef enum
{
    LOAD,
    STORE,
    FILTER,
    ORDER,
    CROSS,
    DISTINCT,
    COGROUP,
    UNION,
    SPLIT,
    GENERATE,
    FLATTEN,
    LIMIT
}
physical_op_type;

typedef vector<string> tuple;

#endif // boar_h

