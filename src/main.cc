/*Copyright (C) 2026, John Fischer
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <https://www.gnu.org/licenses/>.
*
*/

#include <iostream>
#include <stdexcept>
#include <string>

#include "spinchecker.hh"
#include "easyrandom.hh"
#include "argparser.hh"
#include "spinspinner.hh"

ap::argmap parseArguments(int argc, char* argv[])
{
    ap::parser p(argc, argv);
    p.add("-i",   "--input",                    "Input a spin code to be checked against spin rules");
    p.add("-l", "--level",                      "Spin level (numeric 0-4)");
    p.add("-t", "--type",                       "Type of spin (any, camel, sit, upright, layback, combo (adult bronze only: 2ft))");
    p.add("-n", "--number",                     "Number spins spun (between 1-1000)");
    p.add("-r", "--reverse",                    "Sets default direction to clockwise instead of counter-clockwise",                             ap::mode::BOOLEAN);
    p.add("-c", "--code",                       "Prints spin as code rather than human readable",                                               ap::mode::BOOLEAN);
    p.add("-b", "--normalize",                  "Reduces strange and awkward transitions, variations, and features",                            ap::mode::BOOLEAN);
    p.add("",   "--adult-junior-senior",        "Does nothing. Adult junior-senior now uses the standard ruleset (as of 2026-27 rules)",        ap::mode::BOOLEAN);
    p.add("",   "--adult-intermediate-novice",  "Modifies the spin logic so spin are in accordance with the adult intermediate-novice rules.",  ap::mode::BOOLEAN);
    p.add("",   "--adult-gold",                 "Modifies the spin logic so spin are in accordance with the adult gold rules.",                 ap::mode::BOOLEAN);
    p.add("",   "--adult-silver",               "Modifies the spin logic so spin are in accordance with the adult silver rules.",               ap::mode::BOOLEAN);
    p.add("",   "--adult-bronze",               "Modifies the spin logic so spin are in accordance with the adult bronze rules.",               ap::mode::BOOLEAN);

    ap::argmap argmap = p.parse();

    if (!argmap.parsed_successfully()) {
        std::cout << "Invalid arguments. Use -h flag for more information.\n";
        exit(1);
    }
    return argmap;
}

