#pragma once
#include <fstream>
#include <string>
#include "StreamInterfaces.h"

class FileReader : virtual public IInputStream {

public:

	// Creates FileReader object.
	FileReader(std::string, std::ios_base::openmode mode = std::ios::in);

	// Returns mode for openning the file.
	std::ios_base::openmode getOpenMode();

	// Sets mode for openning the file.
	void setOpenMode(std::ios_base::openmode);

	// Opens the file.
	void openFile();

	// Reads and returns one line from file.
	std::string readLine();

	// Reads all lines from file and returns them as Data object.
	virtual Data* getInput() override;

	// Returns EOF flag.
	virtual bool endOfStream() override;

	// Clears EOF flag.
	virtual void clearErrorFlag() override;

	// Closes the file.
	void closeFile();

	// Destroys FileReader object - default.
	~FileReader();

private:

	std::string fileName;

	std::ifstream inputStream;

	std::ios_base::openmode mode;

	bool eof = false;
};

inline bool FileReader::endOfStream() { return eof; }

inline void FileReader::clearErrorFlag() { inputStream.clear(); }

inline std::ios_base::openmode FileReader::getOpenMode() { return mode; }

inline void FileReader::setOpenMode(std::ios_base::openmode mode) { this->mode = mode; }
