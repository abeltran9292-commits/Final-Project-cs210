# Student Film Production Equipment and Location Planner

## Problem statement

Student film crews often share cameras, microphones, lights, and other production equipment. They also need to reserve equipment, organize gear, and plan travel between filming locations. This project is a command-line scaffold for managing those tasks.

The intended users are student filmmakers, film clubs, and media-lab staff.

## Current checkpoint

This repository is intentionally a scaffold, not the finished application. It demonstrates one working path: a camera is added to the linked list and hash table, a reservation is placed in the queue, an action is recorded on the stack, equipment categories are added to the tree, and two filming locations are connected in the graph.

## Data structures and meaningful roles

- **Linked list (`EquipmentList`):** stores the available production equipment.
- **Stack (`ActionStack`):** records recent checkout or reservation actions for future undo support.
- **Queue (`ReservationQueue`):** processes equipment reservation requests first-in-first-out.
- **Hash table (`EquipmentTable`):** quickly finds equipment using an ID such as `CAM-001`.
- **Tree (`EquipmentTree`):** organizes equipment into categories such as Production Equipment -> Camera Gear -> DSLR Cameras.
- **Graph (`LocationGraph`):** represents connections between filming locations and will support route planning.

## Build and run

Requires a C++17 compiler and `make`.

```bash
make
make run
```

Or compile directly:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp equipment_list.cpp action_stack.cpp reservation_queue.cpp equipment_table.cpp equipment_tree.cpp location_graph.cpp -o film_planner
./film_planner
```

## Expected output

```text
Student Film Production Equipment and Location Planner

Equipment lookup:
CAM-001 | Canon DSLR Camera | Camera | Media Lab
Next reservation: Andres - CAM-001
Undo record: Added CAM-001

Equipment categories:
- Production Equipment
  - Camera Gear
    - DSLR Cameras
  - Audio Gear

Location route:
Media Lab -> Studio A

Scaffold test passed.
```

## Complexity

- Linked-list insertion: O(1)
- Stack push and pop: O(1) amortized
- Queue enqueue and dequeue: O(1)
- Hash-table lookup: O(1) average-case and O(n) worst-case
- Tree insertion: O(h), where h is the tree height
- Graph connection: O(1) average-case with the adjacency map

## Completed work

- Created a compiling C++17 scaffold.
- Added `main.cpp` and separate headers/source files for each major component.
- Used all six required data structures in one end-to-end demonstration.
- Added build instructions, expected output, and assertions.

## Remaining work

- Add an interactive menu.
- Implement equipment removal and availability filtering.
- Connect stack records to real reversible commands.
- Add reservation cancellation and priority requests.
- Implement BFS shortest-path search for filming locations.
- Add file save/load and more automated tests.

## Sources and collaboration

The design is based on course material about lists, stacks, queues, hash tables, trees, and graphs. No outside code was used.
