#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
using namespace std;

//  MODULE 1: BST 
struct flightRecord {
    string source, destination, airline, status;
    int flightID, departureTime, flightDuration, ticketPrice, delayMinutes = 0;
    flightRecord* left = nullptr;
    flightRecord* right = nullptr;
};

class flightManagementSystem {
    flightRecord* root = nullptr;
    int noOfFlights = 0;
    string file = "flights.txt";

    flightRecord* addflight(flightRecord* root, flightRecord* flight) {  // add a flight to the BST
        if (root == nullptr) {
            return flight;
        }
        else if (flight->flightID < root->flightID) {   //add to the left is ID < root
            root->left = addflight(root->left, flight);
        }
        else if (flight->flightID > root->flightID) {     // add to the right if ID > root
            root->right = addflight(root->right, flight);
        }
        return root;
    }

    flightRecord* searchflight(flightRecord* root, int flightID) {  //search a flight using flight ID
        if (root == nullptr || root->flightID == flightID) {
            return root;
        }
        else if (flightID < root->flightID) {
            return searchflight(root->left, flightID);
        }
        else {
            return searchflight(root->right, flightID);
        }
    }

    flightRecord* findmin(flightRecord* root) {  //inorder succesor (for deletion)
        while (root->left != nullptr) {
            root = root->left;
        }
        return root;
    }

    flightRecord* deleteflight(flightRecord* root, int flightID) {  // deletion using flight ID
        if (root == nullptr) {
            return root;
        }
        else if (flightID < root->flightID) {
            root->left = deleteflight(root->left, flightID);
        }
        else if (flightID > root->flightID) {
            root->right = deleteflight(root->right, flightID);
        }
        else {
            if (root->left == nullptr && root->right == nullptr) { // no child
                delete root;
                root = nullptr;
            }
            else if (root->left == nullptr) {  // only right child
                flightRecord* temp = root;
                root = root->right;
                delete temp;
            }
            else if (root->right == nullptr) {  // only left child
                flightRecord* temp = root;
                root = root->left;
                delete temp;
            }
            else {  // two children
                flightRecord* temp = findmin(root->right);
                root->flightID = temp->flightID;
                root->source = temp->source;
                root->destination = temp->destination;
                root->airline = temp->airline;
                root->status = temp->status;
                root->departureTime = temp->departureTime;
                root->flightDuration = temp->flightDuration;
                root->ticketPrice = temp->ticketPrice;
                root->delayMinutes = temp->delayMinutes;
                root->right = deleteflight(root->right, temp->flightID);
            }
        }
        return root;
    }

    int inputTime() {
        int hours, minutes;

        cout << "Enter hours: ";
        cin >> hours;

        cout << ":";
        cin >> minutes;

        if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) { // validity check for time
            cout << "Invalid time! Enter again." << endl;
            return inputTime();
        }

        return (hours * 60) + minutes;  // converting into minutes
    }

    void displayTime(int totalMinutes) {
        int hours = (totalMinutes / 60) % 24;  // 24 hour format for diplaying
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            cout << "0";
        }

        cout << hours << ":";

        if (minutes < 10) {
            cout << "0";
        }

        cout << minutes << endl;
    }

    void saveTime(ofstream& file, int totalMinutes) {  // saving time in file
        int hours = (totalMinutes / 60) % 24;
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            file << "0";
        }
        file << hours << ":";
        if (minutes < 10) {
            file << "0";
        }
        file << minutes;
    }

    int calculateArrival(flightRecord* flight) {
        return flight->departureTime + flight->flightDuration;
    }

    int calculateETA(flightRecord* flight) {
        return calculateArrival(flight) + flight->delayMinutes;
    }

    void displayOneFlight(flightRecord* flight) {
        cout << "\nFlight ID: " << flight->flightID << endl;
        // cout << "Source: " << flight->source << endl;
        // cout << "Destination: " << flight->destination << endl;
        // cout << "Airline: " << flight->airline << endl;

        cout << "Departure Time: ";
        displayTime(flight->departureTime);

        cout << "Flight Duration: ";
        displayTime(flight->flightDuration);

        cout << "Scheduled Arrival Time: ";
        displayTime(calculateArrival(flight));

        cout << "Ticket Price: " << flight->ticketPrice << endl;
        cout << "Status: " << flight->status << endl;

        if (flight->status == "CANCELLED") {
            cout << "ETA: Flight Cancelled" << endl;
        }
        else {
            cout << "Current ETA: ";
            displayTime(calculateETA(flight));
        }
    }

    void saveRecords(ofstream& file, flightRecord* root) {  // saving flight records in file Flights.txt
        if (root == nullptr) {
            return;
        }
        saveRecords(file, root->left);
        file << root->flightID << ",";
        file << root->source << ",";
        file << root->destination << ",";
        file << root->airline << ",";
        saveTime(file, root->departureTime);
        file << ",";
        saveTime(file, root->flightDuration);
        file << ",";
        file << root->ticketPrice << ",";
        file << root->status << ",";
        file << root->delayMinutes << endl;
        saveRecords(file, root->right);
    }

    void findCheapest(flightRecord* root, flightRecord*& cheapest_) {
        if (root == nullptr) {
            return;
        }
        if (cheapest_ == nullptr || root->ticketPrice < cheapest_->ticketPrice) {
            cheapest_ = root;
        }
        findCheapest(root->left, cheapest_);
        findCheapest(root->right, cheapest_);
    }

    void displayFlightIDs(flightRecord* root, bool& first) {
        if (root == nullptr) {
            return;
        }
        displayFlightIDs(root->left, first);
        if (first == false) {
            cout << ", ";
        }

        cout << root->flightID;
        first = false;

        displayFlightIDs(root->right, first);
    }

