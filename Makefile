CFLAGS := -O1 -g
LDFLAGS :=
LDLIBS := -lX11 -lXext -lm
objs := rast.o

rast : $(objs)
