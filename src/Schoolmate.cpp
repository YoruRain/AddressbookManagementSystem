#include"Schoolmate.h"

Schoolmate::Schoolmate(string name, int gender, string phone, string mail, string qq, string school, int type)
{
	this->m_Name = name;
	this->m_Gender = gender;
	this->m_Phone = phone;
	this->m_Mail = mail;
	this->m_QQ = qq;
	this->m_Type = type;
	this->m_School = school;

	this->m_Company = '0';
	this->m_Post = '0';
	this->m_Relation = '0';

}

void Schoolmate::showInfo()
{
	cout << "姓名：" << this->m_Name
		<< " 分组：同学"
		<< " 性别：" << (this->m_Gender == 1 ? "男" : "女")
		<< " 手机：" << this->m_Phone
		<< " 邮箱：" << this->m_Mail
		<< " QQ：" << this->m_QQ
		<< " 学校：" << this->m_School
		<< endl;
}