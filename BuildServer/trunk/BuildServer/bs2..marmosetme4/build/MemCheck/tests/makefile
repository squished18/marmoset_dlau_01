
.PHONY: test clean

MC_DIR = $(CURDIR)/..
INCDIR = $(MC_DIR)/inc
LIBDIR = $(MC_DIR)

CFLAGS = -O2 -std=c++11

test:
	./runall.pl

temp: temp.cpp
	$(CC) -I$(INCDIR) -L$(LIBDIR) $(CFLAGS) -o $@ $< -lMemCheck

clean:
	rm temp
