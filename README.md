# Courier Delivery Scheduling System

A menu-driven C++ console project demonstrating a FIFO queue, a priority queue,
and a manually implemented singly linked list working together.

## Build and run

From the project directory:

```text
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o courier
.\courier
```

In Visual Studio, create a Console App, select C++11 or later, and use this
project's `main.cpp` as the source file. This README documents `main.cpp`.
`main2.cpp` is an older, incomplete prototype: it has separate queues and a
linked list that is not connected to the booking functions, and it does not
provide the tracking and history features described here. Use `main.cpp` to
build and run the complete system.

## Learn the design in phases

1. **Courier class and registration:** `Courier` keeps customer details,
   tracking ID, delivery type, priority, status, and history private. Its
   constructor sets the initial status to `Pending`.
2. **Normal queue:** `std::queue<std::string>` stores normal-courier tracking
   IDs. `front()` is the oldest booking, so normal deliveries are FIFO.
3. **Express priority queue:** `std::priority_queue` stores express tracking
   IDs with priority and booking order. High outranks Medium, which outranks
   Low; equal priorities are served in booking order.
4. **Manual linked list:** `CourierSystem::CourierNode` links every full
   `Courier` record. The system owns and deletes these nodes; it does not use
   `std::list`.
5. **Integration:** each booking is saved once in the linked list and its
   tracking ID is added to exactly one scheduling container. The containers
   hold IDs rather than duplicate courier records.
6. **Tracking and history:** tracking/search read records from the linked
   list. A status change is appended to that courier's history.
7. **Testing:** compile with warnings enabled, then test empty input, invalid
   menu choices, each priority level, FIFO ordering, status changes, and
   searching for unknown IDs.

### How the parts interact

```text
Booking
  +--> Courier record --> manual singly linked list
  +--> normal tracking ID --> FIFO queue
  `--> express ID + priority + booking order --> priority queue

Schedule next: express queue first (highest priority), otherwise normal queue
              -> find its record -> Pending becomes In Transit
Mark delivered: In Transit -> Delivered, with a history entry
```

Tracking IDs are generated as `CR000001`, `CR000002`, and so on for a single
program run. The data is held in memory and is not saved after exit.

## Important C++ syntax and design choices

- `enum class` gives priorities and statuses a fixed set of named values.
- A member-initializer list (`: field(value)`) initializes a `Courier` when it
  is constructed.
- `const std::string&` getters avoid copying text and prevent callers from
  modifying private fields through the getter.
- `CourierNode* next` is a pointer to the next node. `head_` and `tail_` make
  traversal and append-at-end possible; `tail_` makes adding a record O(1).
- The priority-queue comparator returns `true` when its left item should appear
  *after* its right item. Thus smaller numeric priorities have lower
  precedence, and for ties a later booking has lower precedence.
- `CourierSystem` disables copying because copying raw owning node pointers
  would lead to double deletion. Its destructor frees every allocated node.
- `std::getline` is used for all input so names and addresses may contain
  spaces. Menu input is parsed and range-checked before use.

## Status rules

The allowed flow is `Pending -> In Transit -> Delivered`.

- Scheduling chooses the next pending courier and changes it to `In Transit`.
- Option 7 marks an in-transit courier as `Delivered`.
- A pending courier must be scheduled before it can be marked delivered.
- Delivered records are terminal and appear in completed delivery history.
- If an already-scheduled record is changed outside normal scheduling, its
  old queue entry is ignored when scheduling or displaying pending work.

## Sample session

The following is a shortened example. Prompts are followed by example input:

```text
===== Courier Delivery Scheduling System =====
1. Add normal courier
2. Add express/priority courier
3. Schedule next delivery
...
Enter your choice: 2
Customer name: Asha
Phone number: 5550101
Pickup address: 14 Lake Road
Delivery address: 9 Hill Street
Priority levels: 1. Low  2. Medium  3. High
Select priority: 3
Courier booked successfully. Tracking ID: CR000001

