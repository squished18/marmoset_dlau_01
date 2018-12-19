# makefile
#
# (c) 2018 Julian Parkin

ARFLAGS  = rcs
CXXFLAGS = -O2 -std=c++11 -Iinc

# main static lib
libMemCheck.a: obj/MemCheck.o obj/MemCheck_HashTable.o
	$(AR) $(ARFLAGS) $@ $^

obj/%.o: src/%.cpp inc/* | obj
	$(CXX) $(CXXFLAGS) -c -o $@ $<

obj:
	mkdir -p $@

# utility rules
.PHONY: test clean

export MCDIR = $(CURDIR)

test: libMemCheck.a
	cd tests && $(MAKE)

clean:
	$(RM) -r obj
	$(RM)  MemCheck.a
