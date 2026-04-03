CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

TARGET = server
OBJS = main.o Student.o StudentManager.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp httplib.h StudentManager.h Student.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Student.o: Student.cpp Student.h
	$(CXX) $(CXXFLAGS) -c Student.cpp

StudentManager.o: StudentManager.cpp StudentManager.h Student.h nlohmann/json.hpp
	$(CXX) $(CXXFLAGS) -c StudentManager.cpp

clean:
	rm -f $(OBJS) $(TARGET)
