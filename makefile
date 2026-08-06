CC			= clang
CFLAGS			= $(strip $(file < ./compile_flags.txt))

SRCS			=
SRCDIR			= src

OBJS			= $(patsubst %.c, %.o, $(SRCS))
OBJDIR			= obj

all 			: $(OBJS)



