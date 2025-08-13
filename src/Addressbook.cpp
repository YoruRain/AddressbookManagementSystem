#include "Addressbook.h"

//构造函数
Addressbook::Addressbook()
{
	//1、文件不存在
	ifstream ifs;
	ifs.open("联系人.txt", ios::in);

	if (!ifs.is_open())
	{
		this->m_PersonNum = 0;
		this->m_PersonArr = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//2、文件存在，但数据为空
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		this->m_PersonNum = 0;
		this->m_PersonArr = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//3、文件存在，且记录数据
	int num = this->Get_PersonNum();
	this->m_PersonNum = num;

	//开辟空间
	this->m_PersonArr = new Person * [this->m_PersonNum];

	//将文件中的数据存到数组中
	this->Init_Person();
}

//显示菜单
void Addressbook::Show_Menu()
{
	cout << "***************************" << endl;
	cout << "******欢迎使用通信录！*****" << endl;
	cout << "***************************" << endl;
	cout << "*****  1、添加联系人  *****" << endl;
	cout << "*****  2、显示联系人  *****" << endl;
	cout << "*****  3、删除联系人  *****" << endl;
	cout << "*****  4、查找联系人  *****" << endl;
	cout << "*****  5、修改联系人  *****" << endl;
	cout << "*****  6、清空联系人  *****" << endl;
	cout << "*****  0、退出通信录  *****" << endl;
	cout << "***************************" << endl;
}

//退出通信录
void Addressbook::Exit_System()
{
	cout << "欢迎下次使用！" << endl;
	system("pause");
	exit(0);
}

//添加联系人
void Addressbook::Add_Person()
{
	cout << "请输入添加联系人的数量：";
	int addNum = 0;  //保存用户的输入的添加人数
	cin >> addNum;

	if(addNum > 0)
	{
		int newSize = this->m_PersonNum + addNum;  //新空间人数 = 原有人数 + 新增人数

		//开辟新空间
		Person** newSpace = new Person * [newSize];

		//将原来空间下的数据拷贝至新空间下
		if (this->m_PersonArr != NULL)
		{
			for (int i = 0; i < this->m_PersonNum; i++)
			{
				newSpace[i] = this->m_PersonArr[i];
			}
		}

		//批量添加联系人
		for (int i = 0; i < addNum; i++)
		{
			string name, phone, mail, qq;
			int gender = 0, type = 0;

			cout << "请输入第" << i + 1 << "名联系人的类别：" << endl;
			while (true)
			{
				cout << "1 --- 好友" << endl;
				cout << "2 --- 亲人" << endl;
				cout << "3 --- 同学" << endl;
				cout << "4 --- 同事" << endl;

				cin >> type;
				if (type == 1 || type == 2 || type == 3 || type == 4)
				{
					cout << endl;
					break;
				}
				cout << "输入有误！请重新输入" << endl;
			}

			cout << "请输入第" << i + 1 << "名联系人姓名：";
			cin >> name;
			cout << endl;
			

				cout << "请输入第" << i + 1 << "名联系人性别：" << endl;
				while (true)
				{
				cout << "1 --- 男   2 --- 女" << endl;
				cin >> gender;
				if (gender == 1 || gender == 2)
				{
					cout << endl;
					break;
				}
				cout << "输入有误！请重新输入" << endl;
			}

			cout << "请输入第" << i + 1 << "名联系人手机号码：";
			cin >> phone;
			cout << endl;

			cout << "请输入第" << i + 1 << "名联系人邮箱：";
			cin >> mail;
			cout << endl;

			cout << "请输入第" << i + 1 << "名联系人QQ号码：";
			cin >> qq;
			cout << endl;

			Person* person = NULL;
			switch (type)
			{
			case 1:  //好友
				person = new Friend(name, gender, phone, mail, qq, type);
				break;

			case 2:  //亲人
			{
				string relation;
				cout << "请输入这名亲人与您的关系：";
				cin >> relation;
				person = new Family(name, gender, phone, mail, qq, relation, type);
				break;
			}

			case 3:  //同学
			{
				string school;
				cout << "请输入这名同学就读的学校：";
				cin >> school;
				person = new Schoolmate(name, gender, phone, mail, qq, school, type);
				break;
			}

			case 4:  //同事
			{
				string company, post;
				cout << "请输入这名同事所在的公司：";
				cin >> company;
				cout << endl;
				cout << "请输入这名同事的职位：";
				cin >> post;
				person = new Colleague(name, gender, phone, mail, qq, company, post, type);
				break;
			}
			}
			cout << endl;
			newSpace[this->m_PersonNum + i] = person;
		}

		//释放原有空间
		delete[]this->m_PersonArr;

		//更改新空间指向
		this->m_PersonArr = newSpace;

		//更新新的联系人人数
		this->m_PersonNum = newSize;

		//更新联系人不为空的标志
		this->m_FileIsEmpty = false;

		cout << "成功添加" << addNum << "名联系人！" << endl;

		//保存数据到文件中
		this->save();
	}
	else
	{
		cout << "输入有误！" << endl;
	}

	system("pause");
	system("cls");
}

//保存文件
void Addressbook::save()
{
	ofstream ofs;
	ofs.open("联系人.txt", ios::out);

	for (int i = 0; i < this->m_PersonNum; i++)
	{
		ofs << this->m_PersonArr[i]->m_Type << " "
			<< this->m_PersonArr[i]->m_Name << " "
			<< this->m_PersonArr[i]->m_Gender << " "
			<< this->m_PersonArr[i]->m_Phone << " "
			<< this->m_PersonArr[i]->m_Mail << " "
			<< this->m_PersonArr[i]->m_QQ << " "
			<< this->m_PersonArr[i]->m_Relation << " "
			<< this->m_PersonArr[i]->m_School << " "
			<< this->m_PersonArr[i]->m_Company << " "
			<< this->m_PersonArr[i]->m_Post << " "
			<< endl;
	}

	ofs.close();
}

//统计通信录中人数
int Addressbook::Get_PersonNum()
{
	ifstream ifs;
	ifs.open("联系人.txt", ios::in);

	string name, phone, mail, qq, relation, school, company, post;
	int gender, type;

	int num = 0;

	while (ifs >> type && ifs >> name && ifs >> gender && ifs >> phone && ifs >> mail && 
		   ifs >> qq && ifs >> relation && ifs >> school && ifs >> company && ifs >> post)
	{
		num++;
	}

	return num;
}

//初始化联系人
void Addressbook::Init_Person()
{
	ifstream ifs;
	ifs.open("联系人.txt", ios::in);

	string name, phone, mail, qq, relation, school, company, post;
	int gender, type;

	int index = 0;

	while (ifs >> type && ifs >> name && ifs >> gender && ifs >> phone && ifs >> mail &&
		   ifs >> qq && ifs >> relation && ifs >> school && ifs >> company && ifs >> post)
	{
		Person* person = NULL;

		if (type == 1)
		{
			person = new Friend(name, gender, phone, mail, qq, type);
		}
		else if (type == 2)
		{
			person = new Family(name, gender, phone, mail, qq, relation, type);
		}
		else if (type == 3)
		{
			person = new Schoolmate(name, gender, phone, mail, qq, school, type);
		}
		else if (type == 4)
		{
			person = new Colleague(name, gender, phone, mail, qq, company, post, type);
		}
		this->m_PersonArr[index] = person;
		index++;
	}
	ifs.close();
}

//显示联系人
void Addressbook::Show_Person()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "请选择显示方式：" << endl;
		cout << "1 --- 显示所有联系人" << endl;
		cout << "2 --- 按分组显示联系人" << endl;
		int select = 0;
		cin >> select;
		if (select == 1)
		{
			for (int i = 0; i < m_PersonNum; i++)
			{
				//利用多态调用程序接口
				this->m_PersonArr[i]->showInfo();
			}
		}
		else if (select == 2)
		{
			cout << "请选择要显示的分组：" << endl;
			cout << "1 --- 好友" << endl;
			cout << "2 --- 亲人" << endl;
			cout << "3 --- 同学" << endl;
			cout << "4 --- 同事" << endl;
			int select2;
			cin >> select2;
			if (select2 == 1 || select2 == 2 || select2 == 3 || select2 == 4)
			{
				int num = 0;
				for (int i = 0; i < this->m_PersonNum; i++)
				{
					if (this->m_PersonArr[i]->m_Type == select2)
					{
						this->m_PersonArr[i]->showInfo();
						num++;
					}
				}
				if (num == 0)
				{
					cout << "该分组中暂无联系人" << endl;
				}
			}
			else
			{
				cout << "输入有误！" << endl;
			}
		}
		else
		{
			cout << "输入有误！" << endl;

		}
	}
			system("pause");
			system("cls");
}