Enter your choice: 1
Customer name: Bala
Phone number: 5550102
Pickup address: 2 Park Lane
Delivery address: 7 River Road
Courier booked successfully. Tracking ID: CR000002

Enter your choice: 3
Scheduled for delivery:
Tracking ID: CR000001 | Express (High) | Customer: Asha | Status: In Transit

Enter your choice: 7
Enter tracking ID: CR000001
Status updated to Delivered for CR000001.

Enter your choice: 8
--- Completed Delivery History ---
Tracking ID: CR000001
Customer: Asha
...
Status: Delivered
History:
  1. Courier booked; status: Pending
  2. Status changed to In Transit
  3. Status changed to Delivered
```

## Data structures and complexity

Let **n** be the number of registered couriers, **e** the number of pending
express deliveries, and **q** the number of pending normal deliveries.

| Operation | Time | Extra space | Reason |
|---|---:|---:|---|
| Append a courier record | O(1) | O(1) | Linked list keeps a tail pointer |
| Add normal booking | O(1) | O(1) | Linked-list append and queue push |
| Add express booking | O(log e) | O(1) | Priority-queue insertion |
| Find/track by tracking ID | O(n) | O(1) | Linear linked-list scan |
| Search by ID/name | O(n) | O(1) | Checks each linked-list record |
| Display all/completed records | O(n) | O(1) | Traverses the linked list |
| Schedule express delivery | O(log e + n) | O(1) | Priority pop plus record lookup |
| Schedule normal delivery | O(n) | O(1) | Queue pop plus record lookup |
| Display pending deliveries | O(n² + e log e + q) | O(e + q) | Copies scheduling containers and scans the list for IDs |

The `O(n)` lookup during scheduling is intentional for a beginner-friendly
linked-list project. A hash map from tracking ID to node could improve lookup
to average O(1), but would add another data structure beyond the project's
required scope.

### Space complexity

The records and their histories use O(n + h) space, where **h** is the total
number of recorded status changes. The scheduling containers hold at most one
entry for each booking not yet removed from its queue, so they use O(n) space
in the worst case. The linked list itself uses O(n) nodes.

## Small exercises

Try these after understanding the current version:

1. Add a fourth priority level and decide how the comparator should order it.
2. Add a `Cancelled` status and ensure cancelled queue entries are skipped.
3. Add a timestamp string to each history entry.
4. Change tracking IDs to include a date prefix while keeping them unique
   within one run.
5. Add a test case where two express couriers have the same priority and
   confirm that the earlier booking is scheduled first.

## Viva questions and answers

1. **Why use a queue for normal deliveries?**  
   It naturally implements FIFO: the earliest booked normal parcel is served
   first.
2. **Why use a priority queue for express deliveries?**  
   It returns the highest-priority express courier without sorting all
   express records on every scheduling request.
3. **How is a high priority represented?**  
   The enum values are Low = 1, Medium = 2, and High = 3. The custom comparator
   makes the larger value appear first.
4. **How are equal-priority express bookings ordered?**  
   Each receives a monotonically increasing booking-order number; the lower,
   earlier number is scheduled first.
5. **Why is the linked list implemented manually?**  
   Each node explicitly contains one `Courier` and a pointer to the next node,
   demonstrating node allocation, traversal, and deletion.
6. **Why do the scheduling containers hold IDs instead of Courier objects?**  
   The linked list is the single source of truth for customer data and status,
   avoiding separate copies that could become inconsistent.
7. **What does the destructor do?**  
   It walks through the manually allocated nodes and deletes each one to
   release memory.
8. **What is the time complexity of tracking by ID?**  
   O(n), because a singly linked list has to be scanned from its head.
9. **What happens when there are no pending deliveries?**  
   Scheduling checks for an available entry and prints a message rather than
   accessing an empty queue.
10. **Does this project preserve records after the program exits?**  
    No. Records are stored in memory; file/database persistence can be added
    as a separate extension.
