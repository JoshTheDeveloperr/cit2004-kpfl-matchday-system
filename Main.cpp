// main.cpp
// Kingston Premier Football League (KPFL) Match-Day Management System
// CIT2004 Object Oriented Programming group project, Semester 1 2026/2027
// Group: Yoanna (Member 1), Samantha (Member 2), Michael (Member 3), Taviene (Member 4), Joshua (Member 5)


#include <iostream>
#include "FootballLeague.h"
#include "DataManager.h"
#include "LeagueMenu.h"
using namespace std;

int main() {
    FootballLeague league("Kingston Premier Football League");
    DataManager data;

    cout << "Loading saved data..." << endl;
    data.loadAll(league);

    LeagueMenu menu(league, data);
    menu.run();
    return 0;
}
