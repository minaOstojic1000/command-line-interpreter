#pragma once

class WWParams;

// Interface for getting aditional parameters of format.
class IWW {
public:
	virtual WWParams* getWWParams() = 0;
};
