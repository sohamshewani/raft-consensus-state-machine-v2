# Makefile for raft-consensus-state-machine in C++

CXX = g++
CPPFLAGS = -std=c++14 -Wall -Wextra -pedantic
LDFLAGS = 
SRCS = src/raft.h src/core.cpp src/leader_election.cpp src/log_compaction.cpp test/test_raft.cpp 
OBJS = $(SRCS:.cpp=.o)
TARGET = raft-consensus-state-machine

all: $(TARGET)

$(TARGET): $(OBJS) 
	$(CXX) -o $@ $^ $(LDFLAGS)

test: test_raft.cpp
	make -C tests/ 

%.o: %.cpp src/*.h
	$(CXX) -c -o $@ $< $(CPPFLAGS)

.PHONY: clean

clean:
	rm -f $(OBJS) $(TARGET)