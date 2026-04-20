#pragma once

#include <iostream>
#include <string>
#include "StreamInterfaces.h"

class Console : virtual public IInputStream, virtual public IOutputStream {
public:

	// Singleton DP. Returns the only instance of Console object, that manipulates with device's console.
	static Console* Instance();

	// Reades line from console.
	std::string readLine();

	// Writes line in console.
	void writeLine(std::string);

	// Puts char on console.
	void putChar(char);

	// Returns End Of Stream flag
	virtual bool endOfStream() override;

	// Clears End Of Stream flag(CTRL + C);
	virtual void clearErrorFlag() override;

	// Reads console input and returns it as Data object.
	virtual Data* getInput() override;

	// Prints given data on console.
	virtual void acceptResult(Data*) override;

private:

	Console();

	bool eof = false;
};

inline Console* Console::Instance() {
	static Console instance;
	return &instance;
}

inline Console::Console() {}

inline void Console::writeLine(std::string line) { std::cout << line; }

inline void Console::putChar(char ch) { std::putchar(ch); }
 
inline bool Console::endOfStream() { return eof; }

inline void Console::clearErrorFlag() { std::cin.clear(); }
