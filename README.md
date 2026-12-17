# Student Film Production Equipment and Location Planner

## Project overview

Student film crews often share cameras, microphones, lights, and other production equipment. They also need to reserve equipment, organize gear, and plan travel between filming locations. This C++17 application helps a small film crew search equipment, sort and filter the inventory, manage reservations, view equipment categories, undo recent actions, and find shortest routes between locations.

The intended users are student filmmakers, film clubs, and media-lab staff.

## Build and run

Requires a C++17 compiler and `make`.

```bash
make
```

Run the interactive application:

```bash
make run
```

Run the automated tests:

```bash
./film_planner --test
```

Run a demonstration of the main features:

```bash
./film_planner --demo
```

Compile directly if `make` is unavailable:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp equipment_list.cpp action_stack.cpp reservation_queue.cpp equipment_table.cpp equipment_tree.cpp location_graph.cpp -o film_planner
./film_planner --demo
```

## Interactive features

The menu supports:

1. List equipment sorted by name
2. Add equipment with validation
3. Remove equipment by ID
4. Search equipment by ID
5. Filter equipment by category
6. Queue a reservation request
7. Process the next reservation
8. Display the equipment category tree
9. Find a shortest route between filming locations
10. View the latest action from the undo stack
0. Exit

## Data structures and meaningful roles

- **Linked list (`EquipmentList`):** stores the equipment inventory. It supports insertion, removal, category filtering, and an insertion sort by equipment name.
- **Stack (`ActionStack`):** records recent additions, removals, and reservations so the latest action can be reviewed or undone in last-in-first-out order.
- **Queue (`ReservationQueue`):** processes equipment reservation requests in first-in-first-out order.
- **Hash table (`EquipmentTable`):** uses equipment IDs such as `CAM-001` for average O(1) lookup, insertion, and removal.
- **Tree (`EquipmentTree`):** organizes equipment into a hierarchy such as Production Equipment -> Camera Gear -> DSLR Cameras.
- **Graph (`LocationGraph`):** stores undirected connections between filming locations and uses breadth-first search to find the shortest route.

## Algorithms

- Insertion sort orders the linked-list results by equipment name.
- Breadth-first search finds the shortest path through the location graph.
- Hash-table lookup searches equipment by unique ID.
- Recursive tree search locates category nodes.

## Sample output

```text
All 10 automated tests passed.
Media Lab -> Studio A -> Equipment Room -> Editing Suite
CAM-001 | Canon DSLR Camera | Camera | Media Lab
Reservation queued.
Processing: Andres - CAM-001
- Production Equipment
  - Camera Gear
    - DSLR Cameras
  - Audio Gear
    - Microphones
  - Lighting Gear
```

## Testing and error handling

The `--test` mode runs 10 automated assertions covering:

- Existing and missing equipment IDs
- Linked-list membership
- Category filtering
- Sorting results
- Tree category lookup
- FIFO reservation order
- LIFO action order
- Direct graph connections
- BFS shortest-path results
- Hash-table removal

The interactive application reports errors for empty fields, duplicate IDs, missing equipment, invalid menu choices, and missing routes.

## Complexity analysis

- Linked-list insertion: O(1)
- Linked-list removal/search: O(n)
- Insertion sort of inventory results: O(n²) worst case
- Stack push/pop: O(1) amortized
- Queue enqueue/dequeue: O(1)
- Hash-table lookup/insert/remove: O(1) average, O(n) worst case
- Tree category search/insertion: O(h), where h is tree height
- BFS shortest route: O(V + E), where V is the number of locations and E is the number of connections

## Completed implementation

- Completed the interactive C++17 application.
- Implemented all six required data structures.
- Added searching by equipment ID.
- Added insertion sorting by equipment name.
- Added category filtering.
- Added reservation queue processing.
- Added action history using a stack.
- Added BFS shortest-path route finding.
- Added input validation and error messages.
- Added 10 automated tests and a demonstration mode.

## Limitations and future improvements

- The inventory is currently stored in memory and resets when the program exits.
- The undo stack records actions but does not yet reverse every data change automatically.
- The application uses a small built-in inventory.
- Future versions could add file saving, user accounts, calendar dates, equipment availability conflicts, and a graphical interface.

## Sources and collaboration

The project uses course material about linked lists, stacks, queues, hash tables, trees, graphs, searching, sorting, and breadth-first search. No outside source code was used.
