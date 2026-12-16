CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
OBJS = Point2D.o Shape.o Circle.o Rectangle.o Square.o Drawing.o
TESTS = testPoint2D testCircle testRectangle testSquare testListArray testDrawing
all: $(addprefix bin/,$(TESTS))
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
bin/%: %.cpp $(OBJS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< $(OBJS) -o $@
clean:
	rm -f *.o
	rm -rf bin
.PHONY: all clean