//判断联系人是否存在，若存在，返回联系人所在数组中的位置；若不存在，返回-1
int Addressbook::IsExist(string name)
{
	int index = -1;
	for (int i = 0; i < this->m_PersonNum; i++)
	{
		if (this->m_PersonArr[i]->m_Name == name)
		{
			index = i;
			break;
		}
	}
	return index;
}

//判断所输入姓名在通信录中是否有重名现象，若有，返回1；否则返回-1
int Addressbook::NameIsSame(string name)
{
	int num = 0;
	for (int i = 0; i < this->m_PersonNum; i++)
	{
		if (this->m_PersonArr[i]->m_Name == name)
		{
			num++;
		}
		if (num == 2)
		{
			return 1;
		}
	}
	return -1;
}

//删除确定联系人
void Addressbook::Del_OnePerson(int index)
{
	//数据前移
	for (int i = index; i < this->m_PersonNum - 1; i++)
	{
		this->m_PersonArr[i] = this->m_PersonArr[i + 1];
	}
	this->m_PersonNum--;  //更新数组中记录人员个数

	this->save();

	cout << "删除成功！" << endl;
}

//删除联系人
void Addressbook::Del_Person()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "请输入想要删除的联系人的姓名：";
		string name;
		cin >> name;

		int index = this->IsExist(name);

		if (index != -1)
		{
			if (this->NameIsSame(name) != 1)
			{
				cout << "该名联系人的信息如下：" << endl;
				this->m_PersonArr[index]->showInfo();
				cout << endl;
				cout << "是否确定删除？" << endl;
				cout << "1 ------------ 是" << endl;
				cout << "2 或其他键 --- 否" << endl;
				int select;
				cin >> select;
				if (select == 1)
				{
					this->Del_OnePerson(index);
				}
				else
				{
					cout << "已退出删除系统！" << endl;
					system("pause");
					system("cls");
					return;
				}
				
			}
			else
			{
				cout << "存在重名现象：" << endl;
				for (int i = 0; i < m_PersonNum; i++)
				{
					if (this->m_PersonArr[i]->m_Name == name)
					{
						cout << "编号：" << i << " ";
						m_PersonArr[i]->showInfo();
						cout << endl;
					}
				}
				cout << "请输入要删除的联系人的编号：";
				int id;
				while (true)
				{
					cin >> id;
					if (id >= this->m_PersonNum || this->m_PersonArr[id]->m_Name != name)
					{
						cout << "输入有误！请重新输入编号：";
						continue;
					}
					cout << "是否确定删除？" << endl;
					cout << "1 ------------ 是" << endl;
					cout << "2 或其他键 --- 否" << endl;
					int select;
					cin >> select;
					if (select == 1)
					{
						this->Del_OnePerson(id);
					}
					else
					{
						cout << "已退出删除系统！" << endl;
						system("pause");
						system("cls");
						return;
					}
					break;
				}
			}
		}
		else
		{
			cout << "删除失败，未找到该联系人" << endl;
		}
	}

	system("pause");
	system("cls");
}

