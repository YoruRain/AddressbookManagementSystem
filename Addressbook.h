#pragma once
#include<iostream>
using namespace std;
#include "Addressbook.h"
#include<fstream>
#include "Person.h"
#include "Friend.h"
#include "Family.h"
#include "Schoolmate.h"
#include "Colleague.h"

class Addressbook
{
public:

	//构造函数
	Addressbook();

	//显示菜单
	void Show_Menu();

	//退出通信录
	void Exit_System();

	//记录联系人人数
	int m_PersonNum;

	//联系人数组指针
	Person** m_PersonArr;

	//添加联系人
	void Add_Person();

	//保存文件
	void save();

	//判断文件是否为空 标志
	bool m_FileIsEmpty;

	//统计通信录中人数
	int Get_PersonNum();

	//初始化联系人
	void Init_Person();

	//显示联系人
	void Show_Person();

	//判断联系人是否存在，若存在，返回联系人所在数组中的位置；否则返回-1
	int IsExist(string name);

	//判断所输入姓名在通信录中是否有重名现象，若有，返回1；否则返回-1
	int NameIsSame(string name);

	//删除确定联系人
	void Del_OnePerson(int index);

	//删除联系人
	void Del_Person();

	//查找联系人
	void Find_Person();

	//修改确定联系人
	void Mod_OnePerson(int index);

	//修改联系人
	void Mod_Person();

	//清空文件
	void Clean_File();

	//析构函数
	~Addressbook();

};
