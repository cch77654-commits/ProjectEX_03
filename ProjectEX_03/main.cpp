#include <iostream>
#include <algorithm>
#include "Inventory.h"
#include "Item.h"

using namespace std;

int main()
{
    Inventory<Item> inventory(10);

    int menu;

    while (true)
    {
        cout << endl;
        cout << "===== 인벤토리 메뉴 =====" << endl;
        cout << "1. 아이템 추가" << endl;
        cout << "2. 아이템 판매" << endl;
        cout << "3. 인벤토리 보기" << endl;
        cout << "4. 가격순 정렬" << endl;
        cout << "0. 종료" << endl;

        cout << "번호 입력: ";
        cin >> menu;

        switch (menu)
        {
        case 1:
        {
            string name;
            int price;

            cin.ignore();

            cout << "아이템 이름: ";
            getline(cin, name);

            cout << "아이템 가격: ";
            cin >> price;

            Item newItem(name, price);
            inventory.AddItem(newItem);

            break;
        }

        case 2:
        {
            int index;

            cout << "===== 인벤토리 =====" << endl;
            inventory.PrintAllItems();

            cout << "판매할 아이템 번호: ";
            cin >> index;

            inventory.RemoveItem(index - 1);

            break;
        }

        case 3:
        {
            cout << "===== 인벤토리 =====" << endl;
            inventory.PrintAllItems();

            break;
        }
        case 4:
        {
            inventory.SortItems();
            break;
        }

        case 0:
        {
            cout << "프로그램 종료" << endl;
            return 0;
        }

        default:
        {
            cout << "잘못된 입력입니다." << endl;
            break;
        }
        }
    }
}