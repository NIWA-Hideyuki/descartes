/*
 * time out program copyright (C) 2009 - 2026 H.Niwa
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


#ifndef __TIMEOUT_H
#define __TIMEOUT_H

class timeout {
private:
	
public:
	timeout*	next;
	long long	time;
	jmp_buf		jbuf;

	timeout(long long t);
	virtual ~timeout();

};


extern void CheckTime();
extern timeout* RegistTime(long long tm);

#endif

