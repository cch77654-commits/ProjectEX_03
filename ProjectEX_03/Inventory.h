#pragma once
#include <iostream>
#include <algorithm>
#include "Item.h"
using namespace std;

bool compareItemsByPrice(const Item& a, const Item& b);


template <typename T>
class Inventory
{

private:
	T* pItems_;
	int capacity_;
	int size_;

public:
	Inventory(int capacity = 10)
	{
		if (capacity <= 0)
		{
			capacity = 1;
		}
		capacity_ = capacity;
		size_ = 0;

		pItems_ = new T[capacity_];

	}
	Inventory(const Inventory<T>& other)
	{
		capacity_ = other.capacity_;
		size_ = other.size_;

		pItems_ = new T[capacity_];

		for (int i = 0; i < size_; i++)
		{
			pItems_[i] = other.pItems_[i];
		}
		cout << "인벤토리 복사 완료 ." << endl;
	}

	void Assign(const Inventory<T>& other)
	{
		if (this == &other)
		{
			return;
		}
		delete[] pItems_;

		capacity_ = other.capacity_;
		size_ = other.capacity_;

		pItems_ = new T[capacity_];

		for (int i = 0; i < size_; i++)
		{
			pItems_[i] = other.pItems_[i];
		}
		cout << "인벤토리 대입 완료" << endl;

	}

	~Inventory()
	{
		delete[] pItems_;
		pItems_ = nullptr;
	}

	void Resize(int newcapacity)
	{
		T* newItems = new T[newcapacity];
		int copySize = (size_ < newcapacity) ? size_ : newcapacity;

		for (int i = 0; i < size_; i++)
		{
			newItems[i] = pItems_[i];
		}

		delete[]pItems_;
		pItems_ = newItems;
		capacity_ = newcapacity;
		size_ = copySize;

		cout << "인벤토리 크기가 " << capacity_ << " 만큼 증가 ." << endl;
	}


	void AddItem(const T& item)
	{
		if (size_ >= capacity_)
		{
			Resize(capacity_ * 2);
		}
		pItems_[size_] = item;
		size_++;
	}

	void RemoveLastItem()
	{
		if (size_ <= 0)
		{
			cout << "인벤토리가 비어있습니다 . " << endl;
			return;
		}
		size_--;
	}

	int GetSize() const
	{
		return size_;
	}

	int GetCapacity() const
	{
		return capacity_;
	}

	void PrintAllItems() const
	{
		if (size_ == 0)
		{
			cout << "비어있음" << endl;
			return;
		}

		for (int i = 0; i < size_; i++)
		{
			cout << i + 1 << ". ";
			pItems_[i].PrintInfo();
		}
	}
	void RemoveItem(int index)
	{
		if (size_ == 0)
		{
			cout << "비어있음" << endl;
			return;
		}
		if (index < 0 || index >= size_)
		{
			cout << "잘못된 번호입니다. " << endl;
			return;
		}
		for (int i = index; i < size_; i++)
		{
			pItems_[i] = pItems_[i + 1];
		}
		size_--;
	}

	void SortItems()
	{
		sort(pItems_, pItems_ + size_, [](const T& a, const T& b)
			{
				return a.GetPrice() < b.GetPrice();
			});

		cout << "가격 기준 정렬 완료" << endl;
	}
};

