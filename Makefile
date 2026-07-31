CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2
SRC = $(wildcard src/*.cpp)
TARGET = blood_donation_system

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run
