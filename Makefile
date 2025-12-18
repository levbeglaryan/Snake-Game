SRCS         = main.cpp lib.cpp
TARGET       = main.exe
CXX          = g++

SFML_LIBS    = -lsfml-graphics -lsfml-window -lsfml-system

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(SRCS) -o $(TARGET) $(SFML_LIBS)
	./$(TARGET)
	rm -f $(TARGET)
