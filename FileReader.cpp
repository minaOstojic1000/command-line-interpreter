#include <filesystem>
#include "FileReader.h"
#include "Data.h"

FileReader::FileReader(std::string fileName, std::ios_base::openmode mode): 
	fileName(fileName), mode(mode) {
	inputStream = std::ifstream(fileName, mode);
	if (!inputStream) throw std::invalid_argument(std::format("Error: file \'{}\' not found.", fileName));
}

void FileReader::openFile() {
	try {
		inputStream.close();
		inputStream.open(fileName, mode);
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}

std::string FileReader::readLine() {
	std::string str = "";
	if (inputStream.is_open()) {
		eof = false;
		if (!std::getline(inputStream, str, '\n'))
		{
			if(!inputStream.eof())
				throw
				std::exception("FileReader system error: unknown exception occured in input.");
		}
		else
		{
			if(!inputStream.eof()) {
				str += '\n';
			}
		}
		if (inputStream.eof()) eof = true;
	}
	return str;
}

Data* FileReader::getInput() {
	openFile();
	std::string line, input;
	while (!endOfStream()) {
		line = readLine();
		input += line;
	}
	clearErrorFlag();
	closeFile();
	return new Data(input);
}

void FileReader::closeFile() {
	try {
		inputStream.close();
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}

FileReader::~FileReader() {
	try {
		inputStream.close();
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}