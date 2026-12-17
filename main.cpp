#include "action_stack.h"
#include "equipment_list.h"
#include "equipment_table.h"
#include "equipment_tree.h"
#include "location_graph.h"
#include "reservation_queue.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

class FilmPlanner {
    EquipmentList equipment;
    EquipmentTable lookup;
    ReservationQueue reservations;
    ActionStack history;
    EquipmentTree categories{"Production Equipment"};
    LocationGraph locations;

    static void print(const Equipment& item) {
        std::cout << item.id << " | " << item.name << " | "
                  << item.category << " | " << item.location << "\n";
    }

    void seedData() {
        const std::vector<Equipment> starter = {
            {"CAM-001", "Canon DSLR Camera", "Camera", "Media Lab"},
            {"MIC-001", "Shotgun Microphone", "Audio", "Media Lab"},
            {"LGT-001", "LED Light Kit", "Lighting", "Studio A"},
            {"TRI-001", "Camera Tripod", "Support", "Equipment Room"},
            {"REC-001", "Portable Audio Recorder", "Audio", "Equipment Room"}
        };
        for (const auto& item : starter) { equipment.add(item); lookup.insert(item); }

        categories.addChild("Production Equipment", "Camera Gear");
        categories.addChild("Production Equipment", "Audio Gear");
        categories.addChild("Production Equipment", "Lighting Gear");
        categories.addChild("Camera Gear", "DSLR Cameras");
        categories.addChild("Audio Gear", "Microphones");

        locations.connect("Media Lab", "Studio A");
        locations.connect("Studio A", "Equipment Room");
        locations.connect("Studio A", "Outdoor Plaza");
        locations.connect("Equipment Room", "Editing Suite");
    }

    void showAll() const {
        std::cout << "\nEquipment sorted by name:\n";
        for (const auto& item : equipment.allSortedByName()) print(item);
    }

public:
    FilmPlanner() { seedData(); }

    bool addEquipment(const Equipment& item) {
        if (item.id.empty() || item.name.empty() || item.category.empty() || item.location.empty()) {
            std::cout << "Error: all equipment fields are required.\n"; return false;
        }
        if (lookup.contains(item.id)) {
            std::cout << "Error: equipment ID already exists.\n"; return false;
        }
        equipment.add(item); lookup.insert(item); history.push("Added " + item.id);
        std::cout << "Equipment added.\n"; return true;
    }

    void removeEquipment(const std::string& id) {
        if (!lookup.contains(id) || !equipment.remove(id)) { std::cout << "Error: equipment not found.\n"; return; }
        lookup.remove(id); history.push("Removed " + id); std::cout << "Equipment removed.\n";
    }

    void searchEquipment(const std::string& id) const { lookup.display(id); }

    void filterCategory(const std::string& category) const {
        const auto matches = equipment.byCategory(category);
        if (matches.empty()) { std::cout << "No equipment found in that category.\n"; return; }
        for (const auto& item : matches) print(item);
    }

    void reserve(const std::string& request) {
        if (request.empty()) { std::cout << "Error: reservation cannot be empty.\n"; return; }
        reservations.enqueue(request); history.push("Queued reservation: " + request);
        std::cout << "Reservation queued.\n";
    }

    void processNextReservation() {
        if (reservations.empty()) { std::cout << "No reservations waiting.\n"; return; }
        std::cout << "Processing: " << reservations.next() << "\n";
    }

    void undo() { std::cout << "Undo record: " << history.pop() << "\n"; }
    void showCategories() const { categories.display(); }
    void showRoute(const std::string& start, const std::string& destination) const { locations.displayRoute(start, destination); }

    void menu() {
        int choice = -1;
        while (choice != 0) {
            std::cout << "\nCampus Resource Navigator\n"
                      << "1. List equipment\n2. Add equipment\n3. Remove equipment\n"
                      << "4. Search by ID\n5. Filter by category\n6. Queue reservation\n"
                      << "7. Process next reservation\n8. Show categories\n9. Find shortest route\n"
                      << "10. Undo latest action\n0. Exit\nChoice: ";
            if (!(std::cin >> choice)) { std::cin.clear(); std::cin.ignore(10000, '\n'); std::cout << "Error: enter a number.\n"; continue; }
            std::string a, b;
            switch (choice) {
                case 1: showAll(); break;
                case 2: { Equipment item; std::cout << "ID: "; std::cin >> item.id; std::cout << "Name: "; std::cin >> item.name; std::cout << "Category: "; std::cin >> item.category; std::cout << "Location: "; std::cin >> item.location; addEquipment(item); break; }
                case 3: std::cout << "ID: "; std::cin >> a; removeEquipment(a); break;
                case 4: std::cout << "ID: "; std::cin >> a; searchEquipment(a); break;
                case 5: std::cout << "Category: "; std::cin >> a; filterCategory(a); break;
                case 6: std::cout << "Reservation: "; std::cin.ignore(); std::getline(std::cin, a); reserve(a); break;
                case 7: processNextReservation(); break;
                case 8: showCategories(); break;
                case 9: std::cout << "Start: "; std::cin >> a; std::cout << "Destination: "; std::cin >> b; showRoute(a, b); break;
                case 10: undo(); break;
                case 0: break;
                default: std::cout << "Error: invalid menu choice.\n";
            }
        }
    }

    void runTests() {
        assert(lookup.contains("CAM-001"));
        assert(!lookup.contains("BAD-999"));
        assert(equipment.contains("MIC-001"));
        assert(!equipment.byCategory("Missing").size());
        assert(equipment.allSortedByName().front().name == "Camera Tripod");
        assert(categories.contains("DSLR Cameras"));
        reservations.enqueue("First"); reservations.enqueue("Second");
        assert(reservations.next() == "First");
        history.push("Test action"); assert(history.pop() == "Test action");
        assert(locations.hasConnection("Media Lab", "Studio A"));
        const auto path = locations.shortestPath("Media Lab", "Editing Suite");
        assert(path.size() == 4 && path.back() == "Editing Suite");
        assert(lookup.remove("CAM-001"));
        assert(!lookup.contains("CAM-001"));
        std::cout << "All 10 automated tests passed.\n";
    }
};

int main(int argc, char** argv) {
    FilmPlanner planner;
    if (argc > 1 && std::string(argv[1]) == "--test") { planner.runTests(); return 0; }
    if (argc > 1 && std::string(argv[1]) == "--demo") {
        planner.showRoute("Media Lab", "Editing Suite");
        planner.searchEquipment("CAM-001");
        planner.reserve("Andres - CAM-001");
        planner.processNextReservation();
        planner.showCategories();
        return 0;
    }
    planner.menu();
}
