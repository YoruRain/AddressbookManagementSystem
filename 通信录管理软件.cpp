#include<iostream>
using namespace std;
#include "Addressbook.h"

int main()
{
	Addressbook abs;
	int choice = 0;
	while (true)
	{
		abs.Show_Menu();
		cout << "请输入您的选择(0 ~ 6)：";
		cin >> choice;
		switch (choice)
		{
		case 0:  //退出通信录
			abs.Exit_System();
			break;

		case 1:  //添加联系人
			abs.Add_Person();
			break;

		case 2:  //显示联系人
			abs.Show_Person();
			break;
		
		case 3:  //删除联系人
			abs.Del_Person();
			break;

		case 4:  //查找联系人
			abs.Find_Person();
			break;

		case 5:  //修改联系人
			abs.Mod_Person();
			break;

		case 6:  //清空联系人
			abs.Clean_File();
			break;
		default:
			cout << "您的输入有误！请重新输入" << endl;
			system("pause");
			system("cls");
			break;
		}
	}
	return 0;
}