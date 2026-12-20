CC = gcc
CXX = g++

CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=gnu++11 -Wall -Wextra -Iinclude \
           -Igoogletest/googletest/include \
           -Igoogletest/googletest \
           -Dfdopen=_fdopen

GTEST_SRC = googletest/googletest/src/gtest-all.cc \
            googletest/googletest/src/gtest_main.cc

LIB_SRC = src/patient.c src/priority.c src/treatment.c src/file_handler.c
LIB_OBJ = build/patient.o build/priority.o build/treatment.o build/file_handler.o

.PHONY: all run test clean
all: emergency

emergency: src/main.c $(LIB_SRC)
	$(CC) $(CFLAGS) src/main.c $(LIB_SRC) -o emergency

run: emergency
	./emergency

build:
	cmd /c "if not exist build mkdir build"

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

test: build $(LIB_OBJ) tests/test_patient.cpp $(GTEST_SRC)
	$(CXX) $(CXXFLAGS) tests/test_patient.cpp $(LIB_OBJ) $(GTEST_SRC) -o test_emergency
	.\test_emergency.exe
clean:
	-cmd /c "if exist emergency del /f /q emergency"
	-cmd /c "if exist test_emergency.exe del /f /q test_emergency.exe"
	-cmd /c "if exist test_emergency del /f /q test_emergency"
	-cmd /c "if exist build rmdir /s /q build"
