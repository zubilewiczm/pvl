PREFIX=.
BINDIR=$(PREFIX)/bin/
SRCDIR=$(PREFIX)/src/
OBJDIR=$(PREFIX)/obj/

BINNAME=pvl

SRC=Main.cpp \

CXX=g++
CXXFLAGS=-std=c++14 -Wall -Wextra -Werror -Wfloat-equal
LDFLAGS=
DBGFLAGS=-O2 -flto

INCLUDE=
LIB=

OBJ = $(patsubst %.cpp,%.o,$(SRC))

debug: DBGFLAGS:=-O0 -g
debug: all

release: all

all: $(BINDIR)$(BINNAME)

$(BINDIR)$(BINNAME) : $(OBJDIR)$(OBJ) | $(BINDIR)
	$(CXX) -o $@ $(CXXFLAGS) $(DBGFLAGS) $(LDFLAGS) $(INCLUDE) $(LIB) $^

$(OBJDIR)$(OBJ) : $(OBJDIR)%.o : $(SRCDIR)%.cpp | $(OBJDIR)
	$(CXX) -c -o $@ $(CXXFLAGS) $(DBGFLAGS) -MP -MMD $(LDFLAGS) $(INCLUDE) $(LIB) $<

$(BINDIR):
	mkdir -p $(BINDIR)
$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rdf $(BINDIR)
	rm -rdf $(OBJDIR)

.phony: all release debug clean

-include $(OBJDIR)$(patsubst %.cpp,%.d,$(SRC))
