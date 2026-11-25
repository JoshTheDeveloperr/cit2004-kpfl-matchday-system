// SampleData.h
// Joshua - populates the league with made up data so we have something to showe.

#ifndef SAMPLEDATA_H
#define SAMPLEDATA_H

#include <iostream>
#include "FootballLeague.h"
#include "Merchandise.h"
#include "FoodItem.h"
#include "TaxCalculator.h"
using namespace std;

class SampleData {
private:
    // sells tickets and pays the total
    static void sellExact(FootballLeague& league, int fixtureId, int spectatorId, string category, int quantity) {
        double price = league.quoteTickets(fixtureId, category, quantity);
        double subtotal, gct, total;
        TaxCalculator::calculateBill(price, subtotal, gct, total);
        league.sellTickets(fixtureId, spectatorId, category, quantity, total);
    }

public:
    static void load(FootballLeague& league) {
        league.clearAll(); // start from an empty league

        // the League Commissioner
        league.setCommissioner(LeagueCommissioner(5001, "Marcia Bennett", 52, 'F', 2024));

        // 7 teams. 
        league.registerTeam(101, "Liguanea United", "St Andrew", 25);
        league.registerTeam(102, "Papine Rangers", "St Andrew", 25);
        league.registerTeam(103, "Harbour Point FC", "Kingston", 22);
        league.registerTeam(104, "Rockfort Athletic", "Kingston", 22);
        league.registerTeam(105, "Half Way Tree FC", "St Andrew", 20);
        league.registerTeam(106, "Downtown Strikers", "Kingston", 20);
        league.registerTeam(107, "Allman Town Wanderers", "Kingston", 20);
        for (int regNo = 101; regNo <= 105; regNo++) {
            league.getCommissioner().approveTeam(*league.getTeam(regNo));
        }
        league.getCommissioner().approveTeam(*league.getTeam(107));
        league.getCommissioner().suspendTeam(*league.getTeam(107));

        // players (team, id, name, age, gender, position, jersey number)
        league.addPlayer(101, 1001, "Andre Clarke", 24, 'M', "Goalkeeper", 1);
        league.addPlayer(101, 1002, "Jordan Whyte", 22, 'M', "Defender", 4);
        league.addPlayer(101, 1003, "Shane Reid", 26, 'M', "Midfielder", 8);
        league.addPlayer(101, 1004, "Damion Grant", 21, 'M', "Forward", 9);
        league.addPlayer(102, 1011, "Tevin Morgan", 27, 'M', "Goalkeeper", 1);
        league.addPlayer(102, 1012, "Rushane Ellis", 19, 'M', "Defender", 5);
        league.addPlayer(102, 1013, "Odane Campbell", 23, 'M', "Midfielder", 10);
        league.addPlayer(102, 1014, "Javaun Smith", 20, 'M', "Forward", 11);
        league.addPlayer(103, 1021, "Ricardo Palmer", 29, 'M', "Goalkeeper", 1);
        league.addPlayer(103, 1022, "Kevaughn Thomas", 24, 'M', "Defender", 3);
        league.addPlayer(103, 1023, "Marlon Pryce", 25, 'M', "Midfielder", 6);
        league.addPlayer(103, 1024, "Dwayne Edwards", 22, 'M', "Forward", 9);
        league.addPlayer(104, 1031, "Nicholas Bailey", 30, 'M', "Goalkeeper", 13);
        league.addPlayer(104, 1032, "Akeem Henry", 18, 'M', "Defender", 2);
        league.addPlayer(104, 1033, "Chevaughn Murray", 21, 'M', "Midfielder", 7);
        league.addPlayer(104, 1034, "Omari Hylton", 23, 'M', "Forward", 10);
        league.addPlayer(105, 1041, "Garfield Stewart", 28, 'M', "Goalkeeper", 1);
        league.addPlayer(105, 1042, "Leon Barrett", 26, 'M', "Defender", 4);
        league.addPlayer(105, 1043, "Jermaine Douglas", 24, 'M', "Midfielder", 8);
        league.addPlayer(105, 1044, "Tyreek Gordon", 17, 'M', "Forward", 9);
        league.addPlayer(106, 1051, "Delroy Miller", 25, 'M', "Goalkeeper", 1);
        league.addPlayer(106, 1052, "Kirk Johnson", 20, 'M', "Forward", 9);
        league.addPlayer(107, 1061, "Fabian Wright", 26, 'M', "Goalkeeper", 1);
        // this player gets added then released so we have a player with no team
        league.addPlayer(105, 1070, "Ackeem Bryan", 19, 'M', "Midfielder", 14);
        league.releasePlayer(105, 1070);

        // coaches
        league.addCoach(101, 2001, "Paul Davis", 48, 'M', "UEFA B Licence", "Head Coach");
        league.addCoach(101, 2002, "Sophia Williams", 35, 'F', "CONCACAF C Licence", "Fitness Coach");
        league.addCoach(102, 2011, "Wendell Hall", 51, 'M', "CONCACAF A Licence", "Head Coach");
        league.addCoach(103, 2021, "Marvin Ricketts", 44, 'M', "JFF Level 2", "Head Coach");
        league.addCoach(104, 2031, "Lorenzo Scott", 39, 'M', "UEFA B Licence", "Head Coach");
        league.addCoach(105, 2041, "Dahlia McKenzie", 42, 'F', "CONCACAF B Licence", "Head Coach");
        league.addCoach(106, 2051, "Trevor Spence", 55, 'M', "JFF Level 1", "Head Coach");
        league.addCoach(107, 2061, "Clive Murray", 47, 'M', "JFF Level 1", "Head Coach");

        // match officials. 3006 is set as not available
        league.registerOfficial(3001, "Dennis Thompson", 38, 'M', "Referee", "FIFA");
        league.registerOfficial(3002, "Karen Lewis", 33, 'F', "Assistant Referee", "National");
        league.registerOfficial(3003, "Michael Ennis", 41, 'M', "Assistant Referee", "National");
        league.registerOfficial(3004, "Janelle Brooks", 29, 'F', "Fourth Official", "Regional");
        league.registerOfficial(3005, "Courtney Gayle", 36, 'M', "Referee", "National");
        league.registerOfficial(3006, "Patrick Ruddock", 45, 'M', "Assistant Referee", "Regional");
        league.setOfficialAvailability(3006, false);

        // stadiums. stadium 3 only has 40 seats and stadium 4 is Unplayable
        league.registerStadium(1, "Kingston Central Stadium", "Arthur Wint Drive, Kingston", 6000, "Excellent", 1500.00);
        league.registerStadium(2, "Liguanea Sports Park", "Hope Road, St Andrew", 2500, "Good", 1000.00);
        league.registerStadium(3, "Rockfort Community Ground", "Windward Road, Kingston", 40, "Fair", 800.00);
        league.registerStadium(4, "Barbican Field", "Barbican Road, St Andrew", 1200, "Unplayable", 700.00);

        // spectators
        league.registerSpectator(4001, "Simone Taylor", 30, 'F');
        league.registerSpectator(4002, "Andrew Chin", 45, 'M');
        league.registerSpectator(4003, "Keisha Barnes", 22, 'F');
        league.registerSpectator(4004, "Ryan Mitchell", 35, 'M');

        // 7 fixtures. 1 to 4 already played, 5 to 7 still are to come
        league.createFixture(101, 102, 1, "2026-11-07", "15:00");
        league.createFixture(103, 104, 2, "2026-11-07", "15:00");
        league.createFixture(105, 101, 2, "2026-11-14", "15:00");
        league.createFixture(102, 103, 1, "2026-11-14", "19:00");
        league.createFixture(101, 103, 1, "2026-11-28", "15:00");
        league.createFixture(104, 105, 3, "2026-11-28", "15:00");
        league.createFixture(102, 104, 2, "2026-12-05", "15:00");

        // officials for the fixtures (fixture id, official id)
        league.assignOfficial(1, 3001);
        league.assignOfficial(1, 3002);
        league.assignOfficial(1, 3003);
        league.assignOfficial(1, 3004);
        league.assignOfficial(2, 3005);
        league.assignOfficial(3, 3001);
        league.assignOfficial(4, 3005);
        league.assignOfficial(5, 3001);
        league.assignOfficial(5, 3002);
        league.assignOfficial(6, 3005);

        // some ticket sales
        sellExact(league, 1, 4001, "General", 2);
        sellExact(league, 1, 4002, "VIP", 1);
        sellExact(league, 2, 4003, "General", 3);
        sellExact(league, 5, 4004, "VIP", 2);
        sellExact(league, 5, 4001, "General", 4);
        sellExact(league, 6, 4003, "General", 37); // will leave only 3 seats at Rockfort

        // results for the 4 played fixtures.
        league.recordResult(1, 2, 1);
        league.completeFixture(1);
        league.recordResult(2, 1, 1);
        league.completeFixture(2);
        league.recordResult(3, 0, 3);
        league.completeFixture(3);
        league.recordResult(4, 2, 2);
        league.completeFixture(4);

        // goals (player id, number of goals)
        league.creditGoals(1004, 4);   // Damion Grant: 2 in fixture 1, 2 in fixture 3
        league.creditGoals(1014, 2);   // Javaun Smith
        league.creditGoals(1003, 1);   // Shane Reid
        league.creditGoals(1013, 1);   // Odane Campbell
        league.creditGoals(1023, 1);   // Marlon Pryce
        league.creditGoals(1024, 2);   // Dwayne Edwards
        league.creditGoals(1034, 1);   // Omari Hylton

        // shop products = codes 1-5 are merchandise and then the 10-14 are food and drinks
        StadiumShop& shop = league.getShop();
        shop.addProduct(new Merchandise(1, "KPFL Home Jersey", 6500.00, 25, "Jersey", "L"));
        shop.addProduct(new Merchandise(2, "KPFL Away Jersey", 6500.00, 8, "Jersey", "M"));
        shop.addProduct(new Merchandise(3, "Team Flag", 1200.00, 40, "Flag", "One Size"));
        shop.addProduct(new Merchandise(4, "Supporters Scarf", 1800.00, 30, "Scarf", "One Size"));
        shop.addProduct(new Merchandise(5, "KPFL Cap", 2300.00, 15, "Cap", "One Size"));
        shop.addProduct(new FoodItem(10, "Beef Patty", 450.00, 100, false, "1 patty"));
        shop.addProduct(new FoodItem(11, "Jerk Chicken Box", 1500.00, 50, false, "1 box"));
        shop.addProduct(new FoodItem(12, "Bottled Water", 200.00, 120, true, "500 ml"));
        shop.addProduct(new FoodItem(13, "Fruit Punch", 350.00, 80, true, "330 ml"));
        shop.addProduct(new FoodItem(14, "Coconut Water", 400.00, 6, true, "350 ml"));

        // one sale already done: 2 patties and a water lol, paid with $1500
        shop.startTransaction();
        shop.addToCart(10, 2);
        shop.addToCart(12, 1);
        shop.checkout(1500.00, false);

        // print some stuff on the size of the sample data so we know what to expect
        cout << "Sample data loaded: " << league.getTeams().size() << " teams, "
             << league.getPlayers().size() << " players, " << league.getCoaches().size()
             << " coaches, " << league.getOfficials().size() << " officials, "
             << league.getStadiums().size() << " stadiums, " << league.getFixtures().size()
             << " fixtures, " << league.getTickets().size() << " tickets, "
             << shop.getInventory().size() << " products." << endl;
    }
};

#endif