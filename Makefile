CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = server
SRC = src/main.cpp src/server.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)