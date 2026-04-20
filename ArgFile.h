#pragma once
#include "ArgumentIS.h"
#include "Filename.h"
#include "FileReader.h"

class ArgFile :public ArgumentIS, public Filename {
public:

	ArgFile(Filename*);

	// Creates an object of type ArgFile.
	static CLIElement* create(std::string);

	virtual Data* getInput() override;

	// Opens the file.
	void openFile();

	// Reads a line from the file.
	std::string readLine();

	// Closes the file.
	void closeFile();

	// Overriden. Returns EOF flag.
	virtual bool endOfStream() override;

	// Overriden. Clears EOF flag.
	virtual void clearErrorFlag() override;

protected:

	// Constructor: checks if there is file under given string and if so, creates new file-reader for that file access
	// otherwise - throws an exception.
	ArgFile(std::string, bool optional = true);

	// Checks if there is file under given string.
	virtual bool checkIfValid(std::string) override;

private:

	FileReader* fileReader;

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool ArgFile::registered = Creator::Register("argFile", (CLIElement* (*) (std::string)) & ArgFile::create);

inline CLIElement* ArgFile::create(std::string filename) {
	return new ArgFile(filename);
}

inline ArgFile::ArgFile(std::string filename, bool optional) : 
	ArgumentIS(filename, optional), Filename(filename), Argument(filename) {
	if (checkIfValid(filename)) {
		this->setName("argFile");
		this->fileReader = new FileReader(filename);
	}
	else
		throw;
}

inline ArgFile::ArgFile(Filename* fn) : 
	Argument(fn->getArgText()), ArgumentIS(fn->getArgText()), Filename(*fn) {
	if (checkIfValid(fn->getArgText())) {
		this->setName("argFile");
		this->fileReader = new FileReader(fn->getArgText());
	}
	else
		throw;
}

inline bool ArgFile::checkIfValid(std::string filename) {
	// DA LI TREBA DA SE ZAVRSAVA BELINOM?
	//if (filename.size() > 0 &&
	//	(filename[filename.size() - 1] == ' ' || filename[filename.size() - 1] == '\t'))
		return true;
	//return false;
}

inline bool ArgFile::endOfStream() { return this->fileReader->endOfStream(); }

inline void ArgFile::clearErrorFlag() { if (this->fileReader) fileReader->clearErrorFlag(); }