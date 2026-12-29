CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Ilib -Isrc
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system
TARGET = Run
TARGET2 = Tester

.PHONY: all run run2 clean

all: $(TARGET) $(TARGET2)

$(TARGET): src/Run.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

$(TARGET2): src/Tester.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)
test: $(TARGET2)
	./$(TARGET2)


clean:
	rm -f $(TARGET) $(TARGET2)
