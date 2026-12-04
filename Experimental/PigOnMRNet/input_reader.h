/****************************************************************************
 *  Copyright 2003-2026 Dorian C. Arnold, Philip C. Roth, Barton P. Miller  *
 *                  Detailed MRNet usage rights in "LICENSE" file.          *
 ****************************************************************************/


#if !defined( input_reader_h )
#define input_reader_h 1

#include <iostream>
using std::cerr;

#include <fstream>
using std::ifstream;

#include <string>
using std::string;

#include <vector>
using std::vector;

#include "boar.h"

vector< vector<string> > read_input(
    string filename,
    int num_fields
    );

#endif // input_reader_h

