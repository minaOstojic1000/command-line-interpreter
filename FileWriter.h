#pragma once
#include <fstream>
#include <string>
#include "StreamInterfaces.h"

class Data;

class FileWriter : virtual public IOutputStream {

public:

	// Creates FileWriter object.
	FileWriter(std::string, std::ios_base::openmode mode = std::ios::out);

	// Returns mode for openning the file.
	std::ios_base::openmode getOpenMode();

	// Sets mode for openning the file.
	void setOpenMode(std::ios_base::openmode);

	// Opens the file.
	void openFile();

	// Writes string in file.
	void writeLine(std::string);

	// Puts char in file.
	void putChar(char);

	// Writes given data in file.
	void acceptResult(Data*) override;

	// Closes the file.
	void closeFile();

	// Destroys FileWriter object - default.
	~FileWriter();

private:

	std::string fileName;

	std::ofstream outputStream;

	std::ios_base::openmode mode;
};

inline std::ios_base::openmode FileWriter::getOpenMode() { return mode; }

inline void FileWriter::setOpenMode(std::ios_base::openmode mode) { this->mode = mode; }