public:

    //  HELPER FUNCTIONS (used by the heap module) 
    bool exists(int id) {
        return searchflight(root, id) != nullptr;
    }

    void insertFromRunway(int id, int departure, int duration, int price, string status = "SCHEDULED", int delay = 0) {
        if (exists(id)) {
            return;
        }
        flightRecord* flight = new flightRecord;   // BST keeps its OWN copy
        flight->flightID = id;
        flight->departureTime = departure;
        flight->flightDuration = duration;
        flight->ticketPrice = price;
        flight->status = status;
        flight->delayMinutes = delay;
        root = addflight(root, flight);
        noOfFlights++;
        saveToFile();
    }

    void syncStatus(int id, string status, int delay) { // 
        flightRecord* flight = searchflight(root, id);
        if (flight == nullptr) {
            return;
        }
        flight->status = status;
        flight->delayMinutes = delay;
        saveToFile();
    }

    void saveToFile() {  // saving to file
        ofstream file(this->file);

        if (!file) {
            cout << "Unable to save flights!" << endl;
            return;
        }

        saveRecords(file, root);
        file.close();
    }

    void deleteFlight(int flightID) {
        if (searchflight(root, flightID) == nullptr) {
            cout << "Flight with this ID not found." << endl;
            return;
        }
        root = deleteflight(root, flightID);
        noOfFlights--;
        cout << "Flight has been deleted successfully." << endl;
        saveToFile();
    }

    void searchFlight(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight != nullptr) {
            displayOneFlight(flight);
        }
        else {
            cout << "Flight not found." << endl;
        }
    }

    void displayAllFlights() {
        if (root == nullptr) {
            cout << "No flights are yet available. add flights to display." << endl;
            return;
        }

        bool first = true;

        cout << "\n---- ALL FLIGHT IDs ----" << endl;
        displayFlightIDs(root, first);
        cout << endl;
    }

    void showETA(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight == nullptr) {
            cout << "Flight not found." << endl;
            return;
        }
        cout << "\n -- FLIGHT ETA -- " << endl;
        cout << "Flight ID: " << flight->flightID << endl;

        cout << "Departure Time: ";
        displayTime(flight->departureTime);

        if (flight->status == "CANCELLED") {
            cout << "Flight Status: CANCELLED" << endl;
            cout << "ETA is not available because the flight is cancelled." << endl;
            return;
        }
        cout << "Scheduled Arrival Time: ";
        displayTime(calculateArrival(flight));
        cout << "Current ETA: ";
        displayTime(calculateETA(flight));
        cout << "Flight Status: " << flight->status << endl;
        if (flight->status == "DELAYED") {
            cout << "Delay: " << flight->delayMinutes << " minutes" << endl;
        }
    }

    void cheapestFlight() {
        if (root == nullptr) {
            cout << "No flights available!" << endl;
            return;
        }
        flightRecord* cheapest = nullptr;
        findCheapest(root, cheapest);
        cout << "\n -- CHEAPEST FLIGHT -- " << endl;
        displayOneFlight(cheapest);
    }
};

//  MODULE 2: HEAP 
struct record {
    string source, destination, airline, status;
    int flightID, departuretime, arrivaltime, flightduration, ticketprice = 0;
    int priorityscore, delayedminutes = 0;
    record* right = nullptr;
    record* left = nullptr;
};

