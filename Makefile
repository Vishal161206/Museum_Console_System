# Makefile for Museum Management System
CXX = g++
CXXFLAGS = -std=c++11 -Iinclude

SRCS = src/InputValidator.cpp \
       src/UserSystem.cpp \
       src/MuseumSystem.cpp \
       src/TicketSystem.cpp \
       src/FeedbackSystem.cpp \
       src/main.cpp

TARGET = MuseumSystem.exe

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	del /q $(TARGET) 2>nul
