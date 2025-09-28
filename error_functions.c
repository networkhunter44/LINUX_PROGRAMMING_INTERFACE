# include <stdarg.h>
# include "error_functions.h"
# include "ename.c.h"
# include "tlpi_hdr.h"

NORETURN static void terminate(Boolean use_exit3){
	char * s;
	s = getenv("EF_DUMPCORE");

	if(s != NULL && *s != '\0')
		abort();
	else if(use_exit3)
		exit(EXIT_FAILURE);
	else
		_exit(EXIT_FAILURE);
}

static void output_error(Boolean use_error, int error, Boolean fflush_stdout, 
		const char *format, va_list ap){
# define BUFSIZE 500
	char user_message[BUFSIZE], error_text[BUFSIZE], buffer[BUFSIZE];
	vsnprintf(user_message, BUFSIZE, format, ap);

	if(use_error){
		snprintf(error_text, BUFSIZE, "[%s %s]",
				(error > 0 && error <= MAX_ENAME) ? ename[error] : "UNKNOWN",
				strerror(error));
	}
	else{
		snprintf(error_text, BUFSIZE, ":");
	}

	snprintf(buf, BUFSIZE, "ERROR%s %s\n", error_text, user_message);

	if(fflush_stdout)
		fflush(stdout);
	fputs(buf, stderr);
	fflush(stderr);

}

void error_message(const char *format){
	va_list arg_list;
	int saved_errno = errno;

	va_start(arg_list, format);
	output_error(TRUE, errno, TRUE, format, arg_list);
	va_end(arg_list);

	errno = saved_errno;
}

void error_exit(const char *format){
	va_list arg_list;
	va_start(arg_list, format);
	output_error(TRUE, errno, TRUE, format, arg_list);
	va_end(arg_list);
	terminate(TRUE);
}


void err_exit(const char *format){
	va_list arg_list;
	va_start(arg_list, format);
	output_error(TRUE, errno, FALSE, format, arg_list);
	va_end(arg_list);
	terminate(FALSE);
}


void fatal(const char *format){
	va_list arg_list;
	va_start(arg_list, format);
	output_error(FALSE, 0, TRUE, format, arg_list);
	va_end(arg_list);
	terminate(TRUE);
}

void error_exit_EN(int error, const char *format){
	va_list arg_list;
	va_start(arg_list, format);
	output_error(TRUE, error, TRUE, format, arg_list);
	va_end(arg_list);
	terminate(TRUE);
}

void usage_error(const char *format){

}
