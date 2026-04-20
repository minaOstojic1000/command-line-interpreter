#pragma once
#include <string>
#include <variant>
#include <vector>
#include <map>
#include <span>

class CLIElement;

class Format;

class Option;

class Argument;

class Filename;

class Command;

using createFuncT = std::variant<CLIElement* (*)(char), CLIElement* (*)(std::string),
    CLIElement* (*)(), CLIElement* (*)(CLIElement*), CLIElement* (*)(CLIElement*, CLIElement*),
    CLIElement* (*)(bool), CLIElement* (*)(CLIElement*, std::string, std::string), 
    CLIElement* (*)(std::string, std::string)>;

class Creator {

public:

    // Construcor: creates Creator object.
    Creator();

    // Creates new 'building-pair' (name + create func) for each object that should be created by user's input
    // and inserts it in std::map structure if not already inserted. It is called by static variable in every class
    // that should self-register itself.
    static bool Register(const std::string& name, createFuncT func);

    // Accepts user's input as argument and creates objects based on it. If input not valid - throws exception.
    Command* takeCommand(const std::string&);

private:

    // used for forming exception info output
    static int errPosInc;

    static int maxErrInc;

    int errPos = 0;

    std::vector<std::string> overloadedOps = {"<", ">>", ">"};

    // Used for map operation's needs. If first string is less than second, returns true; otherwise - false.
    static bool myLess(const std::string&, const std::string&);

    // Map Compare structure. Redefines operator() to use myLess function.
    struct MyCompare {
        bool operator()(const std::string& ls, const std::string& rs) const {
            return myLess(ls, rs);
        }
    };

    // Returns the instance of std::map structure.
    static std::map<std::string, createFuncT, MyCompare>& elementsMap();

    static bool exists(const std::string& name);

    std::string cmdLine;

    // Searches by key and returns matching create function if found, 
    // otherwise throws an exception that indicates user's error.
    createFuncT findInMap(std::map<std::string, createFuncT, MyCompare>, const std::string& key);

    // Splits given string using characters that fulfill std::isspace condition as separating characters.
    std::vector<std::string> splitString(std::string, std::vector<int>&);

    // Creates format based on given option and argument pointers.
    Format* takeFormat(Option*, Argument*);

    Format* takeFormat(Option*, Argument*, std::string&, std::string&);

    // Creates format from scratch.
    Format* createFormatFS(const std::vector<int>&, std::span<std::string>);

    // Creates argument based on given string.
    Argument* takeArgument(std::string);

    // Creates option based on given string.
    Option* takeOption(std::string);

    // Creates filename based on given string.
    Filename* takeFilename(std::string);

    #pragma region createFunctions
       // Set of functions that creates CLIElement;
       // Each function finds and calls suitable create function, that is stored in elementsMap 
       // and provides needed parameters for creation.

    CLIElement* createElement(std::string);

    CLIElement* createElement(std::string, bool);
    
    CLIElement* createElement(std::string, std::string);

    CLIElement* createElement(std::string, CLIElement*);

    CLIElement* createElement(std::string, CLIElement*, CLIElement*);

    CLIElement* createElement(std::string, CLIElement*, std::string, std::string s2);

    CLIElement* createElement(std::string, std::string, std::string);

#pragma endregion

};

inline Creator::Creator() {}

inline int Creator::errPosInc = 0;

inline int Creator::maxErrInc = 0;

inline std::map<std::string, createFuncT, Creator::MyCompare>& Creator::elementsMap() {
    static std::map<std::string, createFuncT, MyCompare> map;
    return map;
}

inline bool Creator::exists(const std::string& name) {
    return elementsMap().find(name) != elementsMap().end();
}

inline bool Creator::Register(const std::string& name, createFuncT func) {
    std::map<std::string, createFuncT, MyCompare>& map = elementsMap();
    if (map.find(name) == map.end()) {
        map.emplace(name, func);
        return true;
    }
    return false;
}