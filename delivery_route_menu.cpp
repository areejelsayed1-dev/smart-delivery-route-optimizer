#include <iostream>
using namespace std;

//constants
const int MAXL = 10;
const int MAXO = 10;
const double litersPerKm = 0.08;
const double fuelPrice = 20.0;

//global arrays
int numL, numO;
char names[MAXL][20];
int dist[MAXL][MAXL];
int orderPlace[MAXO];
int route[MAXO];
int bestRoute[MAXO];
int bestKm;

//sample data
void loadSample() {
    numL = 8;
    const char* sn[8] = {"Mosque", "Pharmacy", "School", "Market", "Hospital", "BusStation", "Bakery", "PostOffice"};
    int sd[8][8] = {
        {0, 2, 4, 3, 7, 6, 5, 8},
        {2, 0, 3, 4, 6, 7, 4, 7},
        {4, 3, 0, 5, 3, 8, 6, 4},
        {3, 4, 5, 0, 8, 3, 2, 9},
        {7, 6, 3, 8, 0, 9, 9, 2},
        {6, 7, 8, 3, 9, 0, 4, 10},
        {5, 4, 6, 2, 9, 4, 0, 11},
        {8, 7, 4, 9, 2, 10, 11, 0}};
    int so[8] = {1, 3, 6, 2, 7, 4, 5, 2};

    for (int i = 0; i < numL; i++) {
        int k = 0;
        while (sn[i][k] != '\0') {
            names[i][k] = sn[i][k];
            k++; }
        names[i][k] = '\0';
        for (int j = 0; j < numL; j++)
            dist[i][j] = sd[i][j]; }
    numO = 8;
    for (int i = 0; i < numO; i++)
        orderPlace[i] = so[i];
}

//enter new data
void readData() {
    cout << "\nHow many places (2-" << MAXL << ", place 0 is the shop)? ";
    cin >> numL;
    while (numL < 2 || numL > MAXL) {
        cout << "Enter a number from 2 to " << MAXL << ": ";
        cin >> numL; }

    cout << "Enter the names (one word each):\n";
    for (int i = 0; i < numL; i++) {
        cout << "Place " << i << ": ";
        cin >> names[i]; }

    cout << "Enter the distance in km between:\n";
    for (int i = 0; i < numL; i++) {
        dist[i][i] = 0;
        for (int j = i + 1; j < numL; j++) {
            cout << names[i] << " and " << names[j] << ": ";
            cin >> dist[i][j];
            dist[j][i] = dist[i][j]; } }

    cout << "How many orders (1-" << MAXO << ")? ";
    cin >> numO;
    while (numO < 1 || numO > MAXO) {
        cout << "Enter a number from 1 to " << MAXO << ": ";
        cin >> numO; }

    cout << "\nPlaces:\n";
    for (int i = 0; i < numL; i++)
        cout << i << " = " << names[i] << "\n";
    for (int i = 0; i < numO; i++) {
        cout << "Order " << i + 1 << " goes to place number: ";
        cin >> orderPlace[i];
        while (orderPlace[i] < 0 || orderPlace[i] >= numL) {
            cout << "Wrong number, try again: ";
            cin >> orderPlace[i]; } }
}

//functions
int routeLength() {
    int total = 0;
    int cur = 0;
    for (int i = 0; i < numO; i++) {
        total += dist[cur][orderPlace[route[i]]];
        cur = orderPlace[route[i]]; }
    total += dist[cur][0];
    return total;
}

void printRoute(int r[]) {
    cout << names[0];
    for (int i = 0; i < numO; i++)
        cout << " -> " << names[orderPlace[r[i]]] << "(#" << r[i] + 1 << ")";
    cout << " -> " << names[0] << "\n";
}

void findBest(int pos) {
    if (pos == numO) {
        int km = routeLength();
        if (km < bestKm) {
            bestKm = km;
            for (int i = 0; i < numO; i++)
                bestRoute[i] = route[i]; }
        return; }
    for (int i = pos; i < numO; i++) {
        int temp = route[pos];
        route[pos] = route[i];
        route[i] = temp;

        findBest(pos + 1);

        temp = route[pos];
        route[pos] = route[i];
        route[i] = temp; }
}

//main
int main() {
    cout << "Delivery Route Optimizer\n";
    cout << "1) Use sample data\n";
    cout << "2) Enter new data\n";
    cout << "Choose: ";
    int choice;
    cin >> choice;
    while (choice != 1 && choice != 2) {
        cout << "Please choose 1 or 2: ";
        cin >> choice; }

    if (choice == 1)
        loadSample();
    else
        readData();

    for (int i = 0; i < numO; i++) {
        route[i] = i;
        bestRoute[i] = i; }
    int firstKm = routeLength();
    bestKm = firstKm;

    cout << "\nOrders in arrival order:\n";
    printRoute(route);
    cout << "Distance: " << firstKm << " km\n";

    findBest(0);

    cout << "\nBest route:\n";
    printRoute(bestRoute);
    cout << "Distance: " << bestKm << " km (was " << firstKm << " km)\n";
    cout << "Fuel cost: " << firstKm * litersPerKm * fuelPrice << " EGP -> "
         << bestKm * litersPerKm * fuelPrice << " EGP\n";

    return 0;
}
