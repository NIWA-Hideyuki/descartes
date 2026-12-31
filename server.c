/*
 * Server program copyright (C) 2009 - 2026 H.Niwa 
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
#include <sys/stat.h>
#include <sys/time.h>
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

#include "server.h"


#ifdef __linux__
static int
IsDescendant (pid_t pid)
{
  pid_t self = getpid ();
  int depth;

  for (depth = 0; (depth < 64) && (pid > 1); depth++)
    {
      char path[64];
      char buf[512];
      FILE *f;
      char *p;
      int ppid = 0;

      if (pid == self)
	{
	  return 1;
	}
      snprintf (path, sizeof (path), "/proc/%d/stat", (int) pid);
      f = fopen (path, "r");
      if (f == NULL)
	{
	  return 0;
	}
      if (fgets (buf, sizeof (buf), f) == NULL)
	{
	  fclose (f);
	  return 0;
	}
      fclose (f);
      p = strrchr (buf, ')');
      if (p == NULL)
	{
	  return 0;
	}
      if (sscanf (p + 1, " %*c %d", &ppid) != 1)
	{
	  return 0;
	}
      pid = (pid_t) ppid;
    }
  return 0;
}
#endif

static int
AcceptPeer (int fd1)
{
  struct sockaddr_un caddr;
  socklen_t len;
  int fd2;

  for (;;)
    {
      len = sizeof (caddr);
      fd2 = accept (fd1, (struct sockaddr *) &caddr, &len);
      if (fd2 < 0)
	{
	  return -1;
	}
#ifdef __linux__
      {
	struct ucred cred;
	socklen_t clen = sizeof (cred);
	if ((getsockopt (fd2, SOL_SOCKET, SO_PEERCRED,
			 (char *) &cred, &clen) == 0) &&
	    ((cred.uid != geteuid ()) || !IsDescendant (cred.pid)))
	  {
	    close (fd2);
	    continue;
	  }
      }
#endif
      {
	struct timeval tv;
	tv.tv_sec = 10;
	tv.tv_usec = 0;
	setsockopt (fd2, SOL_SOCKET, SO_RCVTIMEO, (char *) &tv, sizeof (tv));
      }
      return fd2;
    }
}


int ProcServer(Node* &val, int n, char* sockname)
{
	int fd1, fd2;
	struct sockaddr_un saddr;
	char buf[1024+1];


	fd1 = socket(PF_UNIX, SOCK_STREAM, 0);
	if (fd1 < 0) {
		syserr("ProcServer error : socket \n");
		return 0;
	}

	bzero((char *) &saddr, sizeof(saddr));

	saddr.sun_family = AF_UNIX;
	if (strlen(sockname) >= sizeof(saddr.sun_path)) {
		close(fd1);
		syserr("ProcServer error : too long socket name \n");
		return 0;
	}
	strncpy(saddr.sun_path, sockname, sizeof(saddr.sun_path)-1);
	saddr.sun_path[sizeof(saddr.sun_path)-1] = 0;

	unlink(sockname);
	if (bind(fd1, (struct sockaddr *) &saddr,
		     sizeof(saddr.sun_family) + strlen(sockname)) < 0) {
		close(fd1);
		unlink(sockname);
		syserr("ProcServer error : bind \n");
		return 0;
	}
	chmod(sockname, S_IRUSR | S_IWUSR);

	if (listen(fd1, 1) < 0) {
		close(fd1);
		unlink(sockname);
		syserr("ProcServer error : listen \n");
		return 0;
	}

	int	i, ret;

	if (val == Nil) {
		for (i = 0; i < n; i++) {
			val = Cons(Nil, val);
		}
	}

	int pno;
	for (pno=0; pno < n; pno++) {
		if ((fd2 = AcceptPeer (fd1)) < 0) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			unlink(sockname);
			syserr("ProcServer error : accept \n");
			return 0;
		}
//printf("ProcServer recv \n");

		ret = recv(fd2, buf, 1024, 0);
		if (ret < (int)(sizeof(int)*4)) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			close(fd2);
			unlink(sockname);
			syserr("ProcServer error : recv error \n");
			return 0;
		}

		int* pktlen    = (int*)buf;
		int* num       = (int*)(buf+sizeof(int));
		int* status    = (int*)(buf+sizeof(int)*2);
		int* floatflg  = (int*)(buf+sizeof(int)*3);
		buf[1024] = 0;

//printf("ProcServer n %d pktlen %d num %d status %d : %s\n", n, *pktlen, *num, *status, buf+12);
		if ((*num < 0) || (*num >= n) ||
		    (*pktlen < (int)(sizeof(int)*4)) ||
		    (*pktlen > 64*1024*1024) ||
		    ((*status != 0) && (*status != 1)) ||
		    ((*floatflg != 0) && (*floatflg != 1)) ||
		    ((*status == 1) && (*floatflg != 0) &&
		     (ret < (int)(sizeof(int)*4 + sizeof(long double)*2)))) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			close(fd2);
			unlink(sockname);
			syserr("ProcServer error : invalid packet \n");
			return 0;
		}

		if (*status == 1) {
			if (*floatflg) {
				long double* real  
					= (long double*)(buf+sizeof(int)*4);
				long double* image  
					= (long double*)(buf+sizeof(int)*4
							+sizeof(long double));
				std::complex<long double> c(*real, *image);
				
				int j;
				Node* nd = val;
				for (j = 0; j < *num; j++) {
					nd = nd->Cdr();
				}
				((List*)nd)->SetCar(mka(c));

			} else {				
				std::string s = buf+sizeof(int)*4;
		
				int i, l = *pktlen;
				if (l > 64*1024*1024) {
					shutdown(fd1, SHUT_RDWR);
					close(fd1);
					close(fd2);
					unlink(sockname);
					syserr("ProcServer error : too long packet \n");
					return 0;
				}
				for (i = 1024; i < l; i+=1024) {
					ret = recv(fd2, buf, 1024, 0);
					if (ret <= 0) {
						shutdown(fd1, SHUT_RDWR);
						close(fd1);
						close(fd2);
						unlink(sockname);
						syserr("ProcServer error : recv error \n");
						return 0;
					}
					buf[ret] = 0;
					s += buf;
				}

				int j;
				Node* nd = val;
				for (j = 0; j < *num; j++) {
					nd = nd->Cdr();
				}
				((List*)nd)->SetCar(mka((char*)s.c_str()));
			}
		}		
		close(fd2);

//printf("server pno %d \n", pno);
//PrintNode("LIST val ", val);

	}
	
	shutdown(fd1, SHUT_RDWR);
	close(fd1);
	
	unlink(sockname);
	return 1;
}

int FirstProcServer(Node* &val, int n, char* sockname)
{
	int fd1, fd2;
	struct sockaddr_un saddr;
	char buf[1024+1];

	fd1 = socket(PF_UNIX, SOCK_STREAM, 0);
	if (fd1 < 0) {
		syserr("ProcServer error : socket \n");
		return 0;
	}

	bzero((char *) &saddr, sizeof(saddr));

	saddr.sun_family = AF_UNIX;
	if (strlen(sockname) >= sizeof(saddr.sun_path)) {
		close(fd1);
		syserr("ProcServer error : too long socket name \n");
		return 0;
	}
	strncpy(saddr.sun_path, sockname, sizeof(saddr.sun_path)-1);
	saddr.sun_path[sizeof(saddr.sun_path)-1] = 0;

	unlink(sockname);
	if (bind(fd1, (struct sockaddr *) &saddr,
		     sizeof(saddr.sun_family) + strlen(sockname)) < 0) {
		close(fd1);
		unlink(sockname);
		syserr("ProcServer error : bind \n");
		return 0;
	}
	chmod(sockname, S_IRUSR | S_IWUSR);

	if (listen(fd1, 1) < 0) {
		close(fd1);
		unlink(sockname);
		syserr("ProcServer error : listen \n");
		return 0;
	}

	int	i, ret;

	if (val == Nil) {
		for (i = 0; i < n; i++) {
			val = Cons(Nil, val);
		}
	}

	int pno;
	for (pno=0; pno < n; pno++) {
		if ((fd2 = AcceptPeer (fd1)) < 0) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			unlink(sockname);
			syserr("ProcServer error : accept \n");
			return 0;
		}

		ret = read(fd2, buf, 1024);
		if (ret < (int)(sizeof(int)*4)) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			close(fd2);
			unlink(sockname);
			syserr("ProcServer error : recv error \n");
			return 0;
		}

		int* pktlen    = (int*)buf;
		int* num       = (int*)(buf+sizeof(int));
		int* status    = (int*)(buf+sizeof(int)*2);
		int* floatflg  = (int*)(buf+sizeof(int)*3);
		buf[1024] = 0;

		if ((*num < 0) || (*num >= n) ||
		    (*pktlen < (int)(sizeof(int)*4)) ||
		    (*pktlen > 64*1024*1024) ||
		    ((*status != 0) && (*status != 1)) ||
		    ((*floatflg != 0) && (*floatflg != 1)) ||
		    ((*status == 1) && (*floatflg != 0) &&
		     (ret < (int)(sizeof(int)*4 + sizeof(long double)*2)))) {
			shutdown(fd1, SHUT_RDWR);
			close(fd1);
			close(fd2);
			unlink(sockname);
			syserr("ProcServer error : invalid packet \n");
			return 0;
		}

		if (*status == 1) {
			if (*floatflg) {
				long double* real  
					= (long double*)(buf+sizeof(int)*4);
				long double* image  
					= (long double*)(buf+sizeof(int)*4
							+sizeof(long double));
				std::complex<long double> c(*real, *image);
				
				val = mka(c);
				close(fd2);
				break;
			} else {
				std::string s = buf+sizeof(int)*4;
//printf("server %s %s \n", buf+12, s.c_str());
		
				int i, l = *pktlen;
				if (l > 64*1024*1024) {
					shutdown(fd1, SHUT_RDWR);
					close(fd1);
					close(fd2);
					unlink(sockname);
					syserr("ProcServer error : too long packet \n");
					return 0;
				}
				for (i = 1024; i < l; i+=1024) {
					ssize_t sz = read(fd2, buf, 1024);
					if (sz <= 0) {
						shutdown(fd1, SHUT_RDWR);
						close(fd1);
						close(fd2);
						unlink(sockname);
						syserr("ProcServer error : recv error \n");
						return 0;
					}
					buf[sz] = 0;
					s += buf;
//printf("... server %s %s \n", buf, s.c_str());
				}

				val = mka((char*)s.c_str());
				close(fd2);
				break;
			}
		}		
		close(fd2);

//printf("server pno %d \n", pno);
//PrintNode("LIST val ", val);

	}
	
	shutdown(fd1, SHUT_RDWR);
	close(fd1);
	
	unlink(sockname);
	return 1;
}

#endif /* __MINGW32__ */
