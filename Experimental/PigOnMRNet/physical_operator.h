/****************************************************************************
 *  Copyright 2003-2026 Dorian C. Arnold, Philip C. Roth, Barton P. Miller  *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/


#if !defined( physical_operator_h )
#define physical_operator_h 1

#include "boar.h"

class physical_operator
{
public:

    int operator_id, host_node_id;
    physical_op_type op_type;
    vector<int> inputs, outputs;

    physical_operator()
    {
    }
    
    ~physical_operator()
    {
    }

};

#endif // physical_operator_h

