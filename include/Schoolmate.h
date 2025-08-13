#pragma once
#include "Person.h"

class Schoolmate : public Person
{
public:
	Schoolmate(string name, int gender, string phone, string mail, string qq, string school, int type);

	virtual void showInfo();

	string m_School;
};