class Runwaymanagementsystem {

    record* flights[101];
    int total = 0;
    string file = "runway.txt";
    flightManagementSystem& bst;   // link to module 1

public:
    Runwaymanagementsystem(flightManagementSystem& tree) : bst(tree) {
        loadFromFile();
    }

    ~Runwaymanagementsystem() {
        for (int i = 1; i <= total; i++) {
            delete flights[i];
        }
    }

    bool higherPriority(record* a, record* b) { // compares priority scores

        if (a->priorityscore != b->priorityscore) {
            return a->priorityscore > b->priorityscore;
        }
        if (a->departuretime != b->departuretime) {
            return a->departuretime < b->departuretime;
        }
        return a->flightID < b->flightID;
    }

    void heapify(record* A[], int i, int heapsize) { // maintains the heap property

        int L = i * 2;
        int R = i * 2 + 1;
        int largest = i;

        if (L <= heapsize && higherPriority(A[L], A[largest])) {
            largest = L;
        }
        if (R <= heapsize && higherPriority(A[R], A[largest])) {
            largest = R;
        }

        if (largest != i) {
            record* temp = A[i];
            A[i] = A[largest];
            A[largest] = temp;

            heapify(A, largest, heapsize);
        }
    }

    void buildheap(record* A[], int n, int& heapsize) { // builds a heap from array

        heapsize = n;

        for (int i = n / 2; i >= 1; i--) {
            heapify(A, i, heapsize);
        }
    }

    void heapsort(record* A[], int n) { // sorts the array 

        int heapsize;
        buildheap(A, n, heapsize);
        for (int i = n; i >= 2; i--) {

            record* temp = A[i];
            A[i] = A[1];
            A[1] = temp;
            heapsize--;

            heapify(A, 1, heapsize);
        }
    }
    int inputTime() {
        int hours, minutes;
        char colon;

        cout << "Enter time (HH:MM): ";
        cin >> hours >> colon >> minutes;

        if (colon != ':' || hours < 0 || hours > 23 ||
            minutes < 0 || minutes > 59) {
            cout << "Invalid time. Enter again." << endl;
            return inputTime();
        }

        return hours * 60 + minutes;
    }

