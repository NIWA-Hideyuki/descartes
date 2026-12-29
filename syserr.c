/*
 *  error operation copyright (C) 2009 - 2026 H.Niwa 
 */

/*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdarg.h>
#include <setjmp.h>

#if HAVE_LIBNCURSES && !defined(__MINGW32__)
#ifdef __CYGWIN__
#include <ncurses/ncurses.h>
#else
#include <ncurses.h>
#endif
#endif

#include <string>
#include <complex>

#include "syserr.h"
#include "bin_node.h"
#include "context.h"
#include "ncurlib.h"

extern jmp_buf program_jb;

Node* ErrGoal = Nil;

void syslist(Node* n)
{
	fprintf(stderr, "error: ");
	n->print(stderr);
	fprintf(stderr, "\n");
}


void syserr(const char* fmt, ...)
{
	extern int LineNumber();

#if HAVE_LIBNCURSES && !defined(__MINGW32__)
	if (ncurlibflag) {
		ncurlibflag = 0;
		endwin();
	}
#endif

	fprintf(stderr, "\n");
	if (ErrGoal != Nil) {
		fprintf(stderr, "==> ");
		ErrGoal->print(stderr);
		fprintf(stderr, "\n");
	}

	va_list	argp;

	va_start(argp, fmt);

	fprintf(stderr, "# %d : error... ", LineNumber());	
	vfprintf(stderr, fmt, argp );
	fprintf(stderr, "\n");
	fflush(stdout);
	fflush(stderr);

	longjmp(program_jb, -1);
}

void sysexit(int r)
{
	longjmp(program_jb, r+2);
}


