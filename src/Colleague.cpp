#include"Colleague.h"

Colleague::Colleague(string name, int gender, string phone, string mail, string qq, string company, string post, int type)
{
	this->m_Name = name;
	this->m_Gender = gender;
	this->m_Phone = phone;
	this->m_Mail = mail;
	this->m_QQ = qq;
	this->m_Type = type;
	this->m_Company = company;
	this->m_Post = post;

	this->m_Relation = '0';
	this->m_School = '0';
}

void Colleague::showInfo()
{
	cout << "姓名：" << this->m_Name
		 << " 分组：同事"
		 << " 性别：" << (this->m_Gender == 1 ? "男" : "女")
		 << " 手机：" << this->m_Phone
		 << " 邮箱：" << this->m_Mail
		 << " QQ：" << this->m_QQ
		 << " 公司：" << this->m_Company
		 << " 职位：" << this->m_Post
		 << endl;
}