#pragma once
#ifndef CART_H
#define CART_H
#include<iostream>
#include"Exceptions.h"
#include"process.h"
using namespace std;

template <typename T>
class Cart {
private:
	T items[100];
	int  Count;
public:
	Cart():Count(0) {};
	//For , Add item to Cart
	Cart<T>& operator+=(T item) {
		if (Count < 100) {
			items[Count++] = item;
		}
		else{
			throw CartFullException("Cart is full. Cannot add more items.");
		}
		return *this;
	}

	//Remove item from cart

	Cart<T>& operator-=(T item) {
		bool Found = false;
		for (int i = 0; i < Count; i++) {
			if (items[i] == item) {
				Found = true;
				for (int j = i; j < Count-1; j++) {
					items[j] = items[j + 1];//Shifting
				}
				
				Count--;
				items[Count] = nullptr;
				break;
			}
		}
		if (!Found)   throw ItemNotFoundException("Item not found in Cart. Cannot remove.");
		return *this;
	}

	

	//Display items of cart 

	friend ostream& operator <<(ostream& out, Cart<T>& cart) {
		out << "\n\t\t      Cart Contant " << endl;
		for (int i = 0; i < cart.Count; i++) {
			cart.items[i]->displayDetails();
			out << "\t\t      ----------------------" << endl;
		}
		return out;

	}

	


	int Get_Cart_item_Count()const { return Count; }
	T Get_Item(int index)const {
		if (index >= 0 && index < Count) { return items[index]; }
		else {
			throw InvalidCartIndex("Invalid cart index access!");
		}
		return nullptr;
	}


	void ClearCart() {
		for (int i = 0; i < Count; ++i) {
			delete items[i];   // Free memory for dynamically allocated products
			items[i] = nullptr;
		}
		Count = 0;
	}

};

#endif // 

