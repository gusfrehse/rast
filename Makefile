CFLAGS := -O1 -g
LDFLAGS :=
LDLIBS := -lX11 -lXext -lm
objs := rast.o obj.o

.PHONY: clean

rast : $(objs)

rast.o : obj.h
obj.o : obj.h

clean:
	rm -rf $(objs)
	rm rast
