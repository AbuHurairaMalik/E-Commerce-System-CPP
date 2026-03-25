#include"User.h"
#include"Product.h"
#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<cstdlib>
#include<ctime>
#include"Exceptions.h"

//To Fetch Current Date from system
#include "chrono";//
#include "iomanip";//

using namespace std;

///////////////////////////////[User]/////////////////////////////////

User::User(string UserName, string Password) :UserName(UserName), Password(Password) {}
//Getter & Setter 
void User::SetUserName() { cout << "User Name : "; cin >> this->UserName; }
void User::SetUserPassword() { cout << "Password : "; cin >> this->Password; }
string User::GetUserName() { return this->UserName; }
string User::GetPassword() { return this->Password; }

///////////////////////////////[Seller]/////////////////////////////////

Seller::Seller(string UserName, string Password, string Seller_ID) :User(UserName, Password), Seller_ID(Seller_ID) {}
void Seller::DisplayMenu() {
	int Choice;

	do {

		cout << "\t\t      ----Sellers Menu----" << endl;
		cout << "\t\t      1) Add Product" << endl;
		cout << "\t\t      2) Update Product" << endl;
		cout << "\t\t      3) Delete Product" << endl;
		cout << "\t\t      4) View Orders" << endl;
		cout << "\t\t      5) View Products" << endl;
		cout << "\t\t      6) Logout..." << endl;

		cout << "\t\t      Enter Choice : "; cin >> Choice;
		switch (Choice) {
		case 1:
			try {

				this->AddProduct();

			}
			catch (DuplicateProductIDException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Error : " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}

			break;
		case 2:
			//throw FileOpenException("Cannot open [ProductInventory.txt] for reading!");
			try {
				this->UpdateProduct();
			}
			catch (DuplicateProductIDException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Error : " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Error : " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}
			catch (ProductNotFoundException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Error : " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}


			break;
		case 3:

			try {
				this->DeleteProduct();
			}
			catch (ProductNotFoundException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> [Delete Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Error : " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}
			break;

		case 4:
			try {
				this->ViewOrders();
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=>[File Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}
			break;

		case 5:


			this->ViewProducts();



			break;
		case 6:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Logging out....! ]----------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			break;
		default:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Invalid Input ...! ]--------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}

	} while (Choice != 6);


}

void Seller::ViewProducts() const {
	Product* products[100]; // Array to hold products
	int count = 0;
	Product::LoadAllProducts(products, count); // Load products from file
	if (count > 0) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |----------------[Product Inventory]----------------|" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		for (int i = 0; i < count; i++) {
			products[i]->displayDetails(); // Display each product's details
			cout << "\t\t      ----------------------------" << endl;
		}
		cout << "\t\t     *---------------------------------------------------*" << endl;

	}
	else {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> No Products Available...!                       |" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}
	// Clean up dynamically allocated memory
	for (int i = 0; i < count; i++) {
		delete products[i];
	}
}

string Seller::GetRole()const { return "Seller"; }

static int Total_Product_In_Inventory = 0;

void Seller::SaveProduct(Product* product) const {
	//Admin will Approve the product then product will move to ProductInventory.txt
	ofstream To_Product_Inventory("PendingProducts.txt", ios::app);
	if (To_Product_Inventory.is_open()) {
		To_Product_Inventory << product;// Product store in ProductInventory.txt
		To_Product_Inventory.close();
		cout << "\t\t      *" << product->GetProductName() << " Save Successfully !" << endl;
		Total_Product_In_Inventory++;
	}
	else {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |Error in (User) opening File PendingProducts.txt ...!" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}

}
//C++ Does not allow Automatic Deserialization



bool isUniqueID(int newID, Product* products[], int count) {
	for (int i = 0; i < count; ++i) {
		if (products[i]->GetProductID() == newID)
			return false;
	}
	return true;
}

void Seller::AddProduct() {

	int P_ID, P_Quantity, P_warranty;
	string P_name, Seller_ID, Author, Size;
	double P_price = 0.0;
	Product* product = nullptr;


	int Choice;
	cout << "\t\t      Select Product Type    " << endl;
	cout << "\t\t      1) Electronics Product " << endl;
	cout << "\t\t      2) Book Product        " << endl;
	cout << "\t\t      3) Clothing Product    " << endl;
	cout << "\t\t      Enter Choice : "; cin >> Choice;

	// Load existing products to check for unique IDs
	Product* existingProducts[100];
	int count = 0;
	Product::LoadAllProducts(existingProducts, count);


	switch (Choice) {
	case 1:
		cin.ignore(); // Clear the newline character from the input buffer
		cout << "\t\t      For Electronic Product, " << endl;
		cout << "\t\t      Enter ,         " << endl;
		cout << "\t\t      Device Name   : "; getline(cin, P_name);

		do {
			cout << "\t\t      => Enter Product ID: "; cin >> P_ID;

			if (!isUniqueID(P_ID, existingProducts, count)) {
				throw DuplicateProductIDException("Product ID already exists.");
			}
		} while (!isUniqueID(P_ID, existingProducts, count));


		cout << "\t\t      Device Price  : "; cin >> P_price;
		cout << "\t\t      Quantity      : "; cin >> P_Quantity; cin.ignore(); // Clear the newline character from the input buffer
		//cout << "\t\t      Seller ID     : "; getline(cin, Seller_ID);
		Seller_ID = "Random...";
		cout << "\t\t      Warranty      : "; cin >> P_warranty;
		product = new  ElectronicsProduct(P_ID, P_name, P_price, P_Quantity, Seller_ID, P_warranty);
		SaveProduct(product);

		break;
	case 2:
		cin.ignore(); // Clear the newline character from the input buffer
		cout << "\t\t      For Book Product, " << endl;
		cout << "\t\t      Enter ,         " << endl;
		cout << "\t\t      Book Name     : "; getline(cin, P_name);
		cout << "\t\t      Author Name   : "; getline(cin, Author);

		do {
			cout << "\t\t      => Enter Product ID: "; cin >> P_ID;
			if (!isUniqueID(P_ID, existingProducts, count)) {
				throw DuplicateProductIDException("Product ID already exists.");
			}
		} while (!isUniqueID(P_ID, existingProducts, count));


		cout << "\t\t      Book Price    : "; cin >> P_price;
		cout << "\t\t      Quantity      : "; cin >> P_Quantity; cin.ignore();
		//cout << "\t\t      Seller ID     : "; getline(cin, Seller_ID);
		Seller_ID = "Random...";
		product = new BookProduct(P_ID, P_name, P_price, P_Quantity, Seller_ID, Author);
		SaveProduct(product);

		break;
	case 3:
		cin.ignore(); // Clear the newline character from the input buffer
		cout << "\t\t      For Clothing Product, " << endl;
		cout << "\t\t      Enter ,        " << endl;
		cout << "\t\t      Name         : "; getline(cin, P_name);
		cout << "\t\t      Size         : "; getline(cin, Size);

		do {
			cout << "\t\t      => Enter Product ID: "; cin >> P_ID;
			if (!isUniqueID(P_ID, existingProducts, count)) {
				throw DuplicateProductIDException("Product ID already exists.");
			}
		} while (!isUniqueID(P_ID, existingProducts, count));


		cout << "\t\t      Price        : "; cin >> P_price;
		cout << "\t\t      Quantity     : "; cin >> P_Quantity; cin.ignore();
		//cout << "\t\t      Seller ID    : "; getline(cin, Seller_ID);// Solution ---> Extract Seller ID From .txt then pass that ID , due to time shortage I have't do this 
		Seller_ID = "Random...";
		product = new ClothingProduct(P_ID, P_name, P_price, P_Quantity, Seller_ID, Size);
		SaveProduct(product);



		break;
	default:

		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |---------------[ Invalid Input ...! ]--------------|" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;

	}


}
void Seller::DeleteProduct() {
	int Delete_ID;
	cout << "\t\t      => Enter Product ID to Delete : "; cin >> Delete_ID;
	ifstream From_Product_Inventory("ProductInventory.txt");
	ofstream To_Product_Inventory("TempProductInventory.txt");

	if (!From_Product_Inventory || !To_Product_Inventory) {
		throw FileOpenException("Cannot open [ProductInventory.txt & TempProductInventory.txt] for reading!");
		return;
	}
	string line;
	bool found = false;

	while (getline(From_Product_Inventory, line)) {
		stringstream ss(line);
		string type;
		getline(ss, type, ','); // Read the product type	
		int id;
		ss >> id;
		if (Delete_ID == id) {
			found = true;
			continue;//to skip line
		}

		To_Product_Inventory << line << "\n";//Write all other in file

	}
	To_Product_Inventory.close();
	From_Product_Inventory.close();
	if (found) {
		remove("ProductInventory.txt");
		if (rename("TempProductInventory.txt", "ProductInventory.txt") != 0) {
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> File Rename Failure in User.cpp Line 315 ...!   |" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> Product with id " << Delete_ID << " deleted...!" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}
	else {
		remove("TempProductInventory.txt");
		throw ProductNotFoundException("Product with ID " + to_string(Delete_ID) + " not found!");

	}


}

void Seller::UpdateProduct() {
	int Pro_ID;

	cout << "\t\t      Enter ID to update product :"; cin >> Pro_ID;

	ifstream From_Product_Inventory("ProductInventory.txt");
	ofstream To_Product_Inventory("TempProductInventory.txt");

	if (!From_Product_Inventory || !To_Product_Inventory) {

		throw FileOpenException("Cannot open [ProductInventory.txt & TempProductInventory.txt] for reading!");

	}

	string line;
	bool Found = false;

	while (getline(From_Product_Inventory, line)) {
		stringstream ss(line);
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

		if (id == Pro_ID) {
			Found = true;
			cout << "\t\t      Product Found       : " << name << endl;
			cout << "\t\t      Enter New Name      : "; cin.ignore(); getline(cin, name);
			cout << "\t\t      Enter New Price     : "; cin >> price;
			cout << "\t\t      Enter New Quantity  : "; cin >> quantity;

			if (type == "ElectronicsProduct") {
				ss >> warranty;
				cout << "\t\t      Enter New Warranty  : "; cin >> warranty;
				To_Product_Inventory << type << "," << id << "," << name << "," << price << ","
					<< quantity << "," << sellerId << "," << warranty << "\n";

			}
			else if (type == "BookProduct") {

				getline(ss, author, ',');
				cout << "\t\t      Enter New Author    : ";
				cin.ignore(); getline(cin, author);
				To_Product_Inventory << type << "," << id << "," << name << "," << price << ","
					<< quantity << "," << sellerId << "," << author << "\n";

			}
			else if (type == "ClothingProduct") {

				getline(ss, size, ',');
				cout << "\t\t      Enter New Size      : ";
				cin.ignore(); getline(cin, size);
				To_Product_Inventory << type << "," << id << "," << name << "," << price << ","
					<< quantity << "," << sellerId << "," << size << "\n";

			}
			else {
				To_Product_Inventory << line << "\n";// Write the original line if type is not recognized
			}
		}
		else {
			To_Product_Inventory << line << "\n"; // Write the original line if ID does not match	
		}
	}
	From_Product_Inventory.close();
	To_Product_Inventory.close();
	if (Found) {
		remove("ProductInventory.txt");
		if (rename("TempProductInventory.txt", "ProductInventory.txt") != 0) {
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> File Rename Failure in User.cpp Line 405 ...!   |" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}

		cout << "\t\t       => Product with ID " << Pro_ID << " updated successfully!" << endl;
	}
	else {
		remove("TempProductInventory.txt");
		throw ProductNotFoundException("Product with ID " + to_string(Pro_ID) + " not found!");

	}

}



void Seller::ViewOrders() {

	ifstream From_Orders("Orders.txt");
	if (!From_Orders.is_open()) {
		throw FileOpenException("Cannot open [Orders.txt] for reading!");


	}

	string line;
	bool insideOrder = false;
	bool orderHasSellerProduct = false;
	string currentOrder;

	while (getline(From_Orders, line)) {
		if (line.find("Order :") == 0) {
			// New Order Start
			currentOrder = line;
			insideOrder = true;
			orderHasSellerProduct = false;
		}
		else if (line.find("Product #") == 0 && insideOrder) {
			// Extract seller ID
			size_t lastComma = line.rfind(',');
			string sellerID = line.substr(lastComma + 1);

			//Ensure that Seller ID does not have any Extra space 
			sellerID.erase(remove(sellerID.begin(), sellerID.end(), ' '), sellerID.end());
			sellerID.erase(remove(sellerID.begin(), sellerID.end(), ','), sellerID.end()); // for Windows
			sellerID.erase(remove(sellerID.begin(), sellerID.end(), '\n'), sellerID.end());

			if (sellerID == this->Get_Seller_ID()) {


				if (!orderHasSellerProduct) {
					cout << "\n\t\t" << currentOrder << endl;
					orderHasSellerProduct = true;
				}
				cout << "\t\t" << line << endl;
			}

		}
		else if (line.find("----") == 0) {
			insideOrder = false;
		}
	}

	From_Orders.close();
}

///////////////////////////////[Buyer]/////////////////////////////////

Buyer::Buyer(string UserName, string Password) :User(UserName, Password) {}
void Buyer::DisplayMenu() {
	int Choice;

	do {

		cout << "\t\t      ----Buyer Menu----" << endl;
		cout << "\t\t      1) Browse Products" << endl;
		cout << "\t\t      2) Add to Cart" << endl;
		cout << "\t\t      3) View Cart" << endl;
		cout << "\t\t      4) Checkout" << endl;
		cout << "\t\t      5) View Orders" << endl;
		cout << "\t\t      6) Remove From Cart" << endl;
		cout << "\t\t      7) Logout..." << endl;

		cout << "\t\t      Enter Choice : "; cin >> Choice;
		switch (Choice) {
		case 1:
			this->BrowseProducts();

			break;
		case 2:

			try {
				this->AddToCart();
			}
			catch (OutOfStock& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\n\t\t   |=> [Cart Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}


			break;
		case 3:
			this->ViewCart();

			break;
		case 4:

			try {
				this->Checkout();
			}
			catch (InvalidOrderAmount& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\n\t\t   |=> [Order Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}



			break;
		case 5:
			this->ViewOrders();

			break;
		case 6:
			this->RemoveFromCart();
			break;
		case 7:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Logging out....! ]----------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			break;
		default:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Invalid Input ...! ]--------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}


	} while (Choice != 7);


}
string Buyer::GetRole()const { return "Buyer"; }

void  Buyer::BrowseProducts() {

	Product* products[100]; // Array to hold products
	int count = 0;

	try {
		Product::LoadAllProducts(products, count); // Load products from file
	}
	catch (const NoProductFoundException& e) {
		cout << "\t\t     " << e.what() << endl;
	}






	if (count > 0) {
		cout << "\t\t     -----Product Inventory----" << endl;
		for (int i = 0; i < count; i++) {
			if (products[i]->GetProductQuantity() > 0) {
				products[i]->displayDetails(); // Display each product's details
				cout << "\t\t     -----------------------------" << endl;
			}
			else {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Product have 0 quantity...!" << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}

		}
	}
	else {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> No Products Available...!                       |" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}
	// Clean up dynamically allocated memory
	for (int i = 0; i < count; i++) {
		delete products[i];
	}


}
void  Buyer::AddToCart() {
	Product* products[100]; // Array to hold products
	int count = 0;
	try {
		Product::LoadAllProducts(products, count); // Load products from file
	}
	catch (const NoProductFoundException& e) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> " << e.what() << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}


	//Available Products
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |=> Available Products in Inventory. " << endl;
	cout << "\t\t     *---------------------------------------------------*" << endl;
	for (int i = 0; i < count; i++) {
		if (products[i]->GetProductQuantity() > 0) {
			products[i]->displayDetails(); // Display each product's details

		}
		else {
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> Product have 0 quantity...!" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			return;
		}

	}
	int Pro_ID_To_Add;
	int Pro_Quantity;
	bool Found = false;
	cout << "\t\t      Select Product ID    : "; cin >> Pro_ID_To_Add;
	cout << "\t\t      Set Product Quantity : "; cin >> Pro_Quantity;

	for (int i = 0; i < count; i++) {
		if (products[i]->GetProductID() == Pro_ID_To_Add) {
			Found = true;

			if (products[i]->GetProductQuantity() >= Pro_Quantity) {
				Product* Obj_Deep_CopY = products[i]->Creat_Deep_Copy();
				Obj_Deep_CopY->SetProductQuantity(Pro_Quantity);
				try {
					this->cart += Obj_Deep_CopY; // += must be overloaded
				}
				catch (const CartFullException& e) {
					cout << "\t\t     *---------------------------------------------------*" << endl;
					cout << "\t\t     |=> [CartFullException] " << e.what() << endl;
					cout << "\t\t     *---------------------------------------------------*" << endl;
				}
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> Product added to cart...                        |\n";
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}
			else {
				throw OutOfStock("Product is out of stock and cannot be added to the cart.");

			}

			break;
		}
	}



	if (!Found) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> Product Not Found...!                           |\n";
		cout << "\t\t     *---------------------------------------------------*" << endl;

	}
	for (int i = 0; i < count; i++) delete products[i];




}
void  Buyer::RemoveFromCart() {
	try {
		if (this->cart.Get_Cart_item_Count() == 0) {
			throw CartEmptyException("Cart is empty!");

		}

	}
	catch (CartEmptyException& e) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> [Checkout Error] " << e.what() << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		return;
	}
	int ID_To_Remove;

	cout << "\t\t      => Enter ID to Remove : "; cin >> ID_To_Remove;
	bool Found = false;
	Product* item = nullptr;
	for (int i = 0; i < cart.Get_Cart_item_Count(); i++) {
		try {
			item = cart.Get_Item(i);
		}
		catch (InvalidCartIndex& e) {
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> [Cart Index Error] " << e.what() << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}
		if (item && item->GetProductID() == ID_To_Remove) {

			Found = true;
			try {
				cart -= item;//*this -= item;
			}
			catch (ItemNotFoundException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> [Cart Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
			}
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> Product Remove Successfully ..." << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			break;
		}


	}

	try {
		if (!Found) {
			throw ProductNotFoundException("Product ID Not Found...!");
		}
	}


	catch (ProductNotFoundException& e) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> Exception :  " << e.what() << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}



}

void  Buyer::ViewCart() {
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |=> Your Shopping cart .                            |" << endl;
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << this->cart;
	double Total_Bill = 0.0;
	for (int i = 0; i < this->cart.Get_Cart_item_Count(); i++) {
		Product* product = cart.Get_Item(i);

		Total_Bill += product->GetProductQuantity() * product->GetProductPrice();


	}
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |=> Total Bill : " << Total_Bill << " Rs." << endl;
	cout << "\t\t     *---------------------------------------------------*" << endl;
}

string get_current_date() {

	auto now = chrono::system_clock::now();
	time_t now_c = chrono::system_clock::to_time_t(now);
	tm parts;
	localtime_s(&parts, &now_c);
	stringstream ss;
	ss << put_time(&parts, " % d - % m - % Y ");
	return ss.str();

}

void  Buyer::Checkout() {

	try {

		if (cart.Get_Cart_item_Count() == 0) {// Chek whether the cart is empty or not 
			throw CartEmptyException("Your cart is empty.");

		}
	}
	catch (CartEmptyException& e) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> [Checkout Error] " << e.what() << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}



	double Total_Bill = 0.0;
	for (int i = 0; i < this->cart.Get_Cart_item_Count(); i++) {
		Product* product = cart.Get_Item(i);
		Total_Bill += product->GetProductQuantity() * product->GetProductPrice();//Calculate Total Amount
		if (Total_Bill <= 0) {
			throw InvalidOrderAmount("Order total is 0 or negative. Cannot place order.");
		}
	}

	string Order_ID;
	srand(time(0));
	Order_ID = to_string(rand() % 1000) + "Order";

	string Date = "25-3-2026";//get_current_date();

	ofstream To_Order_File("Orders.txt", ios::app);
	try {

		if (To_Order_File.is_open()) {
			To_Order_File << "Order : " << Order_ID << "," << this->GetUserName() << "," << Date << "," << Total_Bill << " Rs." << "\n";

			for (int i = 0; i < cart.Get_Cart_item_Count(); i++) {
				Product* product = cart.Get_Item(i);

				To_Order_File << "Product # " << i + 1 << "Info : " << product->GetProductQuantity() << "," << product->GetProductName() << "," << product->GetProductPrice() << " Rs." << "," << "    " << "\n"; // After Resolving issue put this instead of spaces product->GetSellerID() << "\n";
			}
			To_Order_File << "-------------------------------------------------\n";
			To_Order_File.close();

		}
		else {
			throw FileOpenException("Orders.txt could not be opened for writing.");


		}
	}
	catch (FileOpenException& e) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> [Order Error] " << e.what() << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}




	// Update ProductInventory.txt


	//Load all products from file
	Product* AllProducts[100];
	int ProductCount = 0;

	try {
		Product::LoadAllProducts(AllProducts, ProductCount);//Now *AllProducts-->pointing to all rpoducts 
	}
	catch (const NoProductFoundException& e) {
		cout << "\t\t     " << e.what() << endl;
	}



	//Subtract the quantity of product we had purchased

	for (int i = 0; i < cart.Get_Cart_item_Count(); i++) {
		Product* Cart_Ptr = cart.Get_Item(i);//each time get a product from cart

		int Cart_ID = Cart_Ptr->GetProductID();// Get Id for cart cart Product
		int Cart_Purchase_Quantity = Cart_Ptr->GetProductQuantity();
		for (int i = 0; i < ProductCount; i++) {
			if (AllProducts[i]->GetProductID() == Cart_ID) {

				int New_Product_Quantity = AllProducts[i]->GetProductQuantity() - Cart_Purchase_Quantity;

				AllProducts[i]->SetProductQuantity(New_Product_Quantity);

				break;
			}
		}

	}

	//Overwrite ProductInventory.txt

	ofstream  To_Temp_Product_Inventory("TempProductInventory.txt", ios::app);
	for (int i = 0; i < ProductCount; i++) {
		AllProducts[i]->SaveToFile(To_Temp_Product_Inventory);
	}

	To_Temp_Product_Inventory.close();
	remove("ProductInventory.txt");
	if (rename("TempProductInventory.txt", "ProductInventory.txt") != 0) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> File Rename Failure in User.cpp Line 837 ...!   |" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}

	for (int i = 0; i < ProductCount; i++) {
		delete AllProducts[i];//Cleaning
	}


	cart.ClearCart();
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |=> Checkout successful! Order placed...            |\n";
	cout << "\t\t     *---------------------------------------------------*" << endl;

}



void  Buyer::ViewOrders() {

	ifstream From_Order("Orders.txt");
	if (!From_Order.is_open()) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> Error in opening file Orders.txt in User.cpp ...!" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		return;
	}

	string line;
	bool Found = false;
	while (getline(From_Order, line)) {

		if (line.find("Order :") == 0) {

			stringstream ss(line);
			string order, UserName;
			getline(ss, order, ',');
			getline(ss, UserName, ',');

			if (UserName == this->GetUserName()) {
				Found = true;
				cout << "\n\t\t     " << line << endl;
				while (getline(From_Order, line) && line.find("------") == string::npos) {
					cout << "\t\t     "<<line;
				}
				cout << "\n\t\t     --------------------------------------" << endl;
			}

		}

	}

	if (!Found) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> Oder Not Found...!                              |" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}

	From_Order.close();

}



///////////////////////////////[Admin]/////////////////////////////////

Admin::Admin(string UserName, string Password) :User(UserName, Password) {}
void Admin::DisplayMenu() {
	int Choice;

	do {
		cout << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |==================>[Admin Menu]<===================|" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |                                                   |" << endl;
		cout << "\t\t     |  1) View All User                                 |" << endl;
		cout << "\t\t     |  2) Approve Products                              |" << endl;
		cout << "\t\t     |  3) View Reports                                  |" << endl;
		cout << "\t\t     |  4) Logout...                                     |" << endl;
		cout << "\t\t     |                                                   |" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t        => Enter Choice : "; cin >> Choice;
		switch (Choice) {
		case 1:

			try {
				ViewAllUser();
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> [File Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}



			break;
		case 2:

			try {
				ApproveProducts();
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> [File Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}


			break;
		case 3:

			try {
				ViewReports();
			}
			catch (FileOpenException& e) {
				cout << "\t\t     *---------------------------------------------------*" << endl;
				cout << "\t\t     |=> [File Error] " << e.what() << endl;
				cout << "\t\t     *---------------------------------------------------*" << endl;
				return;
			}
			break;
		case 4:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Logging out....! ]----------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			break;
		default:
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |---------------[ Invalid Input ...! ]--------------|" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}

	} while (Choice != 4);

}



string Admin::GetRole()const { return "Admin"; }

void Admin::ViewAllUser() {

	ifstream From_User_File("Users.txt");
	if (!From_User_File.is_open()) {
		throw FileOpenException("User.txt could not be opened for writing.");


	}

	string line;
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |>------------<|All Registered Users |>------------<| " << endl;
	cout << "\t\t     *---------------------------------------------------*" << endl;
	while (getline(From_User_File, line)) {
		stringstream ss(line);
		string Role, User_Name, Password, ID;
		getline(ss, Role, ',');
		getline(ss, User_Name, ',');
		getline(ss, Password, ',');
		if (Role == "Admin") {
			cout << "\t\t     |=> [Admin ] Username : " << User_Name << endl;
		}
		else if (Role == "Seller") {
			getline(ss, ID, ',');
			cout << "\t\t     |=> [Seller] Username : " << User_Name << " , Seller ID : " << ID << endl;
		}
		else if (Role == "Buyer") {
			cout << "\t\t     |=> [Buyer ] Username : " << User_Name << endl;
		}

	}
	cout << "\t\t     *---------------------------------------------------*" << endl;
	From_User_File.close();
}


void Admin::ApproveProducts() {
	ifstream From_Pending("PendingProducts.txt");
	ofstream Approved_Products("ProductInventory.txt", ios::app);
	ofstream UnApproved_Products("TempPending.txt");

	if (!From_Pending || !Approved_Products || !UnApproved_Products) {
		throw FileOpenException("PendingProducts.txt ,ProductInventory.txt,TempPending.txt,   could not be opened.");

	}

	string line;
	bool Found = false;


	while (getline(From_Pending, line)) {
		stringstream ss(line);

		string type, name, sellerID, author, size;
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
		getline(ss, sellerID, ',');
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |---------------------[Product]---------------------|" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |  * Product Type      : " << type << endl;
		cout << "\t\t     |  * Product Name      : " << name << endl;
		cout << "\t\t     |  * Product ID        : " << id << endl;
		cout << "\t\t     |  * Product Price     : " << price << endl;
		cout << "\t\t     |  * Product Quantity  : " << quantity << endl;
		//cout << "\t\t     |  * Seller ID         : " << sellerID << endl; // First resolve the Issue, whos hint I have gave you in that line...

		if (type == "ElectronicsProduct") {
			ss >> warranty;
			cout << "\t\t     |  * Product Warranty  : " << warranty << endl;
		}
		else if (type == "ClothingProduct") {
			getline(ss, size, ',');
			cout << "\t\t     |  * Product Size      : " << size << endl;
		}
		else if (type == "BookProduct") {
			getline(ss, author, ',');
			cout << "\t\t     |  * Product Author    : " << author << endl;
		}

		cout << "\t\t     *---------------------------------------------------*" << endl;

		char choice;
		cout << "\n\t\t      => Approve Product (y/n) ? "; cin >> choice;
		if (choice == 'y' || choice == 'Y') {
			Approved_Products << line << "\n";
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> " << name << " Approved Successfully...!" << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
			Found = true;
		}
		else {
			UnApproved_Products << line << "\n";
			cout << "\t\t     *---------------------------------------------------*" << endl;
			cout << "\t\t     |=> " << name << " Skipped...! " << endl;
			cout << "\t\t     *---------------------------------------------------*" << endl;
		}

	}
	From_Pending.close();
	Approved_Products.close();
	UnApproved_Products.close();

	remove("PendingProducts.txt");
	int a = rename("TempPending.txt", "PendingProducts.txt");
	if (a != 0) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |=> File Rename Failure, User.cpp Line 1084....! " << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}
	if (!Found) {
		cout << "\t\t     *---------------------------------------------------*" << endl;
		cout << "\t\t     |----------[ No Any Product Approved...! ]----------|" << endl;
		cout << "\t\t     *---------------------------------------------------*" << endl;
	}


}

void Admin::ViewReports() {
	ifstream From_Order("Orders.txt");
	if (!From_Order.is_open()) {
		throw FileOpenException("[Orders.txt]   could not be opened.");

		return;
	}
	string line;
	int Total_Orders = 0;
	double Total_Revenue = 0;
	cout << endl;
	cout << "\t\t     *---------------------------------------------------*" << endl;
	cout << "\t\t     |---------------| All Orders Report |---------------|" << endl;
	cout << "\t\t     *---------------------------------------------------*\n" << endl;
	while (getline(From_Order, line)) {
		if (line.find("Order :") == 0) {
			Total_Orders++;

			cout << "\t\t      " << line << endl;


			size_t Last_Comma = line.rfind(",");
			if (Last_Comma != string::npos) {


				string Amount_With_Rs = line.substr(Last_Comma + 1);// 4500 Rs.

				// Remove ' Rs.' from amount

				size_t Position = Amount_With_Rs.find(" Rs.");
				if (Position != string::npos) {
					string Only_Revenue = Amount_With_Rs.substr(0, Position);
					double REVENUE = atof(Only_Revenue.c_str());

					Total_Revenue += REVENUE;
				}


			}
		}
		else {

			cout << "\t\t      " << line << endl;
		}



	}
	From_Order.close();
	cout << endl;
	cout << "\t\t      -------------------------------" << endl;
	cout << "\t\t      * Total Orders  : " << Total_Orders << endl;
	cout << "\t\t      * Total Revenue : " << Total_Revenue << " Rs." << endl;
	cout << "\t\t      -------------------------------\n\n";
	cout << "\t\t     *---------------------------------------------------*" << endl;


}


