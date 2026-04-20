#pragma once

class Data;

// InputStream Interface
// lists functions that are obligated to be redefined for the purpose of class being used as command's input stream
class IInputStream {

public:

	virtual Data* getInput() = 0;

	virtual bool endOfStream() = 0;

	virtual void clearErrorFlag() = 0;
};

// OutputStream Interface
// lists functions that are obligated to be redefined for the purpose of class being used as command's output stream
class IOutputStream {

public:

	virtual void acceptResult(Data*) = 0;

};