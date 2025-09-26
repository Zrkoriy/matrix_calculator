CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC = src
TARGET_TEST = test_app
TARGET_APP = matrix_app
SRCS = $(SRC)/matrix.cpp

.PHONY: all clean test doc docker

all: $(TARGET_APP) $(TARGET_TEST)

$(TARGET_APP): $(SRCS) $(SRC)/main.cpp $(SRC)/matrix.h
	$(CXX) $(CXXFLAGS) -o $(TARGET_APP) $(SRCS) $(SRC)/main.cpp

$(TARGET_TEST): $(SRCS) $(SRC)/test.cpp $(SRC)/matrix.h
	$(CXX) $(CXXFLAGS) -o $(TARGET_TEST) $(SRCS) $(SRC)/test.cpp

test: $(TARGET_TEST)
	./$(TARGET_TEST)

doc:
	doxygen Doxyfile

clean:
	rm -f $(TARGET_TEST) $(TARGET_APP)