//查找联系人
void Addressbook::Find_Person()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		string name;
		cout << "请输入要查找的联系人的姓名：";
		cin >> name;

		bool flag = false;  //默认未找到联系人

		for (int i = 0; i < m_PersonNum; i++)
		{
			if (this->m_PersonArr[i]->m_Name == name)
			{
				cout << "查找成功！联系人的信息如下：" << endl;
				this->m_PersonArr[i]->showInfo();
				cout << endl;
				flag = true;
			}
		}
		if (flag == false)
		{
			cout << "查找失败，查无此人！" << endl;
		}
	}

	system("pause");
	system("cls");
}

//修改确定联系人
void Addressbook::Mod_OnePerson(int index)
{
	while (true)
	{
		cout << "请输入要修改的项目：" << endl;
		cout << "1 --- 姓名   2 --- 性别" << endl;
		cout << "3 --- 手机号码   4 --- 邮箱" << endl;
		cout << "5 --- QQ号码   6 --- 类别" << endl;
		cout << "7 --- 其他特殊项目（关系、学校、公司、职位）" << endl;
		int select;
		cin >> select;
		if (select == 1)
		{
			string newName;
			cout << "请输入联系人的新姓名：";
			cin >> newName;
			this->m_PersonArr[index]->m_Name = newName;
		}
		else if (select == 2)
		{
			int newGender;
			cout << "请输入联系人的新性别：" << endl;
			while (true)
			{
				cout << "1 --- 男   2 --- 女" << endl;
				cin >> newGender;
				if (newGender == 1 || newGender == 2)
				{
					this->m_PersonArr[index]->m_Gender = newGender;
					break;
				}
				cout << "输入有误！请重新输入" << endl;
			}
		}
		else if (select == 3)
		{
			string newPhone;
			cout << "请输入联系人的新手机号码：";
			cin >> newPhone;
			this->m_PersonArr[index]->m_Phone = newPhone;
		}
		else if (select == 4)
		{
			string newMail;
			cout << "请输入联系人的新邮箱：";
			cin >> newMail;
			this->m_PersonArr[index]->m_Mail = newMail;
		}
		else if (select == 5)
		{
			string newQQ;
			cout << "请输入联系人的新QQ号码：";
			cin >> newQQ;
			this->m_PersonArr[index]->m_QQ = newQQ;
		}
		else if (select == 6)
		{
			int newType;
			Person* person = NULL;
			cout << "请输入联系人的新类别：" << endl;
			while (true)
			{
				cout << "1 --- 好友" << endl;
				cout << "2 --- 亲人" << endl;
				cout << "3 --- 同学" << endl;
				cout << "4 --- 同事" << endl;

				cin >> newType;
				if (newType == 1)
				{
					person = new Friend(this->m_PersonArr[index]->m_Name, this->m_PersonArr[index]->m_Gender, 
						                this->m_PersonArr[index]->m_Phone, this->m_PersonArr[index]->m_Mail, 
						                this->m_PersonArr[index]->m_QQ, newType);
					this->m_PersonArr[index] = person;
					break;
				}
				else if (newType == 2)
				{
					cout << "请输入现在您与该亲人的关系：";
					string relation;
					cin >> relation;
					person = new Family(this->m_PersonArr[index]->m_Name, this->m_PersonArr[index]->m_Gender,
						                this->m_PersonArr[index]->m_Phone, this->m_PersonArr[index]->m_Mail,
						                this->m_PersonArr[index]->m_QQ, relation, newType);
					this->m_PersonArr[index] = person;
					break;
				}
				else if (newType == 3)
				{
					cout << "请输入该同学的学校：";
					string school;
					cin >> school;
					person = new Schoolmate(this->m_PersonArr[index]->m_Name, this->m_PersonArr[index]->m_Gender,
						                    this->m_PersonArr[index]->m_Phone, this->m_PersonArr[index]->m_Mail,
						                    this->m_PersonArr[index]->m_QQ, school, newType);
					this->m_PersonArr[index] = person;
					break;
				}
				else if (newType == 4)
				{
					cout << "请输入该同事所在公司：";
					string company;
					cin >> company;
					cout << endl;
					cout << "请输入该同事的职位：";
					string post;
					cin >> post;
					person = new Colleague(this->m_PersonArr[index]->m_Name, this->m_PersonArr[index]->m_Gender,
						                   this->m_PersonArr[index]->m_Phone, this->m_PersonArr[index]->m_Mail,
						                   this->m_PersonArr[index]->m_QQ, company, post, newType);
					this->m_PersonArr[index] = person;
					break;
				}
				cout << "输入有误！请重新输入" << endl;
			}
		}
		else if (select == 7)
		{
			if (this->m_PersonArr[index]->m_Type == 1)
			{
				cout << "该类别无特殊项目" << endl;
			}
			else if (this->m_PersonArr[index]->m_Type == 2)
			{
				string newRelation;
				cout << "请输入联系人的新关系：";
				cin >> newRelation;
				this->m_PersonArr[index]->m_Relation = newRelation;

			}
			else if (this->m_PersonArr[index]->m_Type == 3)
			{
				string newSchool;
				cout << "请输入联系人的新学校：";
				cin >> newSchool;
				this->m_PersonArr[index]->m_School = newSchool;
			}
			else if (this->m_PersonArr[index]->m_Type == 4)
			{
				string newCompany, newPost;
				cout << "请输入联系人的新公司：";
				cin >> newCompany;
				this->m_PersonArr[index]->m_Company = newCompany;
				cout << endl;
				cout << "请输入联系人的新职位：";
				cin >> newPost;
				this->m_PersonArr[index]->m_Post = newPost;
			}
		}
		cout << "修改成功！联系人的新信息如下：" << endl;
		this->m_PersonArr[index]->showInfo();
		cout << endl;
		this->save();
		cout << "是否继续修改该联系人的其他信息？" << endl;
		cout << "1 --- 是   2 --- 否" << endl;
		int select2;
		cin >> select2;
		if (select2 == 1)
		{
			continue;
		}
		else
		{
			cout << "已退出修改系统！" << endl;
			break;
		}
	}
}

