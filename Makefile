# The compiler: g++ for C++ programs
CC = g++

# Compiler flags:
#  -std=c++11 : enable C++11 standard
#  -g         : include debugging information
#  -Wall      : enable most compiler warnings
CFLAGS = -std=c++11 -g -Wall

# The build target
TARGET = OptiFleetX

# Default rule to build the executable
assignment: $(TARGET)

$(TARGET): $(TARGET).cpp
	$(CC) $(CFLAGS) -o $(TARGET) $(TARGET).cpp

# Clean rule to remove compiled files
clean:
	rm -f $(TARGET)