    void displayTime(int totalMinutes) { // display time in HH:MM format
        int hours = (totalMinutes / 60); //% 24;  
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            cout << "0";
        }
        cout << hours << ":";
        if (minutes < 10) {
            cout << "0";
        }
        cout << minutes << endl;
    }

    void insert(record* r) { // insert a new flight into heap

        if (total >= 100) {
            cout << "there is no more capacity. " << endl;
            delete r;
            return;
        }
        total++;
        flights[total] = r;
        int i = total;
        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {
            record* temp = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp;
            i = i / 2;
        }
    }

    int flightpriority(string stat, int delay) { // calculating flight priority

        if (stat == "scheduled") {
            return 100 + delay;
        }
        else if (stat == "delayed") {
            return 200 + delay;
        }
        else if (stat == "emergency") {
            return 300 + delay;
        }
        else {
            cout << "Invalid Status Entered" << endl;
            return 0;
        }
    }

    void Register() { // register a flight in the runway priority queue

        if (total >= 100) {
            cout << "there is no more capacity." << endl;
            return;
        }
        record* temp = new record();
        //int id;
        cout << "Enter Flight ID: ";
        cin >> temp->flightID;
        if (searchflight(temp->flightID) != nullptr || bst.exists(temp->flightID)) {
            cout << "Flight ID Already Exists." << endl;
            delete temp;
            return;
        }
        /*cout << "Enter Source: ";
         cin >> temp->source;
         cout << "Enter Destination: ";
         cin >> temp->destination;
         cout << "Enter Airline: ";
         cin >> temp->airline;*/
        cout << "Enter Departure Time:" << endl;
        temp->departuretime = inputTime();
        cout << "Enter Flight Duration:" << endl;
        temp->flightduration = inputTime();
        temp->arrivaltime = (temp->departuretime + temp->flightduration) % 1440;
        cout << "Enter Ticket Price: ";
        cin >> temp->ticketprice;
        temp->status = "scheduled";
        temp->delayedminutes = 0;
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        insert(temp);                                  // save into HEAP
        bst.insertFromRunway(temp->flightID, temp->departuretime,
            temp->flightduration, temp->ticketprice);  // save into BST
        saveToFile();
        cout << "Flight has been successfully registered." << endl;
    }

    void viewnextflight() { // view next flight 

        if (total == 0) {
            cout << "No Flights Registered." << endl;
            return;
        }

        record* temp = flights[1];

        cout << "\n-- NEXT FLIGHT --" << endl;

        cout << "Flight ID: " << temp->flightID << endl;
        cout << "Departure Time: ";
        displayTime(temp->departuretime);
        cout << "Arrival Time: ";
        displayTime(temp->arrivaltime);
        /* cout << "Duration: ";
         displayTime(temp->flightduration);
         cout << "Ticket Price: " << temp->ticketprice << endl;*/
        cout << "Status: " << temp->status << endl;
        cout << "Delayed Minutes: " << temp->delayedminutes << endl;
        cout << "Priority Score: " << temp->priorityscore << endl;
    }


    void clearflight() {  // clear flight

        if (total == 0) {
            cout << "No Flights Registered." << endl;
            return;
        }

        record* temp = flights[1];
        cout << "\n -- FLIGHT CLEARED FOR TAKEOFF --" << endl;
        cout << "Flight ID: " << temp->flightID << endl;
        cout << "Priority Score: " << temp->priorityscore << endl;
        // removed from HEAP only, BST record stays
        bst.syncStatus(temp->flightID, "DEPARTED", temp->delayedminutes);
        flights[1] = flights[total];
        flights[total] = nullptr;
        total--;
        if (total > 0) {
            heapify(flights, 1, total);
        }
        delete temp;
        saveToFile();
        cout << "Flight has been successfully Cleared" << endl;
    }

    record* searchflight(int id) { // search flight 

        for (int i = 1; i <= total; i++) {

            if (flights[i]->flightID == id) {
                return flights[i];
            }
        }

        return nullptr;
    }

    void declareEmergency(int key) { // declare emergency

        record* temp = searchflight(key);

        if (temp == nullptr) {
            cout << "Flight Not Found!" << endl;
            return;
        }
        if (temp->status == "emergency") {

            cout << "Flight has Already been Declared as Emergency" << endl;
            return;
        }
        temp->status = "emergency";
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }
        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {
            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;
            i = i / 2;
        }
        bst.syncStatus(key, "EMERGENCY", temp->delayedminutes);
        saveToFile();

        cout << "Flight has been Successfully Declared as Emergency." << endl;
    }

    void displaydepartureboard() {  // display departure board

        if (total == 0) {
            cout << "There are no flights registered." << endl;
            return;
        }

        record* temp[101];

        for (int i = 1; i <= total; i++) {
            temp[i] = flights[i];
        }

        heapsort(temp, total);

        cout << "\n-- DEPARTURE BOARD --" << endl;

        for (int i = total; i >= 1; i--) {

            cout << "\nFlight ID: " << temp[i]->flightID << endl;
            cout << "Departure: ";
            displayTime(temp[i]->departuretime);
            cout << "Arrival: ";
            displayTime(temp[i]->arrivaltime);
            cout << "Duration: ";
            displayTime(temp[i]->flightduration);
            cout << "Status: " << temp[i]->status << endl;
            cout << "Delayed Minutes: " << temp[i]->delayedminutes << endl;
            cout << "Priority Score: " << temp[i]->priorityscore << endl;
        }
    }

    void reportdelay(int id) {  // report delay

        int min;

        if (total == 0) {
            cout << " There are no flights registered. " << endl;
            return;
        }

        record* temp = searchflight(id);

        if (temp == nullptr) {
            cout << "Flight Not Found!" << endl;
            return;
        }

        cout << "Enter Minutes of Delay (1-99): ";
        cin >> min;

        if (min < 1 || min > 99) {
            cout << "Invalid minutes!!" << endl;
            return;
        }

        temp->delayedminutes += min;

        if (temp->status == "emergency") {
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        }
        else {
            temp->status = "delayed";

            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        }

        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }

        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {

            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;

            i = i / 2;
        }
        saveToFile();
        cout << "Delay has been successfully uploaded." << endl;
    }

    // used when a flight is deleted: take it out of the heap
    void removeFromHeap(int id) {
        for (int i = 1; i <= total; i++) {
            if (flights[i]->flightID == id) {
                delete flights[i];
                flights[i] = flights[total];
                total--;
                int heapsize;
                buildheap(flights, total, heapsize);
                saveToFile();
                return;
            }
        }
    }

    int getTotalFlights() {
        return total;
    }
    void saveTime(ofstream& file, int totalMinutes) {  // saving time in file
        int hours = (totalMinutes / 60) % 24;
        int minutes = totalMinutes % 60;
        if (hours < 10) {
            file << "0";
        }
        file << hours << ":";
        if (minutes < 10) {
            file << "0";
        }
        file << minutes;
    }

    void saveToFile() {
        ofstream outFile(file);

        if (!outFile) {
            cout << "Error opening file." << endl;
            return;
        }

        record* temp[101];

        // Copy heap records into a temporary array
        for (int i = 1; i <= total; i++) {
            temp[i] = flights[i];
        }

        // Sort the temporary array according to priority
        heapsort(temp, total);

        // Save from highest priority to lowest priority
        for (int i = total; i >= 1; i--) {
            outFile << temp[i]->flightID << " ";

            saveTime(outFile, temp[i]->departuretime);
            outFile << " ";

            saveTime(outFile, temp[i]->arrivaltime);
            outFile << " ";

            saveTime(outFile, temp[i]->flightduration);
            outFile << " ";

            outFile << temp[i]->delayedminutes << " ";
            outFile << temp[i]->status << endl;
        }

        outFile.close();
    }

    void loadFromFile() {

        ifstream inFile(file);

        if (!inFile) {
            cout << "File could not be opened." << endl;
            return;
        }
        int id, departureHours, departureMinutes;
        int arrivalHours, arrivalMinutes;
        int durationHours, durationMinutes;
        int delay;
        char colon1, colon2, colon3;
        string status;

        while (inFile >> id >> departureHours >> colon1 >> departureMinutes >> arrivalHours >> colon2 >> arrivalMinutes
            >> durationHours >> colon3 >> durationMinutes >> delay >> status) {

            if (total >= 100) {
                break;
            }
            if (colon1 != ':' || colon2 != ':' || colon3 != ':') {
                cout << "Invalid time format in file." << endl;
                break;
            }
            if (searchflight(id) != nullptr) {
                continue;
            }
            record* temp = new record();
            temp->flightID = id;
            temp->departuretime = departureHours * 60 + departureMinutes;
            temp->arrivaltime = arrivalHours * 60 + arrivalMinutes;
            temp->flightduration = durationHours * 60 + durationMinutes;
            temp->delayedminutes = delay;
            temp->status = status;
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
            flights[++total] = temp;
            string s = temp->status;
            for (char& c : s) c = toupper(c);
            bst.insertFromRunway(id, temp->departuretime, temp->flightduration, 0, s, delay);
        }
        inFile.close();
        int heapsize;
        buildheap(flights, total, heapsize);
        cout << total << " flights loaded successfully." << endl;
    }

};

