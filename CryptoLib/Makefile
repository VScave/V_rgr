CXX = g++
CXXFLAGS = -fPIC -O2 -std=c++11 -Wall -Wextra
LDFLAGS = -shared
SOURCES = gronsfeld.cpp simple_transposition.cpp polybius_square.cpp dll_interface.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = libCryptoLib.so

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: clean