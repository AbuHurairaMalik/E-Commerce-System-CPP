#include"Product.h"
#include"Exceptions.h"
#include<fstream>
#include<iostream>
#include<sstream>
using namespace std;

///////////////////////////////////[Product]////////////////////////////////

//Constructor
Product::Product(int ProductID=0, string ProductName="Unknown", double ProductPrice=0.0, int ProductQuantity=0, string SellerID= "Unknown", string ProductCategory= "Unknown") :
	ProductID(ProductID), ProductQuantity(ProductQuantity), ProductPrice(ProductPrice),
    ProductName(ProductName), ProductCategory(ProductCategory), SellerID(SellerID) {  }

Product::Product(const Product& obj) {//Copy Constructor

	this->ProductID = obj.ProductID;
	this->ProductName = obj.ProductName;
	this->ProductPrice = obj.ProductPrice;
	this->ProductQuantity = obj.ProductQuantity;
	this->SellerID = obj.SellerID;
	this->ProductCategory = obj.ProductCategory;

}
//Getter & Setter

int Product::GetProductID()const { return this->ProductID; }

int Product::GetProductQuantity()const { return this->ProductQuantity; }

string  Product::GetProductName()const { return this->ProductName; }

string Product::GetProductCategory()const { return this->ProductCategory; }

string Product::GetSellerID()const { return this->SellerID; }

double Product::GetProductPrice()const { return this->ProductPrice; }


void Product::SetProductQuantity(int Quantity) {
	//try {
		if (Quantity < 0) {
			throw InvalidProductQuantity("Product quantity cannot be negative!");
		}
	//}
	/*catch (InvalidProductQuantity &e) {
		cout << "\t\t    " << e.what() << endl;
	}*/

	this->ProductQuantity = Quantity;
}


void Product::SetProductID(int ID) { this->ProductID = ID; }

void Product::SetProductName(string name) { this->ProductName = name; }

void Product::SetProductCategory(string SPC) { this->ProductCategory = SPC; }

void Product::SetSellerID(string SID) { this->SellerID = SID; }


void Product::SetProductPrice(double price) { 
	//try {
		if (price < 0) {
			throw InvalidProductPrice("Cannot set a negative price.");
		}
	//}
	//catch (InvalidProductPrice &e) {
	//	cout << "\t\t    " << e.what() << endl;
	//}

	this->ProductPrice = price;

}

// Overload << operator
 ostream& operator << (ostream& out, const Product* product) {
	if (product) {
		product->SaveToFile(out);
	}
	else {
		out << "\t\t      Product is null!" << endl;
	}
	return out;
 }


 void Product::LoadAllProducts(Product* products[], int& count) {


	 ifstream From_File("ProductInventory.txt");// This File is not opening but , why 

	 try {
		 if (!From_File.is_open()) {
			 throw FileOpenException("Cannot open [ProductInventory.txt] for reading!");
			
		 }
	 }
	 catch (FileOpenException& e) {
		 cout << "\t\t     " << e.what() << endl;
		 return;
	 }



	 string line;
	 count = 0;

	 while (getline(From_File, line)) {
		 istringstream ss(line); // stream to parse each line
		 string type, name, sellerId, author, size;
		 int id, quantity, warranty;
		 double price;

		 getline(ss, type, ',');
		 ss >> id;
		 ss.ignore();
		 getline(ss, name, ',');
		 ss >> price;
		 ss.ignore();
		 ss >> quantity;
		 ss.ignore();
		 getline(ss, sellerId, ',');

		 if (type == "ElectronicsProduct") {
			 ss >> warranty;
			 products[count++] = new ElectronicsProduct(id, name, price, quantity, "    ", warranty);
		 }
		 else if (type == "BookProduct") {
			 getline(ss, author);
			 products[count++] = new BookProduct(id, name, price, quantity, "    ", author);
		 }
		 else if (type == "ClothingProduct") {
			 getline(ss, size);
			 products[count++] = new ClothingProduct(id, name, price, quantity, "    ", size);
		 }
	 }

	 From_File.close();
	 if (count > 0) {
		 cout << "\t\t      Total " << count << " Products Loaded Successfully!" << endl;
	 }
	 

 }


///////////////////////////////////[ElectronicsProduct]////////////////////////////////


//Constructor
ElectronicsProduct::ElectronicsProduct(int ProductID = 0, string ProductName = "Unknown", double ProductPrice = 0, int ProductQuantity = 0, string SellerID = "Unknown", int warranty = 0):
Product(ProductID, ProductName, ProductPrice, ProductQuantity,  SellerID), WarrantyMonths(warranty) {  }
//Copy Constructor
ElectronicsProduct::ElectronicsProduct(const ElectronicsProduct& obj):
Product(obj), WarrantyMonths(obj.WarrantyMonths){}

