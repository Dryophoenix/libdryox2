CC					= clang
CFLAGS				= $(strip $(shell cat ./compile_flags.txt))

UNAMES				= $(shell uname -s)

ifeq ($(UNAMES),Linux)

LIBSUF				= so
RPATHFLAG			= -Wl,-rpath,'$$ORIGIN'

else ifeq ($(UNAMES),Darwin)

LIBSUF				= dylib
RPATHFLAG			= -Wl,-rpath,@loader_path

else 

$(error Your OS $(UNAMES) is not supported by this makefile.)

endif

SRCS				= $(notdir $(wildcard src/*.c))
SRCDIR				= src

OBJS				= $(patsubst %.c, %.o, $(SRCS))
OBJDIR				= build

TESTS				= $(notdir $(wildcard tests/*.c))
TESTDIR				= tests

TESTOBJS			= $(patsubst %.c, %.o, $(TESTS))
TESTBINS			= $(basename $(TESTS))
TESTOBJDIR			= tests/build

all 				: libdryox.$(LIBSUF)
	mkdir build
	mkdir tests/build

libdryox.$(LIBSUF)	: $(addprefix $(OBJDIR)/,$(OBJS))
	$(CC) -shared -o $@ $^

$(OBJDIR)/%.o 		: $(SRCDIR)/%.c 
	$(CC) $(CFLAGS) $(LDFLAGS) -c -o $@ $^

$(TESTOBJDIR)/%.o	: $(TESTDIR)/%.c
	$(CC) $(CFLAGS) $(LDFLAGS) -c -o $@ $^

$(TESTOBJDIR)/%	: $(TESTOBJDIR)/%.o libdryox.$(LIBSUF)
	$(CC) $(LDFLAGS) -o $@ $< -L. -ldryox $(RPATHFLAG)

.PHONY				: clean test

test				: $(addprefix $(TESTOBJDIR)/,$(TESTBINS))
	mkdir build 
	mkdir tests/build

clean				: 
	rm -rf tests/build/ build/ testing/

