#pragma once
#include "Person.h"

class Friend: public Person
{
public:
	Friend(string name, int gender, string phone, string mail, string qq, int type);

	virtual void showInfo();
};