//修改联系人
void Addressbook::Mod_Person()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "请输入想要修改的联系人的姓名：";
		string name;
		cin >> name;

		int index = this->IsExist(name);

		if (index != -1)
		{
			if (this->NameIsSame(name) != 1)
			{
				cout << "查找成功！联系人的信息如下：" << endl;
				this->m_PersonArr[index]->showInfo();
				cout << endl;
				this->Mod_OnePerson(index);
			}
			else
			{
				cout << "存在重名现象：" << endl;
				for (int i = 0; i < m_PersonNum; i++)
				{
					if (this->m_PersonArr[i]->m_Name == name)
					{
						cout << "编号：" << i << " ";
						m_PersonArr[i]->showInfo();
						cout << endl;
					}
				}
				cout << "请输入要修改的联系人的编号：";
				int id;
				while (true)
				{
					cin >> id;
					if (id >= this->m_PersonNum || this->m_PersonArr[id]->m_Name != name)
					{
						cout << "输入有误！请重新输入编号：";
						continue;
					}
					this->Mod_OnePerson(id);
					break;
				}
			}
		}
		else
		{
			cout << "修改失败，未找到该联系人" << endl;
		}
	}

	system("pause");
	system("cls");
}

//清空文件
void Addressbook::Clean_File()
{
	cout << "是否确定清空所有联系人？该操作无法撤销！" << endl;
	cout << "1 --- 是" << endl;
	cout << "2 --- 否" << endl;

	int select = 0;
	cin >> select;

	if (select == 1)
	{
		ofstream ofs("联系人.txt", ios::trunc);
		ofs.close();

		if (this->m_PersonArr != NULL)
		{
			for (int i = 0; i < this->m_PersonNum; i++)
			{
				delete this->m_PersonArr[i];
				this->m_PersonArr[i] = NULL;
			}

			delete[]this->m_PersonArr;
			this->m_PersonArr = NULL;
			this->m_PersonNum = 0;
			this->m_FileIsEmpty = true;
		}

		cout << "清空成功！" << endl;
	}
	else
	{
		cout << "已退出清空系统！" << endl;
	}
	system("pause");
	system("cls");
}

//析构函数
Addressbook::~Addressbook()
{
	if (this->m_PersonArr != NULL)
	{
		for (int i = 0; i < this->m_PersonNum; i++)
		{
			if (this->m_PersonArr[i] != NULL)
			{
				delete this->m_PersonArr[i];
			}
		}
		delete[]this->m_PersonArr;
		this->m_PersonArr = NULL;
	}
}

