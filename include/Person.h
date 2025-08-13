#pragma once
#include<iostream>
using namespace std;
#include<string>


class Person
{
public:

	virtual void showInfo() = 0;

	string m_Name;
	int m_Gender = 0;
	string m_Phone;
	string m_Mail;
	string m_QQ;
	int m_Type = 0;

	string m_Relation, m_School, m_Company, m_Post;  //Ãÿ ‚ Ù–‘

};
