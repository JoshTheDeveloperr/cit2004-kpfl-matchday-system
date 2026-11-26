# KPFL Match-Day Management System

Our group project for CIT2004 (Object Oriented Programming), Semester 1 2026/2027.

It's a C++ console program for the Kingston Premier Football League. You can register teams, add players and coaches, set up stadiums and fixtures, record results (the standings update by themselves), sell tickets and use the stadium shop. Everything is saved to files

## The group

| Member | Name | What they did |
|---|---|---|
| 1 | Yoanna | the league class and the menus |
| 2 | Samantha | teams, players and coaches |
| 3 | Michael | fixtures, stadiums and officials |
| 4 | Taviene | tickets and the shop |
| 5 | Joshua | saving/loading, reports, sample data and testing |

## How to run

You need a C++ compiler that does C++11 (we used g++ / MinGW on Windows).

## The data files

The program makes these in whatever folder you run it from:

- 10 text files (kpfl_teams.txt, kpfl_players.txt etc) which are the sequential files
- kpfl_products.dat which is the random access file for the shop products