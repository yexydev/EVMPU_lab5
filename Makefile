CXX      = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra $(shell pkg-config --cflags opencv)
LDFLAGS  = $(shell pkg-config --libs opencv) -pthread
TARGET   = lab5
SRC      = lab5.cpp

CC       = gcc
CFLAGS   = -O2 -Wall -Wextra $(shell pkg-config --cflags opencv)
C_LIBS   = $(shell pkg-config --libs opencv) -lrt

.PHONY: all run c clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET) $(CXXFLAGS) $(LDFLAGS)

c: lab5.c
	$(CC) lab5.c -o $(TARGET) $(CFLAGS) $(C_LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
