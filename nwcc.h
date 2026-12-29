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

#ifndef __NWCC_H
#define __NWCC_H
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
using namespace std;

#include "nwcc.h"
#include "nwcclex.h"


extern	int	EndFlg;

extern	char	TOKEN[];
extern  int	tokenPt;

extern	FILE	*pr;

extern	int	NwccMain();
extern	int	WORD();
extern	int	ErrorFlg;
extern	FILE	*RdFp;

extern	int	GetChar();
extern	void	PutChar();
extern	void	UnGetChar(int c);

#endif  /* __NWCC_H */
