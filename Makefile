CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SOURCES = main.cpp equipment_list.cpp action_stack.cpp reservation_queue.cpp equipment_table.cpp equipment_tree.cpp location_graph.cpp

all: film_planner

film_planner: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o film_planner

run: film_planner
	./film_planner

clean:
	rm -f film_planner
