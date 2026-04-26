// Part 1/4 - Headers, structs, validation, SLL (inserts) and basic array insertion/show

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// Console Helpers (colors + center)
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void printCentered(string text, int width) {
    int len = (int)text.length();
    int pos = (width - len) / 2;
    if (pos < 0) pos = 0;
    for (int i = 0; i < pos; i++) cout << " ";
    cout << text << endl;
}

// Global Constants and Array Data
const int MAXN = 100;
int consoleWidth = 80; // console width for printCentered

// Employee struct
struct Employee {
    int empNo;
    string name;
    double salary;
};

// ---------- Validation helpers ----------
bool isValidEmpNo(int n) {
    // exactly 2 digits -> 10..99
    return (n >= 10 && n <= 99);
}

bool isValidName(const string &s) {
    if (s.size() == 0) return false;
    for (char c : s) {
        if (!(isalpha(static_cast<unsigned char>(c)) || c == ' '))
            return false;
    }
    return true;
}

// Read a valid EmpNo from stdin (keeps prompting until valid)
int getValidEmpNo() {
    int n;
    while (true) {
        if (!(cin >> n)) {
            // non-numeric input — flush and prompt again
            cin.clear();
            string junk;
            getline(cin, junk);
            cout << "Invalid Employee Number! Enter 2 digits only!\nEnter Employee No: ";
            continue;
        }
        if (isValidEmpNo(n)) {
            // clear rest of line
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        cout << "Invalid Employee Number! Enter 2 digits only!\nEnter Employee No: ";
    }
}

// Read a valid Name from stdin (allows spaces, alphabets only)
// This version ensures we skip any leftover empty lines and rejects invalid strings.
string getValidName() {
    string s;
    while (true) {
        // read a non-empty line
        do {
            if (!std::getline(cin, s)) s = ""; // if stream bad, produce empty and retry
        } while (s.size() == 0);

        if (isValidName(s)) return s;

        cout << "Invalid Name! Alphabets only!\nEnter Employee Name: ";
    }
}

// ARRAY storage
Employee employees[MAXN];
int arrSize = 0; // number of employees currently in array

// ***SINGLY LINKED LIST (Insertion only)***
struct SNode {
    Employee data;
    SNode* next;
};
SNode* head = NULL;

// Algorithm printers for singly insert (kept exactly as original)
void algoInsertBegin() {
    setColor(9);
    cout << "\nAlgorithm for Insertion at Beginning (Singly Linked List):\n";
    cout << "1. Start.\n";
    cout << "2. Create a new node\n";
    cout << "3. Enter the data that you want to store in the new node.\n";
    cout << "4. Make the new node point to the first node of the linked list\n";
    cout << "5. Change the head pointer so that it now points to the new node.\n";
    cout << "6. The new node is now the first node in the list.\n";
    cout << "7. Stop\n";
    setColor(7);
}
void algoInsertEnd() {
    setColor(11);
    cout << "Algorithm for Insertion at End (Singly Linked List):\n";
    cout << "1. Start\n";
    cout << "2. Create a new node\n";
    cout << "3. Enter the data you want to store in the new node.\n";
    cout << "4. Set the next pointer of the new node to NULL (because it will be the last node)\n";
    cout << "5. If the linked list is empty, make the head pointer point to the new node.\n";
    cout << "6. Otherwise, go to the last node of the list by moving from one node to the next until you reach a node whose next is NULL.\n";
    cout << "7. Make that last node point to the new node.\n";
    cout << "8. The new node is now added at the end of the list.\n";
    cout << "9. Stop\n";
    setColor(7);
}
void algoInsertSpecific() {
    setColor(14);
    cout << "Algorithm for Insertion at Specific Position (Singly Linked List):\n";
    cout << "1. Start\n";
    cout << "2. Create a new node.\n";
    cout << "3. Enter the data you want to store in the new node.\n";
    cout << "4. Enter the position number where you want to insert the new node.\n";
    cout << "5. If the position is 1, insert the new node at the start (same as the first algorithm)\n";
    cout << "6. Otherwise, move through the list until you reach the node just before the desired position.\n";
    cout << "7. Make the new node point to the next node of the current node.\n";
    cout << "8. Change the next pointer of the current node so that it points to the new node.\n";
    cout << "9. The new node is now inserted at the desired position.\n";
    cout << "10. Stop\n";
    setColor(7);
}

// ----------------- SINGLY LINKED LIST INSERT FUNCTIONS (updated run-screen messages) -----------------

void insertAtBeginning() {
    cout << "\n[ Singly Linked List Mode ]\n";
    cout << "This list is NOT circular. Last node points to NULL.\n\n";

    algoInsertBegin();

    SNode* newNode = new SNode;

    cout << "Enter Employee No: ";
    newNode->data.empNo = getValidEmpNo();

    cout << "Enter Employee Name: ";
    // ensure newline cleared before getline inside getValidName if needed
    newNode->data.name = getValidName();

    cout << "Enter Salary: ";
    cin >> newNode->data.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nCreating new node for: " << newNode->data.name << endl;

    if (head == NULL)
        cout << "List is empty. New node will become HEAD.\n";
    else
        cout << "Current head is: " << head->data.name << endl;

    newNode->next = head;
    head = newNode;

    cout << "\nNode inserted at BEGINNING of linear list.\n";
    cout << "New HEAD: " << head->data.name << endl;

    getch();
}

void insertAtEnd() {
    cout << "\n[ Singly Linked List Mode ]\n";
    cout << "Traversing until next == NULL (linear end of list).\n";
    cout << "New node will be placed after the last node.\n\n";

    algoInsertEnd();

    SNode* newNode = new SNode;

    cout << "Enter Employee No: ";
    newNode->data.empNo = getValidEmpNo();

    cout << "Enter Employee Name: ";
    newNode->data.name = getValidName();

    cout << "Enter Salary: ";
    cin >> newNode->data.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    newNode->next = NULL;

    if (head == NULL) {
        cout << "List empty. New node becomes HEAD.\n";
        head = newNode;
    } 
    else {
        SNode* temp = head;

        cout << "\nStarting traversal...\n";
        while (temp->next != NULL) {
            cout << "Visiting Node (Linear): " << temp->data.name << endl;
            temp = temp->next;
        }

        cout << "Last node found: " << temp->data.name << endl;
        temp->next = newNode;
    }

    cout << "\nNode inserted at END of linear linked list.\n";
    getch();
}

void insertAtPosition() {
    cout << "\n[ Singly Linked List Mode ]\n";
    cout << "Traversing linearly until (position - 1).\n";
    cout << "Then redirecting pointers to insert node.\n\n";

    algoInsertSpecific();

    int pos;
    cout << "Enter position (1-based): ";
    cin >> pos;
    if(cin.fail()){ cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

    if (pos <= 0) {
        cout << "Invalid position!\n";
        getch();
        return;
    }

    SNode* newNode = new SNode;

    cout << "Enter Employee No: ";
    newNode->data.empNo = getValidEmpNo();

    cout << "Enter Employee Name: ";
    newNode->data.name = getValidName();

    cout << "Enter Salary: ";
    cin >> newNode->data.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    newNode->next = NULL;

    if (pos == 1) {
        cout << "\nPosition is 1 → inserting at beginning.\n";
        newNode->next = head;
        head = newNode;
        cout << "New HEAD: " << head->data.name << endl;
        getch();
        return;
    }

    SNode* temp = head;
    cout << "\nStarting traversal...\n";

    for (int i = 1; i < pos - 1; i++) {
        if (temp == NULL) {
            cout << "Position out of range!\n";
            getch();
            return;
        }

        cout << "Visiting Node (Linear): " << temp->data.name << endl;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Position out of range!\n";
        getch();
        return;
    }

    cout << "\nReached node at position " << pos - 1 
         << ": " << temp->data.name << endl;

    newNode->next = temp->next;
    temp->next = newNode;

    cout << "\nNode inserted at POSITION " << pos << " in Singly Linked List.\n";
    getch();
}

// Non-interactive helper: insert Employee at end (used for initial copy into SLL)
void insertEndAuto(const Employee &e) {
    SNode* newNode = new SNode;
    newNode->data = e;
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
    } else {
        SNode* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
}

// Display singly list visually as chain: name -> name -> NULL
void displaySingly() {
    system("cls");
    cout << "--- Singly Linked List (Linear) ---\n\n";
    if (head == NULL) {
        cout << "List is empty!\n";
        getch();
        return;
    }
    SNode* temp = head;
    while (temp != NULL) {
        cout << temp->data.name;
        if (temp->next != NULL) cout << " -> ";
        temp = temp->next;
    }
    cout << " -> NULL\n";
    getch();
}

//***ARRAY OPERATIONS (basic show + insertion functions)***
void arrayShow() {
    system("cls");
    cout << "--- Employee Array ---\n";
    if (arrSize == 0) cout << "(empty)\n";
    for (int i = 0; i < arrSize; i++){
        cout << i+1 << ". EmpNo: " << employees[i].empNo << " | Name: " << employees[i].name << " | Salary: " << employees[i].salary << endl;
    }
    cout << "Press any key to continue...";
    getch();
}

void arrayInsertBegin() {
    setColor(9);
    cout << "Algorithm for Insertion at Beginning (Array)\n";
    cout <<"Step 1: Start\n";
    cout <<"Step 2: Define array[],element\n";
    cout <<"Step 3: Input employee list.\n";
    cout <<"Step 4: Input new employee.\n";
    cout <<"Step 5: Display Original List of Employee using loop\n";
    cout <<"Step 6: Starting from last element Shift all elements right.(arr[i+1]=arr[i])\n";
    cout <<"Step 7: Insert new employee at index 0.(arr[0]=emloyee) \n";
    cout <<"Step 8: Display new array after insertrion\n";
    cout <<"Step 9: End.\n";
    setColor(7);

    if (arrSize >= MAXN) { cout << "List full.\n"; getch(); return; }

    Employee e;
    cout << "Enter Employee No: ";
    e.empNo = getValidEmpNo();
    cout << "Enter Employee Name: ";
    // ensure getline works: clear newline if any
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    e.name = getValidName();
    cout << "Enter Salary: ";
    cin >> e.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = arrSize; i > 0; i--)
        employees[i] = employees[i-1];

    employees[0] = e;
    arrSize++;
    cout << "Inserted at beginning.\n";
    getch();
}

void arrayInsertEnd() {
    setColor(12);
    cout << "Algorithm for Insertion at End (Array)\n";
    cout<<"Step 1: Start\n";
    cout<<"Step 2: Read array[],size,employee,max\n";
    cout<<"Step 3: Input employee list till array size.\n";
    cout<<"Step 4: Input new employee to add at last.\n";
    cout<<"Step 5: If array size<max, store employee at last position(arr[n]=employee) else show array is full\n";
    cout<<"Step 6: Increment size\n";
    cout<<"Step 7: Display the new list of employee afterinsertion\n";
    cout<<"Step 8: End.\n";
    setColor(7);
    if (arrSize >= MAXN) { cout << "List full.\n"; getch(); return; }
    Employee e;
    cout << "Enter Employee No: ";
    e.empNo = getValidEmpNo();
    cout << "Enter Employee Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    e.name = getValidName();
    cout << "Enter Salary: ";
    cin >> e.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    employees[arrSize++] = e;
    cout << "Inserted at end.\n";
    getch();
}

void arrayInsertSpecific() {
    setColor(6);
    cout << "Algorithm for Insertion at Specific Position (Array)\n";
    cout<<"Step 1: Start\n";
    cout<<"Step 2: Define arr[],size,employee,position\n";
    cout<<"Step 3: Input employee list.\n";
    cout<<"Step 4: Input new employee and index(pos) at which you want to enter the emloyee.\n";
    cout<<"Step 5: Shift elements to the right, check validity if pos>n & pos<0 then invalid index.\n";
    cout<<"Step 6: else Shift elements to the right(arr[i]=arr[i-1]) \n";
    cout<<"Step 7: Insert Employee at given index (arr[pos]=employee).\n";
    cout<<"Step 8: Increment size of the array list.\n";
    cout<<"Step 9: Display new list after insertion.\n";
    cout<<"Step 10: End.\n";
    setColor(7);
    if (arrSize >= MAXN) { cout << "List full.\n"; getch(); return; }
    int idx; cout << "Enter index (0 to " << arrSize << "): ";
    cin >> idx;
    if (idx < 0 || idx > arrSize) { cout << "Invalid index!\n"; getch(); return; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clean before getline
    Employee e;
    cout << "Enter Employee No: "<<endl;
    e.empNo = getValidEmpNo();
    cout << "Enter Employee Name: "<<endl;
    e.name = getValidName();
    cout << "Enter Salary: "<<endl;
    cin >> e.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = arrSize; i > idx; i--)
        employees[i] = employees[i-1];
    employees[idx] = e;
    arrSize++;
    cout << "Inserted at index " << idx << ".\n";
    getch();
}
// Part 2/4 – Circular Linked List, Stack, Queue

//*** CIRCULAR LINKED LIST (Deletion only) ***
struct CNode {
    Employee data;
    CNode* next;
};
CNode* cHead = NULL;

// Algorithm printers for circular deletions (unchanged)
void algoCDeleteBegin() {
    setColor(9);
    cout<<"\nAlgorithm for Deletion at Beginning (Circular Linked List):\n";
    cout<<"1. Start\n";
    cout<<"2. If the list is empty, show 'List is empty' and stop.\n";
    cout<<"3. If the list has only one node, delete that node and set head to NULL.\n";
    cout<<"4. Otherwise, find the last node.\n";
    cout<<"5. Move head to head->next.\n";
    cout<<"6. Delete old head. Stop.\n";
    setColor(7);
}

void algoCDeleteEnd() {
    setColor(11);
    cout<<"\nAlgorithm for Deletion at End (Circular Linked List):\n";
    cout<<"1. Start\n";
    cout<<"2. If empty, stop.\n";
    cout<<"3. If one node, delete.\n";
    cout<<"4. Traverse until second last node.\n";
    cout<<"5. Delete last. Stop.\n";
    setColor(7);
}

void algoCDeleteSpecific() {
    setColor(14);
    cout<<"\nAlgorithm for Deletion at Specific Position (Circular Linked List):\n";
    cout<<"1. Start\n";
    cout<<"2. If empty, stop.\n";
    cout<<"3. Enter position.\n";
    cout<<"4. Traverse until desired node.\n";
    cout<<"5. Delete node. Stop.\n";
    setColor(7);
}

// cInsertEndAuto: fill CLL at startup (so CLL is not empty)
void cInsertEndAuto(const Employee& e) {
    CNode* newNode = new CNode;
    newNode->data = e;
    if (cHead == NULL) {
        cHead = newNode;
        newNode->next = cHead;
        return;
    }
    CNode* temp = cHead;
    while (temp->next != cHead) temp = temp->next;
    temp->next = newNode;
    newNode->next = cHead;
}

// ---------------- CIRCULAR DELETE FUNCTIONS WITH CLEAR DIFFERENCE ----------------

void cDeleteBeginning() {
    cout << "\n[ Circular Linked List Mode ]\n";
    cout << "Circular Structure: last->next ALWAYS points to HEAD.\n";
    cout << "Deleting head requires reconnecting last->next to new head.\n\n";

    algoCDeleteBegin();

    if (cHead == NULL) {
        cout << "List is empty!\n";
        getch();
        return;
    }

    if (cHead->next == cHead) {
        cout << "Only one node → deleting it.\n";
        delete cHead;
        cHead = NULL;
        getch();
        return;
    }

    CNode* last = cHead;

    cout << "\nTraversing circular list to find LAST node...\n";

    while (last->next != cHead) {
        cout << "Visiting Node (Circular): " << last->data.name << endl;
        last = last->next;
    }

    cout << "Last node found: " << last->data.name << endl;

    CNode* toDelete = cHead;

    cout << "Deleting old HEAD: " << toDelete->data.name << endl;
    cHead = cHead->next;

    last->next = cHead;

    delete toDelete;

    cout << "\nNode deleted at BEGINNING of CIRCULAR Linked List.\n";
    cout << "New HEAD: " << cHead->data.name << endl;

    getch();
}


void cDeleteEnd() {
    cout << "\n[ Circular Linked List Mode ]\n";
    cout << "Circular Structure: tail->next points to HEAD.\n";
    cout << "Deleting last requires finding node whose next->next == head.\n\n";

    algoCDeleteEnd();

    if (cHead == NULL) {
        cout << "List is empty!\n";
        getch();
        return;
    }

    if (cHead->next == cHead) {
        cout << "Only one node → deleting it.\n";
        delete cHead;
        cHead = NULL;
        getch();
        return;
    }

    CNode* prev = NULL;
    CNode* temp = cHead;

    cout << "\nTraversing circular list...\n";

    while (temp->next != cHead) {
        cout << "Visiting Node (Circular): " << temp->data.name << endl;
        prev = temp;
        temp = temp->next;
    }

    cout << "Last node to delete: " << temp->data.name << endl;
    cout << "Previous (new last) node: " << prev->data.name << endl;

    prev->next = cHead;
    delete temp;

    cout << "\nNode deleted at END of CIRCULAR Linked List.\n";
    getch();
}


void cDeleteSpecific() {
    cout << "\n[ Circular Linked List Mode ]\n";
    cout << "Circular Structure: list loops back to HEAD.\n";
    cout << "Traversing circularly until target position.\n\n";

    algoCDeleteSpecific();

    if (cHead == NULL) {
        cout << "List is empty!\n";
        getch();
        return;
    }

    int pos;
    cout << "Enter position: ";
    cin >> pos;

    if (pos <= 0) {
        cout << "Invalid position!\n";
        getch();
        return;
    }

    if (pos == 1) {
        cDeleteBeginning();
        return;
    }

    CNode* curr = cHead;
    CNode* prev = NULL;

    cout << "\nCircular traversal starting...\n";

    for (int i = 1; i < pos; i++) {
        prev = curr;
        curr = curr->next;

        cout << "Visiting Node (Circular): " << curr->data.name << endl;

        if (curr == cHead) {
            cout << "Position out of range (looped back)!\n";
            getch();
            return;
        }
    }

    cout << "\nNode to delete: " << curr->data.name << endl;
    cout << "Previous node: " << prev->data.name << endl;

    prev->next = curr->next;

    delete curr;

    cout << "\nNode deleted at POSITION " << pos << " in CIRCULAR Linked List.\n";
    getch();
}


void displayCircular() {
    system("cls");
    cout << "--- Circular Linked List (Loops back to Head) ---\n\n";
    if (cHead == NULL) {
        cout << "List is empty!\n";
        getch();
        return;
    }
    CNode* temp = cHead;
    do {
        cout << temp->data.name;
        temp = temp->next;
        if (temp != cHead) cout << " -> ";
    } while (temp != cHead);
    cout << " -> (back to " << cHead->data.name << ")\n";
    getch();
}


// ------------------------ STACK SECTION ------------------------

Employee stackArr[MAXN];
int topIndex = -1;

void pushStack() {
    cout << "\n>>> Running Stack Push (LIFO) <<<\n";

    if (topIndex >= MAXN - 1) {
        cout << "Stack Overflow!\n";
        getch();
        return;
    }

    Employee e;
    cout << "Enter Employee No: ";
    e.empNo = getValidEmpNo();

    cout << "Enter Employee Name: ";
    e.name = getValidName();

    cout << "Enter Salary: ";
    cin >> e.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    topIndex++;
    stackArr[topIndex] = e;

    cout << "\n(PUSH SUCCESSFUL) Added to top of Stack.\n";
    getch();
}

void popStack() {
    cout << "\n>>> Running Stack Pop (LIFO) <<<\n";

    if (topIndex < 0) {
        cout << "Stack Underflow!\n";
        getch();
        return;
    }

    Employee e = stackArr[topIndex];
    cout << "Popped element: " << e.name << " (" << e.empNo << ")\n";

    topIndex--;
    getch();
}

void displayStack() {
    system("cls");
    cout << "--- STACK (TOP → BOTTOM) ---\n";

    if (topIndex < 0) {
        cout << "(Empty)\n";
        getch();
        return;
    }

    for (int i = topIndex; i >= 0; i--) {
        cout << (topIndex - i + 1) << ". "
             << stackArr[i].name << " | "
             << stackArr[i].empNo << " | "
             << stackArr[i].salary << endl;
    }
    getch();
}

void pushStackAuto(const Employee& e) {
    if (topIndex < MAXN - 1) {
        topIndex++;
        stackArr[topIndex] = e;
    }
}


// ----------------------- QUEUE SECTION -------------------------

Employee queueArr[MAXN];
int qFront = 0, qRear = -1, qCount = 0;

void enqueue() {
    cout << "\n>>> Running Queue Enqueue (FIFO) <<<\n";

    if (qCount == MAXN) {
        cout << "Queue Overflow!\n";
        getch();
        return;
    }

    Employee e;
    cout << "Enter Employee No: ";
    e.empNo = getValidEmpNo();

    cout << "Enter Employee Name: ";
    e.name = getValidName();

    cout << "Enter Salary: ";
    cin >> e.salary;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    qRear = (qRear + 1) % MAXN;
    queueArr[qRear] = e;
    qCount++;

    cout << "\n(ENQUEUE SUCCESSFUL)\n";
    getch();
}

void dequeue() {
    cout << "\n>>> Running Queue Dequeue (FIFO) <<<\n";

    if (qCount == 0) {
        cout << "Queue Underflow!\n";
        getch();
        return;
    }

    Employee e = queueArr[qFront];
    cout << "Dequeued: " << e.name << " (" << e.empNo << ")\n";

    qFront = (qFront + 1) % MAXN;
    qCount--;
    getch();
}

void displayQueue() {
    system("cls");
    cout << "--- QUEUE (FRONT → REAR) ---\n";

    if (qCount == 0) {
        cout << "(Empty)\n";
        getch();
        return;
    }

    int idx = qFront;

    for (int i = 0; i < qCount; i++) {
        Employee e = queueArr[idx];
        cout << (i + 1) << ". " << e.name << " | "
             << e.empNo << " | " << e.salary << endl;
        idx = (idx + 1) % MAXN;
    }
    getch();
}

void enqueueAuto(const Employee& e) {
    if (qCount < MAXN) {
        qRear = (qRear + 1) % MAXN;
        queueArr[qRear] = e;
        qCount++;
    }
}
// Part 3/4 — Searching and Sorting (all show detailed run-screen messages and final results)

// ************** SEARCHING SECTION **************
void arraySearchLinear() {
    cout << "\n===== LINEAR SEARCH RUNNING =====\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string key;
    cout << "Enter name to search: ";
    getline(cin, key);

    bool found = false;
    for (int i = 0; i < arrSize; i++) {
        cout << "Checking index " << i << ": " << employees[i].name << endl;
        if (employees[i].name == key) {
            cout << "\nFOUND at index " << i << " -> "
                 << employees[i].name << " (" << employees[i].empNo << ", " << employees[i].salary << ")\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "\nNOT FOUND!\n";
    getch();
}

void arraySearchBinary() {
    cout << "\n===== BINARY SEARCH RUNNING =====\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string key;
    cout << "Enter name to search (array MUST be sorted): ";
    getline(cin, key);

    int low = 0, high = arrSize - 1;
    bool found = false;

    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "Middle index " << mid << " => " << employees[mid].name << endl;

        if (employees[mid].name == key) {
            cout << "\nFOUND at index " << mid << " -> "
                 << employees[mid].name << " (" << employees[mid].empNo << ", " << employees[mid].salary << ")\n";
            found = true;
            break;
        } else if (employees[mid].name < key) {
            cout << "Searching RIGHT half\n";
            low = mid + 1;
        } else {
            cout << "Searching LEFT half\n";
            high = mid - 1;
        }
    }

    if (!found) cout << "\nNOT FOUND!\n";
    getch();
}

// ************** SORTING SECTION **************

// Bubble Sort (with comparisons, swaps, and final output)
void arraySortBubble() {
    cout << "\n===== BUBBLE SORT RUNNING =====\n";
    cout << "(Technique: Adjacent Swapping)\n\n";

    for (int i = 0; i < arrSize - 1; i++) {
        cout << "\n--- PASS " << (i+1) << " ---\n";
        for (int j = 0; j < arrSize - i - 1; j++) {

            cout << "Comparing: " << employees[j].name
                 << " (" << employees[j].empNo << ")"
                 << " and " << employees[j + 1].name
                 << " (" << employees[j+1].empNo << ")\n";

            if (employees[j].name > employees[j + 1].name) {
                cout << "SWAP (Bubble Technique): "
                     << employees[j].name << " <--> " << employees[j + 1].name << endl;

                swap(employees[j], employees[j + 1]);
            } else {
                cout << "No swap needed.\n";
            }
        }
    }

    cout << "\nBubble Sort Completed.\n";

    // FINAL RESULT
    cout << "\nFinal Result After Bubble Sort:\n";
    for (int i = 0; i < arrSize; i++) {
        cout << i + 1 << ". " << employees[i].name 
             << " (" << employees[i].empNo 
             << ", " << employees[i].salary << ")\n";
    }

    getch();
}

// Selection Sort (with checks, min selection, swaps, and final output)
void arraySortSelection() {
    cout << "\n===== SELECTION SORT RUNNING =====\n";
    cout << "(Technique: Finding Minimum & Placing in Front)\n\n";

    for (int i = 0; i < arrSize - 1; i++) {
        cout << "\nSelecting minimum from index " << i << " to end\n";

        int minIdx = i;
        cout << "Starting with current minimum: " << employees[minIdx].name << " (" << employees[minIdx].empNo << ")\n";

        for (int j = i + 1; j < arrSize; j++) {
            cout << "Checking: " << employees[j].name << " (" << employees[j].empNo << ")\n";
            if (employees[j].name < employees[minIdx].name) {
                minIdx = j;
                cout << "New minimum: " << employees[minIdx].name << " at index " << minIdx << endl;
            }
        }

        cout << "Minimum for this pass: " << employees[minIdx].name << " at index " << minIdx << endl;

        if (minIdx != i) {
            cout << "SWAP (Selection Technique): "
                 << employees[i].name << " <--> " << employees[minIdx].name << endl;
            swap(employees[i], employees[minIdx]);
        } else {
            cout << "No swap needed for this pass.\n";
        }
    }

    cout << "\nSelection Sort Completed.\n";

    // FINAL RESULT
    cout << "\nFinal Result After Selection Sort:\n";
    for (int i = 0; i < arrSize; i++) {
        cout << i + 1 << ". " << employees[i].name 
             << " (" << employees[i].empNo 
             << ", " << employees[i].salary << ")\n";
    }

    getch();
}

// Insertion Sort (with shifting messages and final output)
void arraySortInsertion() {
    cout << "\n===== INSERTION SORT RUNNING =====\n";
    cout << "(Technique: Shifting Larger Elements to the Right)\n\n";

    for (int i = 1; i < arrSize; i++) {
        Employee key = employees[i];
        cout << "\nInserting: " << key.name << " (" << key.empNo << ")\n";
        int j = i - 1;

        while (j >= 0 && employees[j].name > key.name) {
            cout << "Shifting: " << employees[j].name << " from index " << j << " to index " << (j+1) << endl;
            employees[j + 1] = employees[j];
            j--;
        }

        employees[j + 1] = key;
        cout << "Placed " << key.name << " at index " << (j+1) << endl;
    }

    cout << "\nInsertion Sort Completed.\n";

    // FINAL RESULT
    cout << "\nFinal Result After Insertion Sort:\n";
    for (int i = 0; i < arrSize; i++) {
        cout << i + 1 << ". " << employees[i].name 
             << " (" << employees[i].empNo 
             << ", " << employees[i].salary << ")\n";
    }

    getch();
}
// Part 4/4 — Update System + All Menus + Main Function

// ===================== ARRAY UPDATE MENU =====================
void updateArrayEmployee() {
    if (arrSize == 0) {
        cout << "Array is empty! Nothing to update.\n";
        getch();
        return;
    }

    int idx;
    cout << "Enter index to update (0 to " << arrSize - 1 << "): ";
    cin >> idx;

    if (idx < 0 || idx >= arrSize) {
        cout << "Invalid index!\n";
        getch();
        return;
    }

    int choice;
    do {
        cout << "\n--- Update Options ---\n";
        cout << "1. Update Employee Number\n";
        cout << "2. Update Name\n";
        cout << "3. Update Salary\n";
        cout << "4. Cancel\n";
        cout << "Choose: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            cout << "Enter new Employee No (2 digits): ";
            employees[idx].empNo = getValidEmpNo();
            cout << "Employee Number Updated.\n";
            getch();
            return;
        }
        else if (choice == 2) {
            cout << "Enter new Name (alphabets only): ";
            employees[idx].name = getValidName();
            cout << "Employee Name Updated.\n";
            getch();
            return;
        }
        else if (choice == 3) {
            cout << "Enter new Salary: ";
            cin >> employees[idx].salary;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Employee Salary Updated.\n";
            getch();
            return;
        }
        else if (choice == 4) {
            return;
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);
}


// ===================== ARRAY DELETE =====================
void arrayDeleteAt() {
    cout << "Enter index to delete (0 to " << arrSize - 1 << "): ";
    int idx;
    cin >> idx;

    if (idx < 0 || idx >= arrSize) {
        cout << "Invalid index!\n";
        getch();
        return;
    }

    for (int i = idx; i < arrSize - 1; i++)
        employees[i] = employees[i + 1];

    arrSize--;

    cout << "Record Deleted Successfully.\n";
    getch();
}


// ===================== ARRAY MENU =====================
void arrayMenu() {
    int subChoice;
    do {
        system("cls");
        cout << "\n--- Array Operations ---\n";
        cout << "1. Show Employees\n";
        cout << "2. Insertion\n";
        cout << "3. Searching\n";
        cout << "4. Sorting\n";
        cout << "5. Updating\n";
        cout << "6. Deletion\n";
        cout << "7. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> subChoice;

        switch (subChoice) {

        case 1:
            arrayShow();
            break;

        case 2: {
            int c;
            do {
                system("cls");
                cout << "--- Insert Options ---\n";
                cout << "1. Insert at Beginning\n";
                cout << "2. Insert at End\n";
                cout << "3. Insert at Specific Position\n";
                cout << "4. Back\n";
                cout << "Enter choice: ";
                cin >> c;

                if (c == 1) arrayInsertBegin();
                else if (c == 2) arrayInsertEnd();
                else if (c == 3) arrayInsertSpecific();

            } while (c != 4);
            break;
        }

        case 3: {
            int s;
            system("cls");
            cout << "--- Search Options ---\n";
            cout << "1. Linear Search\n";
            cout << "2. Binary Search (requires sorted array)\n";
            cout << "3. Back\n";
            cout << "Enter: ";
            cin >> s;

            if (s == 1) arraySearchLinear();
            else if (s == 2) arraySearchBinary();

            break;
        }

        case 4: {
            int s;
            system("cls");
            cout << "--- Sort Options ---\n";
            cout << "1. Bubble Sort\n";
            cout << "2. Selection Sort\n";
            cout << "3. Insertion Sort\n";
            cout << "4. Back\n";
            cout << "Enter: ";
            cin >> s;

            if (s == 1) arraySortBubble();
            else if (s == 2) arraySortSelection();
            else if (s == 3) arraySortInsertion();

            break;
        }

        case 5:
            updateArrayEmployee();
            break;

        case 6:
            arrayDeleteAt();
            break;

        case 7:
            break;

        default:
            cout << "Invalid choice!\n";
            getch();
        }

    } while (subChoice != 7);
}


// ===================== SINGLY LINKED LIST MENU =====================
void singlyMenu() {
    int c;
    do {
        system("cls");
        cout << "\n--- Singly Linked List (Insert) ---\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert at Specific Position\n";
        cout << "4. Display List\n";
        cout << "5. Back\n";
        cout << "Enter: ";
        cin >> c;

        switch (c) {
        case 1: insertAtBeginning(); break;
        case 2: insertAtEnd(); break;
        case 3: insertAtPosition(); break;
        case 4: displaySingly(); break;
        case 5: break;
        default: cout << "Invalid!"; getch();
        }

    } while (c != 5);
}


// ===================== CIRCULAR LIST MENU =====================
void circularMenu() {
    int c;
    do {
        system("cls");
        cout << "\n--- Circular Linked List (Delete) ---\n";
        cout << "1. Delete at Beginning\n";
        cout << "2. Delete at End\n";
        cout << "3. Delete at Specific Position\n";
        cout << "4. Display Circular List\n";
        cout << "5. Back\n";
        cout << "Enter: ";
        cin >> c;

        switch (c) {
        case 1: cDeleteBeginning(); break;
        case 2: cDeleteEnd(); break;
        case 3: cDeleteSpecific(); break;
        case 4: displayCircular(); break;
        }

    } while (c != 5);
}


// ===================== STACK MENU =====================
void stackMenu() {
    int c;

    do {
        system("cls");
        cout << "\n--- STACK (Array) ---\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Display\n";
        cout << "4. Back\n";
        cout << "Enter: ";
        cin >> c;

        switch (c) {
        case 1: pushStack(); break;
        case 2: popStack(); break;
        case 3: displayStack(); break;
        }

    } while (c != 4);
}


// ===================== QUEUE MENU =====================
void queueMenu() {
    int c;

    do {
        system("cls");
        cout << "\n--- QUEUE (Array) ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Display\n";
        cout << "4. Back\n";
        cout << "Enter: ";
        cin >> c;

        switch (c) {
        case 1: enqueue(); break;
        case 2: dequeue(); break;
        case 3: displayQueue(); break;
        }

    } while (c != 4);
}


// ===================== MAIN FUNCTION =====================
int main() {
    system("cls");

    cout << "====================================\n";
    cout << "      EMPLOYEE MANAGEMENT SYSTEM     \n";
    cout << "====================================\n";

    // Initial input
    cout << "Enter number of employees to load: ";
    cin >> arrSize;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (arrSize < 0) arrSize = 0;
    if (arrSize > MAXN) arrSize = MAXN;

    for (int i = 0; i < arrSize; i++) {
        cout << "\nEmployee " << i + 1 << ":\n";
        cout << "Enter EmpNo (2 digits): ";
        employees[i].empNo = getValidEmpNo();

        cout << "Enter Name: ";
        employees[i].name = getValidName();

        cout << "Enter Salary: ";
        cin >> employees[i].salary;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Load into other structures
    for (int i = 0; i < arrSize; i++) {
        insertEndAuto(employees[i]);   // SLL
        cInsertEndAuto(employees[i]);  // CLL (NEW)
        pushStackAuto(employees[i]);   // Stack
        enqueueAuto(employees[i]);     // Queue
    }

    int choice;
    do {
        system("cls");
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Array Operations\n";
        cout << "2. Singly Linked List (Insert)\n";
        cout << "3. Circular Linked List (Delete)\n";
        cout << "4. Stack\n";
        cout << "5. Queue\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: arrayMenu(); break;
        case 2: singlyMenu(); break;
        case 3: circularMenu(); break;
        case 4: stackMenu(); break;
        case 5: queueMenu(); break;
        case 6: cout << "\nExiting...\n"; break;
        default: cout << "Invalid!"; getch();
        }

    } while (choice != 6);

    return 0;
}
