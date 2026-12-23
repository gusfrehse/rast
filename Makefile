CFLAGS := -O1 -g
LDFLAGS :=
LDLIBS := -lX11 -lXext
objs := rast.o

rast : $(objs)
