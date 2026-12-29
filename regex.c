/*
 * Regular Expression program copyright (C) 2009 - 2026 H.Niwa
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

#ifndef __MINGW32__
#include <regex.h>
#endif /* __MINGW32__ */

#include <string>
#include <complex>

#include "syserr.h"

#ifdef __MINGW32__
int Regex(std::string ptn, std::string str, 
		std::string& forestr, std::string& matchstr, 
			std::string& reststr)
{
	syserr("disable regex\n");
	return 0;
}

int Sub(std::string ptn, std::string str, 
		std::string replacestr, std::string& outputstr)
{
	syserr("disable sub\n");
	return 0;
}

int GSub(std::string ptn, std::string str, 
		std::string replacestr, std::string& outputstr)
{
	syserr("disable gsub\n");
	return 0;
}

#else 

int Regex(std::string ptn, std::string str, 
		std::string& forestr, std::string& matchstr, 
			std::string& reststr)
{
	int	r;
	regex_t	reg;
	regmatch_t match[1];

	matchstr = "";

	if ((r = regcomp(&reg, ptn.c_str(), REG_EXTENDED)) != 0) {
		syserr("internal error: regcomp %d \n", r);
		return 0;
	}
	
	r =  regexec(&reg, str.c_str(), 1, match, 0);

	if (r != 0) {
		forestr = "";
		matchstr = "";
		reststr = str;

		char errbuf[256];
		if (r != REG_NOMATCH) {
			regerror(r, &reg, errbuf, 256-1);
			regfree(&reg);
			syserr("regex: execution error. \n %s \n", errbuf);
			return 0;
		}
		regfree(&reg);
		return 0;
	}
	regfree(&reg);

	forestr = str.substr(0, match[0].rm_so);
	matchstr = str.substr(match[0].rm_so, match[0].rm_eo-match[0].rm_so);
	reststr = str.substr(match[0].rm_eo, str.length());
	
	return 1;
}

int RegexSub(std::string ptn, std::string str, 
		std::string& forestr, std::string& matchstr, 
			std::string& reststr)
{
	int	r;
	regex_t	reg;
	regmatch_t match[1];

	matchstr = "";

	if ((r = regcomp(&reg, ptn.c_str(), REG_EXTENDED)) != 0) {
		return 0;
	}
	
	r =  regexec(&reg, str.c_str(), 1, match, 0);
	regfree(&reg);

	if (r != 0) {
		forestr = "";
		matchstr = "";
		reststr = str;
		return 0;
	}

	forestr = str.substr(0, match[0].rm_so);
	matchstr = str.substr(match[0].rm_so, match[0].rm_eo-match[0].rm_so);
	reststr = str.substr(match[0].rm_eo, str.length());
	
	return 1;
}

int Sub(std::string ptn, std::string str, 
		std::string replacestr, std::string& outputstr)
{
	std::string fore, match, rest;
	int r;
	
	if (r = RegexSub(ptn, str, fore, match, rest)) {
//printf("Sub Regex fore %s match %s rest %s \n", fore.c_str(), match.c_str(), rest.c_str());
		outputstr = fore + replacestr + rest;
		return 1;
	} else {
		outputstr = str;
		return -1;
	}
}

int GSub(std::string ptn, std::string str, 
		std::string replacestr, std::string& outputstr)
{
	std::string result, cur = str;
	long long guard = 0;
	while (guard++ < 10000000LL) {
		std::string fore, match, rest;
		if (!RegexSub(ptn, cur, fore, match, rest) || (cur == rest)) {
			result += cur;
			outputstr = result;
			return 1;
		}
		result += fore;
		result += replacestr;
		cur = rest;
	}
	outputstr = result + cur;
	return 1;
}

#endif /* __MINGW32__ */

