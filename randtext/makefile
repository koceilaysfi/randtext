MALLOCCP = 0

hashtable_dir = ../hashtable/
holdall_dir = ../holdall/
ring_dir = ../ring/
vec_dir = ../vec/
coded_str_dir = ../coded_str/
options_dir = ../options/
malloccp_dir = ../malloccp/

CC = gcc

CFLAGS = -std=c2x \
  -Wall -Wconversion -Werror -Wextra -Wpedantic -Wwrite-strings \
  -O2 -g -DHOLDALL_PUT_TAIL -DMALLOCCP=$(MALLOCCP) \
  -I$(hashtable_dir) -I$(holdall_dir) \
  -I$(ring_dir) -I$(vec_dir) -I$(coded_str_dir) -I$(options_dir) \
  -I$(malloccp_dir)

vpath %.c $(hashtable_dir) $(holdall_dir) $(ring_dir) $(vec_dir) \
  $(coded_str_dir) $(options_dir) $(malloccp_dir)

vpath %.h $(hashtable_dir) $(holdall_dir) $(ring_dir) $(vec_dir) \
  $(coded_str_dir) $(options_dir) $(malloccp_dir)

objects = main.o hashtable.o holdall.o ring.o vec.o coded_str.o options.o \
	malloccp.o

executable = randtext
makefile_indicator = .\#makefile\#

.PHONY: all clean

all: $(executable)

clean:
	$(RM) $(objects) $(executable)
	@$(RM) $(makefile_indicator)

$(executable): $(objects)
	$(CC) $(objects) -o $(executable)

main.o: main.c hashtable.h hashtable_ip.h holdall.h holdall_ip.h \
  ring.h ring_ip.h vec.h vec_ip.h coded_str.h coded_str_ip.h options.h \
  malloccp.h

hashtable.o: hashtable.c hashtable.h hashtable_ip.h
holdall.o: holdall.c holdall.h holdall_ip.h
ring.o: ring.c ring.h ring_ip.h
vec.o: vec.c vec.h vec_ip.h
coded_str.o: coded_str.c coded_str.h coded_str_ip.h
options.o: options.c options.h
malloccp.o: malloccp.c malloccp.h

include $(makefile_indicator)

$(makefile_indicator): makefile
	@touch $@
	@$(RM) $(objects) $(executable)
