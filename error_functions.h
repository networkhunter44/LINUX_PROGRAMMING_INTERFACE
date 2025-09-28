# ifndef ERROR_FUNCTIONS_H
# define ERROR_FUNCTIONS_H

void error_message(const char *format, ...);

// The following macro is going to inform the compiler of a non returning function so that the compiler can avoid
// dead code and for better control flow analysis

# if defined(__STDC_VERSION__) && __STDC_VERSION >= 201112L
	# define NORETURN _Noreturn

# elif defined(__GNUC__)
	# define NORETURN __attribute__((noreturn))

# else
	# define NORETURN

# endif

NORETURN void error_exit(const char *format, ...);

NORETURN void fatal(const char *format, ...);

NORETURN void commandline_error(const char *format, ...);

NORETURN void usage_error(const char *format, ...);

NORETURN void err_exit(const char *format, ...);

NORETURN void error_exit_EN(int error_number, const char *format, ...);

# endif
