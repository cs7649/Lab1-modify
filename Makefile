CXX = g++
CXXFLAGS = -Wall -ggdb3 -std=c++14
# Link libraries should come AFTER objects to satisfy symbol resolution
LIBS = -lcurl -lsqlite3 -ljsoncpp

TARGET = MarketDataLab
SOURCES = MarketDataLab.cpp Database.cpp MarketData.cpp Util.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS)