#include "Redirection.h"
#include "Command.h"

void Redirection::redirect(Command& cmd) {
	if (reInfo.size() == 0) return;
	if (reInfo.size() % 2 == 1)
		throw std::invalid_argument("Error: there is no name of the redirection file.");
	for (int i = 0; i < reInfo.size(); i += 2) {
		if (reInfo[i] == "<")
			cmd < reInfo[i + 1];
		else if (reInfo[i] == ">")
			cmd > reInfo[i + 1];
		else if (reInfo[i] == ">>")
			cmd >> reInfo[i + 1];
	}
}

void Redirection::splitByOLOperators() {
	firstOp = -1;
	for (std::string op : overloadedOps) {
		for (int i = 0; i < words.size(); i++) {
			int opPos = words[i].find(op);
			if (opPos != std::string::npos) {
				if (op == ">" && words[i] == ">>") continue;

				if (opPos + op.size() < words[i].size()) {
					words.insert(words.begin() + i + 1, words[i].substr(opPos + op.size()));
				}
				if (opPos > 0) {
					words.insert(words.begin() + i + 1, op);
					words[i] = words[i].substr(0, opPos);
					if (firstOp == -1 || i < firstOp) firstOp = i + 1;
				}
				else {
					words[i] = op;
					if (firstOp == -1 || i < firstOp) firstOp = i;
				}
			}
		}
	}
}