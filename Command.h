#pragma once

#include "CLIElement.h"

class IInputStream;

class IOutputStream;

class Data;

class Format;

class FileReader;

class FileWriter;

class Command : public CLIElement {

public:

	// Returns Command's Format.
	Format* getFormat();

	// Returns Command's InputStream.
	IInputStream* getInputStream();

	// Returns Command's OutputStream.
	IOutputStream* getOutputStream();

	// Sets Command's InputStream.
	void setInputStream(IInputStream*);

	// Sets Command's OutputStream.
	void setOutputStream(IOutputStream*);

	// Executes the Command's task. To be overriden.
	virtual void process() = 0;

	// Provides easier redirection of Command's InputStream. Given parameter represents input file name.
	void operator < (std::string);

	// Provides easier redirection of Command's OutputStream. Given parameter represents output file name.
	// File openning mode is default.
	void operator > (std::string);

	// Provides easier redirection of Command's OutputStream. Given parameter represents output file name.
	// File openning mode is append.
	void operator >> (std::string);

protected:
	
	Command(Format*);

	Command(Format*, IOutputStream* outputStr);

	// if there's no inputStr defined in format, it is defined by construcor arg;
	Command(Format*, IInputStream* inputStr, IOutputStream* outputStr = nullptr);

	virtual Data* getResult();

	virtual void setResult(Data*);

	virtual Data* getInputData();

	virtual void setInputData(Data*);

	virtual void acceptInput();

	virtual void sendResult();

private:

	Format* cmdFormat;

	IInputStream* inputStr = nullptr;

	IOutputStream* outputStr = nullptr;

	Data* inputData = nullptr;

	Data* result = nullptr;

};

inline Format* Command::getFormat() { return cmdFormat; }

inline IInputStream* Command::getInputStream() { return inputStr; }

inline IOutputStream* Command::getOutputStream() { return outputStr; }

inline void Command::setInputStream(IInputStream* inputStr) { if (inputStr) this->inputStr = inputStr; }

inline void Command::setOutputStream(IOutputStream* outputStr) { if (outputStr) this->outputStr = outputStr; }

inline Data* Command::getResult() { return result; }

inline void Command::setResult(Data* result) { this->result = result; }

inline Data* Command::getInputData() { return inputData; }

inline void Command::setInputData(Data* inputData) { this->inputData = inputData; }

