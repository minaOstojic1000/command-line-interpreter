#include "Format.h"

void Format::add(FormatElement* el) {
	if (!el) return;
	elements.push_back(el);
}
void Format::remove(FormatElement* el) {
	if (!el || elements.size() == 0) return;
	bool found = false;
	for (int i = 0; i < elements.size(); i++)
	{
		if (found)
			elements[i] = elements[i + 1];
		else if (elements[i] == el && i < elements.size() - 1)
		{
			found = true;
		}
	}
	if (found) elements.pop_back();
}