int main() {

    flightManagementSystem database;          // module 1 (BST)
    Runwaymanagementsystem runway(database);  // module 2 (heap)
    int choice, key;

    do {
        cout << "\n-- AIRPORT MANAGEMENT SYSTEM --\n"
            << "\n  A. Runway Management System (heaps) \n"
            << "1. Register Flight\n"
            << "2. View Next Flight\n"
            << "3. Clear Flight for Takeoff\n"
            << "4. Declare Emergency\n"
            << "5. Report Flight Delay\n"
            << "6. Display Departure Board\n"
            << "\n  B. Flight Management System (bst) \n"
            << "7. Search Flight\n"
            << "8. Display All Flight IDs\n"
            << "9. Show ETA\n"
            << "10. Find Cheapest Flight\n"
            << "11. Delete Flight\n"
            << "12. EXIT\n"
            << "Enter Your Choice: ";

        if (!(cin >> choice)) break;

        if (choice == 4 || choice == 5 || choice == 7 || choice == 9 || choice == 11) {
            cout << "Enter the Flight ID: ";
            cin >> key;
        }

        switch (choice) {
        case 1: runway.Register(); break;
        case 2: runway.viewnextflight(); break;
        case 3: runway.clearflight(); break;
        case 4: runway.declareEmergency(key); break;
        case 5: runway.reportdelay(key); break;
        case 6: runway.displaydepartureboard(); break;
        case 7: database.searchFlight(key); break;
        case 8: database.displayAllFlights(); break;
        case 9: database.showETA(key); break;
        case 10: database.cheapestFlight(); break;
        case 11:
            runway.removeFromHeap(key);   // remove from heap
            database.deleteFlight(key);   // remove from BST
            break;
        case 12: cout << "Exiting the program" << endl; break;
        default: cout << "Invalid Choice." << endl;
        }
    } while (choice != 12);

    return 0;
}