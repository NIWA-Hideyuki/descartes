bin_PROGRAMS = descartes

descartes_SOURCES =   pl.c pllex.c unify.c \
	bin_node.c gc.c var.c pred.c syserr.c builtin.c \
	expression.c context.c module.c let.c regex.c token.c \
	func.c 	timeout.c utf8.c euc.c sjis.c code.c help.c mkstemp.c \
	cwd.c sysmodule.c format.c sleep.c complx.c lisp.c compiler.c \
	matrix.c ncurlib.c lib_include.c opcall.c server.c client.c \
	proc.c generator.c checkreserved.c \
	bin_node.h  config.h func.h let.h nwcclex.h  syserr.h \
	token.h builtin.h   context.h gc.h module.h  pllex.h  \
	sysmodule.h  unify.h code.h expression.h  help.h  nwcc.h  \
	pred.h timeout.h var.h lisp.h compiler.h \
	matrix.h ncurlib.h lib_include.h opcall.h server.h client.h \
	proc.h generator.h checkreserved.h 


EXTRA_PROGRAMS = nwcc

nwcc_SOURCES = nwcc.c nwcclex.c

CC = c++
NWCC = nwcc

pl.c	  : pl.n
	rm -f nwcc
	$(CC) -o nwcc nwcc.c nwcclex.c
	./$(NWCC) pl.n
	if test -x /usr/bin/indent ;  then \
		indent pl.c ; \
	fi
	rm -f pl.c~

pllex.c : pllex.n
	rm -f nwcc
	$(CC) -DVERSION=$(VERSION)  -o nwcc nwcc.c nwcclex.c
	./$(NWCC) pllex.n
	if test -x /usr/bin/indent ;  then \
		indent pllex.c ; \
	fi
	rm -f pllex.c~

