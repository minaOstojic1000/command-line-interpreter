#pragma once
#include <filesystem>
#include "Argument.h"

class Filename : virtual public Argument {

public:

	// Creates an object of type Filename.
	static CLIElement* create(std::string);

	// Checks if File that should be created already exists.
	virtual bool alreadyExists();

protected:

	Filename(std::string);

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Filename::registered = Creator::Register("filename", (CLIElement * (*) (std::string)) & Filename::create);

inline Filename::Filename(std::string fileName) : Argument(fileName + ' ') {}

inline CLIElement* Filename::create(std::string fileName) {
	return new Filename(fileName);
}

inline bool Filename::alreadyExists() {
	return std::filesystem::exists(this->getArgText());
}