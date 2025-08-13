#pragma once
#include "Person.h"

class Family : public Person
{
public:
	Family(string name, int gender, string phone, string mail, string qq, string relation, int type);

	virtual void showInfo();

};
