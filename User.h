#pragma once
#ifndef USER_H
#define USER_H
//#include<iostream>
#include<string>
#include"Product.h"
#include"Cart.h"
using namespace std;
class User {
protected:
	string UserName, Password;

public:

	User(string UserName, string Password);
	virtual void DisplayMenu() = 0;
	virtual string GetRole()const = 0;

	//Getter & Setter 
	void SetUserName();
	void SetUserPassword();
	string GetUserName();
	string GetPassword();



	virtual~User() {}
};
class Admin :public User {
public:
	Admin(string UserName, string Password);
	void DisplayMenu()override;
	string GetRole()const override;


	void ViewAllUser();
	void ApproveProducts();
	void ViewReports();


};
class Buyer :public User {
public:
	Buyer(string UserName, string Password);
	void DisplayMenu()override;
	string GetRole()const override;
	//Composition : Buyer has a Cart 
	Cart<Product*> cart;// What does this mean ?// also teach me its class
	
	void BrowseProducts();
	void AddToCart();
	void RemoveFromCart();
	void ViewCart();
	void Checkout();
	void ViewOrders(); 
	//Composition
	//Buyer has a Cart 
	//Order has a list of Product items

};

class Seller :public User {
private:
	string Seller_ID;

	

public:
	Seller(string UserName, string Password,string Seller_ID);
	void DisplayMenu()override;
	string GetRole()const override;

    
	string  Get_Seller_ID() {   return this->Seller_ID ; }
	

	void AddProduct();
	void SaveProduct(Product* product) const;
	
	void ViewProducts()const;
	void UpdateProduct();
	void DeleteProduct();
	void ViewOrders(); 


};



#endif // !USER_H
