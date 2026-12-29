/*
 * mkstemp program copyright (C) 2009 - 2026 H.Niwa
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
#ifndef __MINGW32__
#include <unistd.h>
#endif


#ifdef __MINGW32__

#include<windows.h>

#define MAXPATHLEN	MAX_PATH

static char temppath[MAXPATHLEN];

char lasttemp[MAXPATHLEN] = {0,0};
FILE* lastfd = NULL;

FILE* MksTemp(char* templ)
{
	FILE* fd;

	if(GetTempPath(MAXPATHLEN, temppath)!=0){
//printf("temppath %s\n", temppath);
		if(GetTempFileName(temppath, "dtm", 0, templ) != 0){

		strncpy(lasttemp, templ, MAXPATHLEN-1);
		lasttemp[MAXPATHLEN-1] = 0;
		lastfd = NULL;
		
		lastfd = fd = fopen(templ, "w+b");
		if(fd != NULL)
			return fd;
		}
	}
	return NULL;
}
#else 
FILE* MksTemp(char* templ)
{
	int f = mkstemp(templ);
	if (f < 0) {
		return NULL;
	}
	FILE* fd = fdopen(f, "w+");
	if (fd == NULL) {
		close(f);
		return NULL;
	}
	return fd;
}
#endif

