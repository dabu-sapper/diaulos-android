/**************************************************************************
 *									  *
 *		 Copyright (C) 1995, Silicon Graphics, Inc.		  *
 *									  *
 *  These coded instructions, statements, and computer programs  contain  *
 *  unpublished  proprietary  information of Silicon Graphics, Inc., and  *
 *  are protected by Federal copyright law.  They  may  not be disclosed  *
 *  to  third  parties  or copied or duplicated in any form, in whole or  *
 *  in part, without the prior written consent of Silicon Graphics, Inc.  *
 *									  *
 **************************************************************************/

#include "guint.h"

/*
 *  Return a pseudorandom 32 bit number
 *  try the RAND macro too
 *   
 */
static unsigned int xseed = 174823885; // PORT: file scope, for Port_GuRandomSeed

// PORT: battle cross-check (src/port/xcheck.c): both games restart the generator at each move's presentation, so the
// particles that draw from it match
void Port_GuRandomSeed(unsigned int seed)
{
    xseed = seed;
}

// Read-only cross-check diagnostic; does not advance the generator.
unsigned int Port_GuRandomState(void)
{
    return xseed;
}

int guRandom(void)
{
    unsigned int x;

    x = (xseed<<2) + 2;

    x *= (x+1);
    x = x >> 2;

    xseed = x;

    return( x );
}
