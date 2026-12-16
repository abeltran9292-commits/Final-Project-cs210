#include "action_stack.h"
#include "equipment_list.h"
#include "equipment_table.h"
#include "equipment_tree.h"
#include "location_graph.h"
#include "reservation_queue.h"
#include <cassert>
#include <iostream>

int main() {
    EquipmentList equipment;
    EquipmentTable lookup;
    ReservationQueue reservations;
    ActionStack history;
    EquipmentTree categories("Production Equipment");
    LocationGraph locations;

    Equipment camera{"CAM-001", "Canon DSLR Camera", "Camera", "Media Lab"};
    equipment.add(camera);
    lookup.insert(camera);
    reservations.enqueue("Andres - CAM-001");
    history.push("Added CAM-001");

    categories.addChild("Production Equipment", "Camera Gear");
    categories.addChild("Production Equipment", "Audio Gear");
    categories.addChild("Camera Gear", "DSLR Cameras");

    locations.connect("Media Lab", "Studio A");
    locations.connect("Studio A", "Outdoor Plaza");

    std::cout << "Student Film Production Equipment and Location Planner\n\n";
    std::cout << "Equipment lookup:\n";
    lookup.display("CAM-001");
    std::cout << "Next reservation: " << reservations.next() << "\n";
    std::cout << "Undo record: " << history.pop() << "\n\n";

    std::cout << "Equipment categories:\n";
    categories.display();

    std::cout << "\nLocation route:\n";
    locations.displayRoute("Media Lab", "Studio A");

    assert(lookup.contains("CAM-001"));
    assert(equipment.contains("CAM-001"));
    assert(locations.hasConnection("Media Lab", "Studio A"));
    std::cout << "\nScaffold test passed.\n";
    return 0;
}
