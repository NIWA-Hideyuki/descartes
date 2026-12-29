/*
 * Client program copyright (C) 2009 - 2026 H.Niwa 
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


#ifndef __MINGW32__ 

#include "config.h"
 
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <string.h>

#include <string>
#include <complex>

#include "syserr.h"
#include "bin_node.h"
#include "gc.h"
#include "var.h"
#include "pred.h"
#include "context.h"
#include "unify.h"
#include "builtin.h"
#include "sysmodule.h"

#include "proc.h"
#include "client.h"


int ProcClient(Node* val, int n, int status, char* sockname)
{
	int fd;
	struct sockaddr_un addr;
	char buf[1024+1];

	fd = socket(PF_UNIX, SOCK_STREAM, 0);
	if (fd < 0) {
		syserr("ProcClient error : socket \n");
		return 0;
	}

	bzero((char *) &addr, sizeof(addr));

	addr.sun_family = AF_UNIX;
	if (strlen(sockname) >= sizeof(addr.sun_path)) {
		close(fd);
		syserr("ProcClient error : too long socket name \n");
		return 0;
	}
	strncpy(addr.sun_path, sockname, sizeof(addr.sun_path)-1);
	addr.sun_path[sizeof(addr.sun_path)-1] = 0;

	int connect_retry = 0;
	while (connect(fd, (struct sockaddr *) &addr,
			sizeof(addr.sun_family) + strlen(addr.sun_path)) < 0) {
		if (++connect_retry > 50000) {
			close(fd);
			syserr("ProcClient error : connect \n");
			return 0;
		}
		usleep(100);
	}

	if (val->kind() != ATOM) {
		val = Nil;
	}

	std::string s;
	((Atom*)val)->toString(s);

	long double real = 0.0L, img = 0.0L;
	int floatflg = ((Atom*)val)->FloatFlag();
	if (floatflg) {
		((Atom*)val)->toFloat(real);
		((Atom*)val)->toImage(img);
	}
	
	int pktlen = s.length()+sizeof(int)*4;
	*(int*)buf = pktlen;
	*(int*)(buf+sizeof(int)) = n;
	*(int*)(buf+sizeof(int)*2) = status;
	*(int*)(buf+sizeof(int)*3) = floatflg;

	if (floatflg) {
		*(long double*)(buf+sizeof(int)*4) = real;
		*(long double*)(buf+sizeof(int)*4+sizeof(long double)) = img;
	} else {
		strncpy(buf+sizeof(int)*4, s.c_str(), 1024-sizeof(int)*4);
	}
	buf[1024] = 0;
	
	int rc, retry;
	for (retry = 0; retry < MAXCORE; retry++) {
		rc = send(fd, buf, 1024, 0);
		if (rc >= 0) {
			break;
		}
	}
	if (rc < 0) {
		shutdown(fd, SHUT_RDWR);
		close(fd);
//		syserr("ProcClient : send error \n");
		return 0;
	}

//printf("ProcClient send \n");
//printf("buf %s \n", buf+8);

	int i, l = s.length();
	for (i = 1024; i < l; i+=1024) {
		strncpy(buf, s.c_str(), 1024);

		rc = send(fd, buf, 1024, 0);
		if (rc < 0) {
			shutdown(fd, SHUT_RDWR);
			close(fd);
			syserr("ProcClient : send error \n");
			return 0;
		}
//printf(" ...buf %s \n", buf);
	}
	
//printf("client   buf %s \n", buf+8);

	shutdown(fd, SHUT_RDWR);
	close(fd);

	return 1;
}

#endif /* __MINGW32__ */