//Getter&Setter
void ElectronicsProduct::SetWarrantyMonths(int WM) { this->WarrantyMonths = WM; }
int ElectronicsProduct::GetWarrantyMonths()const { return this->WarrantyMonths; }
//Override 
void  ElectronicsProduct::displayDetails()const {
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      |-[Electronic Product Details]-|" << endl;
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      * Device Name       : " << this->ProductName << endl;
	cout << "\t\t      * Device ID         : " << this->ProductID << endl;
	cout << "\t\t      * Device Price      : " << this->ProductPrice << " Rs." << endl;
	cout << "\t\t      * Device Quantity   : " << this->ProductQuantity << endl;
	cout << "\t\t      * Device Warranty   : " << this->WarrantyMonths<< " Months " << endl;

}

void ElectronicsProduct::SaveToFile(ostream& out)const {
	out << "ElectronicsProduct"<<","<< ProductID << "," << ProductName << "," << ProductPrice << ","
		<< ProductQuantity << "," << SellerID << "," << WarrantyMonths << "\n";
}

void  ElectronicsProduct::applyDiscount() {  this->ProductPrice *= 0.90;  }//10% off


Product* ElectronicsProduct::Creat_Deep_Copy()const { return new ElectronicsProduct(*this); }//Use Copy constructor 

///////////////////////////////////[Book Product]////////////////////////////////

//Constructor
BookProduct::BookProduct(int ProductID = 0, string ProductName = "Unknown", double ProductPrice = 0.0, int ProductQuantity = 0, string SellerID = "Unknown", string AuthorName = "Unknown"):
	Product(ProductID, ProductName, ProductPrice, ProductQuantity, SellerID), AuthorName(AuthorName){  }
//Copy Constructor 
BookProduct::BookProduct(const BookProduct & obj):Product(obj), AuthorName(obj.AuthorName){}

//Getter & Setter
void BookProduct::SetAuthorName(string name) { this->AuthorName = name; }
string BookProduct::GetAuthorName()const { return this->AuthorName; }
//override
void BookProduct::displayDetails()const {
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      |----[Book Product Details]----|" << endl;
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      * Book Name     : " << this->ProductName << endl;
	cout << "\t\t      * Author Name   : " << this->AuthorName << endl;
	cout << "\t\t      * Book ID       : " << this->ProductID << endl;
	cout << "\t\t      * Book Price    : " << this->ProductPrice <<" Rs." << endl;
	cout << "\t\t      * Book Quantity : " << this->ProductQuantity << endl;
}

void BookProduct::SaveToFile(ostream& out)const {
	out << "BookProduct"<<"," << ProductID << "," << ProductName << "," << ProductPrice << ","
		<< ProductQuantity << "," << SellerID << "," << AuthorName << "\n";
}

void BookProduct::applyDiscount() { this->ProductPrice *= 0.80; }//20% off

Product* BookProduct::Creat_Deep_Copy()const { return new BookProduct(*this); }//Use Copy constructor 

///////////////////////////////////[Clothing Product]////////////////////////////////


//Constructor
ClothingProduct::ClothingProduct(int ProductID, string ProductName, double ProductPrice, int ProductQuantity, string SellerID, string Size):
  Product(ProductID, ProductName, ProductPrice, ProductQuantity, SellerID) ,Size(Size){}
//Copy Constructor
ClothingProduct::ClothingProduct(const ClothingProduct& obj):Product(obj), Size(obj.Size){}
//Getter & Setter
void ClothingProduct:: SetSize(string size) { this->Size = size; }
string ClothingProduct::GetSize() { return this->Size; }
//override
void  ClothingProduct::displayDetails()const {
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      |--[Clothing Product Details]--|" << endl;
	cout << "\t\t      --------------------------------" << endl;
	cout << "\t\t      * Clothing Name     : " << this->ProductName << endl;
	cout << "\t\t      * Clothing ID       : " << this->ProductID << endl;
	cout << "\t\t      * Clothing Price    : " << this->ProductPrice << " Rs." << endl;
	cout << "\t\t      * Clothing Quantity : " << this->ProductQuantity << endl;
	cout << "\t\t      * Clothing Size     : " << this->Size << endl;

}

void ClothingProduct::SaveToFile(ostream& out)const {
	out << "ClothingProduct"<<"," << ProductID << "," << ProductName << "," << ProductPrice << ","
		<< ProductQuantity << "," << SellerID << "," << Size << "\n";
}

void ClothingProduct::applyDiscount() { this->ProductPrice *= 0.70; }//30% off

Product* ClothingProduct::Creat_Deep_Copy()const { return new ClothingProduct(*this); }//Use Copy constructor 

