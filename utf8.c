/*
 * UTF8 code program copyright (C) 2009 - 2026 H.Niwa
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
#include <string.h>

#include <string>
#include <complex>

#include "syserr.h"

#include "bin_node.h"


int CharUTF8Len(unsigned char c)
{
	if (c >= 0xfc) {
		return 6;
	} else if (c >= 0xf8) {
		return 5;
	} else if (c >= 0xf0) {
		return 4;
	} else if (c >= 0xe0) {
		return 3;
	} else if (c >= 0xc2) {
		return 2;
	}

	return 1;
}

static int GetUTF8Char(char* str, char* s1)
{
	int i;	
	int n = CharUTF8Len(str[0]);

	if (n == 0) {
		s1[0] = 0;
		return 0;
	}
	
	for (i = 0; i < n; i++) {
		if (str[i] == 0) {
			break;
		}
		s1[i] = str[i];
	}
	s1[i] = 0;

	return i;
}

Node* UTF8Char(char* str)
{
	Node*	nd = Nil;
	Node*	n = Nil;
	int	i;
	int	l;
	char	s[7];
	
	for (i = 0; str[i] != 0; i += l) {
		l = GetUTF8Char(str+i, s);
		n = MkList(new Atom(s));
		nd = Append(nd, n);
	}
	return nd;
}

int UTF8Len(char* str)
{
	int	i;
	int	len = 0;
	int	l;
	char	s[7];
		
	for (i = 0; str[i] != 0; i += l) {
		l = GetUTF8Char(str+i, s);
		len++;
	}
	return len;
}


void UTF8toupper(char* input, char* output)
{
	int	i = 0;
	int	n = strlen(input);

	while (i < n) {
		unsigned char c = (unsigned char)input[i];
		if (c < 0x80) {
			output[i] = (char)toupper((unsigned char)input[i]);
			i++;
		} else if ((c == 0xef) && (i + 2 < n)) {
			unsigned char c1 = (unsigned char)input[i+1];
			unsigned char c2 = (unsigned char)input[i+2];
			output[i] = input[i];
			if ((c1 == 0xbd) && (c2 >= 0x81) && (c2 <= 0x9a)) {
				output[i+1] = (char)0xbc;
				output[i+2] = (char)(c2 + 0x20);
			} else {
				output[i+1] = (char)c1;
				output[i+2] = (char)c2;
			}
			i += 3;
		} else {
			output[i] = input[i];
			i++;
		}
	}
	output[n] = 0;
}

void UTF8tolower(char* input, char* output)
{
	int	i = 0;
	int	n = strlen(input);

	while (i < n) {
		unsigned char c = (unsigned char)input[i];
		if (c < 0x80) {
			output[i] = (char)tolower((unsigned char)input[i]);
			i++;
		} else if ((c == 0xef) && (i + 2 < n)) {
			unsigned char c1 = (unsigned char)input[i+1];
			unsigned char c2 = (unsigned char)input[i+2];
			output[i] = input[i];
			if ((c1 == 0xbc) && (c2 >= 0xa1) && (c2 <= 0xba)) {
				output[i+1] = (char)0xbd;
				output[i+2] = (char)(c2 - 0x20);
			} else {
				output[i+1] = (char)c1;
				output[i+2] = (char)c2;
			}
			i += 3;
		} else {
			output[i] = input[i];
			i++;
		}
	}
	output[n] = 0;
}


