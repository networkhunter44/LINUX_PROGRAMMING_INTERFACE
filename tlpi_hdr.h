# ifndef TLPI_HDR_H
# define TLPI_HDR_H

# include <stdio.h>		// I/O operations
# include <string.h>		// String manipulation
# include <stdlib.h>		// Standard C function prototypes, EXIT_SUCCESS and EXIT_FAILURE
# include <errno.h>		// Declares errno and defines error constants
# include <unistd.h>		// Prototypes for different system calls
# include <sys/types.h>		// Definition of commonly used types in C
# include "error_functions.h"
# include "get_num.h"

typedef enum {FALSE, TRUE} Boolean;

# define min(a, b) ((a) < (b) ? (a) : (b))
# define max(a, b) ((a) > (b) ? (a) : (b))

# endif
