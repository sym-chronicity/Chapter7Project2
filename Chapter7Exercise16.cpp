/*
 *
 * Code File Name: Chapter7Exercise16.cpp
 *
 * Programmer: Avery Ayers
 *
 * Due Date: 5/8/2026
 *
 * Requirements: Create a program that reads a file of baseball teams
 * and outputs the number of times a team of the user's choice has won
 * the World Series
 */


//////////////////// PSEUDOCODE //////////////////// 
/*
 * Greet user, and tell them how to use the program
 * Read Teams and put names into an array
 *     Create a  file object
 *     Read the names from it and start a new name each time white
 *         space is found
 *     Put those names into an array
 * Read WorldSeriesWinners.txt
 *      For each line, read the name and compare it to the
 *          names array. If the item matches a names array
 *          element, add it to the parallel array at the right index
 * Prompt user for input
 * Display their result
 */


#include <iostream>
#include <string>
/* Was trying to find a solution without vector but they all seemed
 * more complex than simply using the vector library
 */
#include <vector>
#include <fstream>

const char TEAMS_FILENAME[]= "Teams.txt";;
const char WINNERS_FILENAME[] = "WorldSeriesWinners.txt";

/* This function kept getting more elaborate. I would understand
 * if this is not the intended approach. I learned a lot about
 * vectors though.
 */
void readteams(const char* filename,
        std::vector<std::string>& names) {
    std::ifstream teams_file(filename);
    char c;
    std::string curr_string = "";
    /* This checks each to see if each character is valid.
     * if the character is not whitespace, it will be put
     * into the current string(curr_string). Once whitespace
     * is found, the current string is stored in the vector
     * and then cleared
     */
    do {
        c = teams_file.get();
        if(c == '\n') {
            if(!curr_string.empty()) {
                names.push_back(curr_string);
            }
            curr_string = "";
        } else {
            curr_string.push_back(c);
        }
    } while(!teams_file.eof());

    teams_file.close();
}

int count_wins(const char* team, const char* filename) {
    int matches = 0;
    std::ifstream winners_file(filename);
    std::string curr_string;
    char c;
    std::string team_name = team;

    do {
        c = winners_file.get();
        if(c == '\n') {
            if(!curr_string.empty() 
                && curr_string.c_str() == team_name) {
                matches += 1;
            }
            curr_string = "";
        } else {
            curr_string.push_back(c);
        }
    } while(!winners_file.eof());

    return matches;
}

int main() {

    std::vector<std::string> teams;
    // vector is passed as an argument and then initialized
    readteams(TEAMS_FILENAME, teams);

    std::cout << "Hello, this is a program for accesssing data about" << '\n'
              << " the World Series champions from the years 1903-2012." << '\n'
              << "Here's the list of teams" << '\n';
    for(std::string j : teams) {
        std::cout << j << '\n';
    }
    std::cout << "Pick one from the list, this app will tell you how many\n"
              << "times your selected team has won\n";
    bool in_list = false;

    std::string team;
    do{
        std::getline(std::cin, team, '\n');
        for(std::string e : teams) {
            if(team == e) {
                in_list = true;
            }
        }
        std::string team = "";
    }while(!in_list);
    
    int num_wins = count_wins(team.c_str(), WINNERS_FILENAME);
    std::cout << "In total, your selected team has won the world"
              << " series " << num_wins << " times.\n";
 }