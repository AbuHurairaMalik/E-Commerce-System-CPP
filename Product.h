#pragma once
#ifndef PRODUCT_H
#define PRODUCT_H
#include<string>
using namespace std;

class Product {
protected:
	int ProductID, ProductQuantity;
	string ProductName, ProductCategory, SellerID;
	double ProductPrice;
public:
	//Constructor 
	Product(int ProductID, string ProductName, double ProductPrice, int ProductQuantity, string SellerID, string ProductCategory);
	Product(const Product& obj);//Copy Constructor 
	//Pure virtual Functions
	virtual void  displayDetails()const = 0;
	virtual void applyDiscount() = 0;
	virtual void SaveToFile(ostream & out)const = 0;//Each Drived class will ooverride this 
	//Overload << operator
	friend ostream& operator << (ostream& out, const Product* product);
	//Overload == operator
	virtual bool operator==(const Product& other) const {
		return this->ProductID == other.ProductID;
	}




	//Getter & Setter
	int GetProductID()const;
	int GetProductQuantity()const;
	string GetProductName()const;
	string GetProductCategory()const;
	string GetSellerID()const;
	double GetProductPrice()const;

	void SetProductID(int ID);
	void SetProductQuantity(int Quantity);
	void SetProductName(string name);
	void SetProductCategory(string SPC);
	void SetSellerID(string SID);
	void SetProductPrice(double price);

	static void LoadAllProducts(Product* product[], int& count);//C++ Does not allow Automatic Deserialization
	virtual Product* Creat_Deep_Copy()const = 0;



	virtual ~Product() {}
};
class  ElectronicsProduct :public Product {
private:
	int WarrantyMonths;
public:
	//constructor
	ElectronicsProduct(int ProductID, string ProductName , double ProductPrice , int ProductQuantity,  string SellerID, int warranty);
	ElectronicsProduct(const ElectronicsProduct& obj);//Copy Constructor

	//Getter & Setter
	void SetWarrantyMonths(int WM);
	int GetWarrantyMonths()const ;
	//Override 
	void SaveToFile(ostream& out)const;
	Product* Creat_Deep_Copy()const override;

	

    // In class ElectronicsProduct:
    bool operator==(const Product& other) const override {
        return this->GetProductID() == other.GetProductID();
    }
	

	void  displayDetails()const override;
	void applyDiscount()override;
	//Destrutor
	~ElectronicsProduct(){ }
};
class  BookProduct :public Product {
protected:
	string AuthorName;
public:
	//Constructor 
	BookProduct(int ProductID, string ProductName , double ProductPrice , int ProductQuantity , string SellerID, string AuthorName);
	//Copy Constructor
	BookProduct(const BookProduct & obj);
	//Getter& setter
	void SetAuthorName(string name);
	string GetAuthorName()const;
	//Override
	void SaveToFile(ostream& out)const;
	void  displayDetails()const override;
	void applyDiscount()override;
	Product* Creat_Deep_Copy()const override;

	

	~BookProduct(){ }
};
class  ClothingProduct :public Product {
protected:
	string Size;
public:
	//Constructor
	ClothingProduct(int ProductID, string ProductName, double ProductPrice, int ProductQuantity, string SellerID,string Size);
	//Copy Constructor 
	ClothingProduct(const ClothingProduct & obj);
	//Getter & Setter
	void SetSize(string size);
	string GetSize();
	//Override
	void SaveToFile(ostream& out)const;
	void  displayDetails()const override;
	void applyDiscount()override;
	Product* Creat_Deep_Copy()const override;

	


};


#endif // !PRODUCT_H
