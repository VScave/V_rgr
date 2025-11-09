CXX = g++
CXXFLAGS = -O2 -std=c++11 -Wall -Wextra
LIBS = -L../CryptoLib -lCryptoLib
TARGET = crypto_client
SOURCES = main.cpp

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LIBS) -Wl,-rpath,'$$ORIGIN/../CryptoLib'

clean:
	rm -f $(TARGET)

.PHONY: clean