void validateInputs(ap::argmap& argmap)
{
    //check that input argument is exclusive with other arguments (except one ruleset (adult) argument)
    size_t numberOfAdultArguments = std::stoi(argmap["--adult-junior-senior"])+
        std::stoi(argmap["--adult-intermediate-novice"])+
        std::stoi(argmap["--adult-gold"])+
        std::stoi(argmap["--adult-silver"])+
        std::stoi(argmap["--adult-bronze"]);
    if(numberOfAdultArguments > 1)
    {
        std::cout << "Can only use one set of adult rules. Use -h flag for more information.\n";
        exit(1);
    }
    if(!argmap["--input"].empty() && argmap.activeArgCount()>(2+numberOfAdultArguments))
    {
        std::cerr << "Input argument can only be used alongside ruleset modifiying arguments." << std::endl;
        exit(1);
    }

    //check spin type
    bool spinTypeValid = false;
    std::vector<std::string> validSpinTypes;
    if(std::stoi(argmap["--adult-bronze"]))
        validSpinTypes = {"any","camel","sit","upright","layback","combo","2ft"};
    else
        validSpinTypes = {"any","camel","sit","upright","layback","combo"};
    if(argmap["--type"].empty())
    {
        argmap["--type"] = "any";
        spinTypeValid = true;
    }
    else
    {
        for(size_t i=0;i<validSpinTypes.size();i++)
        {
            if(argmap["--type"]==validSpinTypes.at(i))
                spinTypeValid = true;
        }
    }

    //check level argument
    bool levelValid = false;
    std::vector<std::string> validLevels;
    if(argmap["--type"] == "2ft")
        validLevels = {"0"};
    else if(std::stoi(argmap["--adult-gold"]))
        validLevels = {"0","1","2","3"};
    else if(std::stoi(argmap["--adult-silver"]))
        validLevels = {"0","1","2"};
    else if(std::stoi(argmap["--adult-bronze"]))
        validLevels = {"0","1"};
    else
        validLevels = {"0","1","2","3","4"};
    if(argmap["--level"].empty() || argmap["--level"]=="any")
    {
        argmap["--level"] = easyRandom::pickFromVector(validLevels);
        levelValid = true;
    }
    else
    {
        for(size_t i=0;i<validLevels.size();i++)
        {
            if(argmap["--level"]==validLevels.at(i))
                levelValid = true;
        }
    }

    //number of spins spun
    bool numberValid = false;
    try
    {
        if(argmap["--number"].empty())
        {
            argmap["--number"] = "1";
            numberValid = true;
        }
        else
        {
           int tempCheck = std::stoi(argmap["--number"]);
           if(tempCheck>0 && tempCheck<=1000)
               numberValid = true;
        }
    }
    catch (std::invalid_argument& e){}; //numberValid = false by default

    if(!spinTypeValid || !levelValid || !numberValid)
    {
        std::cout << "Invalid arguments. Use -h flag for more information.\n";
        exit(1);
    }
    return;
}
AdultRuleFlags setupAdultRuleFlags(ap::argmap& argmap)
{
    AdultRuleFlags adultRuleFlags = AdultRuleFlags();
    adultRuleFlags.intermediate_novice = std::stoi(argmap["--adult-intermediate-novice"]);
    adultRuleFlags.gold = std::stoi(argmap["--adult-gold"]);
    adultRuleFlags.silver = std::stoi(argmap["--adult-silver"]);
    adultRuleFlags.bronze = std::stoi(argmap["--adult-bronze"]);
    if(adultRuleFlags.intermediate_novice+
        adultRuleFlags.gold+
        adultRuleFlags.silver+
        adultRuleFlags.bronze>0)
        adultRuleFlags.active = true;
    return adultRuleFlags;
}
void runSpinChecker(ap::argmap& argmap)
{
    SpinChecker spinChecker = SpinChecker();
    Spin spinToCheck = Spin::toSpinFromCode(argmap["--input"]);
    spinChecker.checkSpin(spinToCheck, setupAdultRuleFlags(argmap));
    if(spinChecker.returnInfo->noValue)
        std::cout << "No Value" << "\n";
    else
        std::cout << "Verified Level: " << spinChecker.returnInfo->verifiedLevel << "\n";
    for(const auto& it : spinChecker.returnInfo->reasons)
    {
        std::cout << SpinChecker::reasonsList[it] << "\n";
    }
}
void runSpinSpinner(ap::argmap& argmap)
{
    SpinSpinner spinSpinnerObj = SpinSpinner(std::stoi(argmap["--reverse"]),std::stoi(argmap["--normalize"]),setupAdultRuleFlags(argmap));
    int spinLevel = std::stoi(argmap["--level"]); //if empty it will be set to 0 by validateInput()
    std::string spinType = argmap["--type"];
    int numberOfSpins = std::stoi(argmap["--number"]);
    for(int i=0;i<numberOfSpins;i++)
    {
        if(spinType=="any")
        {
            spinSpinnerObj.spin(spinLevel);
        }
        else if(spinType=="combo")
        {
            spinSpinnerObj.spin('k', spinLevel);
        }
        else
        {
            spinSpinnerObj.spin(spinType.c_str()[0], spinLevel);
        }
    }
    if(std::stoi(argmap["--code"]))
    {
        std::cout << spinSpinnerObj.spinHistoryToCode() << std::endl;
    }
    else
    {
        std::cout << spinSpinnerObj.spinHistoryPrettyPrint() << std::endl;
    }
    spinSpinnerObj.spinHistory.clear();
}
int main(int argc, char* argv[])
{
    ap::argmap argmap = parseArguments(argc, argv);

    validateInputs(argmap);

    if(!argmap["--input"].empty())
    {
        runSpinChecker(argmap);
    }
    else
    {
        runSpinSpinner(argmap);
    }

    return 0;
}
