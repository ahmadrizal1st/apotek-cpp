CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = apotek_manager

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp

clean:
	rm -f $(TARGET) data_obat.txt

run: $(TARGET)
	./$(TARGET)

.PHONY: clean run