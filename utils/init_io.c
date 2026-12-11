/* $Id: init_io.c,v 1.8 2012/11/15 20:38:28 durrenberger1 Exp $ */
/*
 * Database access initialization routines.
 *
 * Copyright (c) 1997 Regents of the University of California
 */

#include "driver.h"

/************************************************************
 * TAG( is_mili_db )
 *
 * Verify a Mili database family by looking for an "A" file
 * and reading the Mili magic byte sequence at its beginning.
 */
Bool_type is_mili_db(char *fname)
{
    static const char magic_bytes[] = "mili";
    char mili_fname[M_MAX_NAME_LEN];
    char cbuf[sizeof(magic_bytes)];
    FILE *p_f;
    size_t count;

    snprintf(mili_fname, sizeof(mili_fname), "%sA", fname);

    p_f = fopen(mili_fname, "rb");
    if ( p_f == NULL )
    {
        return FALSE;
    }

    count = fread(cbuf, 1, sizeof(magic_bytes) - 1, p_f);
    fclose(p_f);

    return count == sizeof(magic_bytes) - 1 &&
           memcmp(cbuf, magic_bytes, sizeof(magic_bytes) - 1) == 0;
}

/************************************************************
 * TAG( is_known_db )
 *
 * Verify that a path names a supported database format.
 */
Bool_type is_known_db(char *fname, Database_type *p_db_type)
{
    if ( !is_mili_db(fname) )
    {
        return FALSE;
    }

    *p_db_type = MILI_DB_TYPE;
    return TRUE;
}
