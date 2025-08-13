#pragma once
#include "Person.h"

class Colleague : public Person
{
public:
	Colleague(string name, int gender, string phone, string mail, string qq, string company, string post, int type);

	virtual void showInfo();

};

