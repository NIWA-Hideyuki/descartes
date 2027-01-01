/*
 * sys module program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __SYSMODULE_H
#define __SYSMODULE_H

#include <time.h>


// program start time
struct ProgTime {
	long long	start_time;
	clock_t		start_utime;
	clock_t		start_stime;
	clock_t		start_cutime;
	clock_t		start_cstime;
};

extern struct ProgTime progtime;

// lib path
#define DLIBPATH	"DLIBPATH"
extern Node* dlibpathnode;
extern void GetLibPath();

// TMP path
#define TMPPATH		"TMP"
extern const char*	tmppath;
extern void GetTmpPath();

// network options (--net-allow, --net-ca-cert)
extern void SetNetAllow(const char* spec);
extern void SetNetCaCert(const char* path);

extern int sysmodule(Context* cx, Node* goalscar, Node* goalscdr,
					Node* goals, List* module, int& r);

extern int GetlineEval();

extern int AutoGetLine(Context* cx, Node* goals);
extern int WriteNl(Context* cx, Node* goalscar, List* module);
extern int FuncArg(Context* cx, Node*& args, Node* goalscar, List* module);

extern int DoDelVar(Context* cx, Node* goalscar, List* module);

#endif 


