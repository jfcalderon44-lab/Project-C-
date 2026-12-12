//Inventory Management System
#include<iostream>
#include<string>
#include<fstream>
using namespace std;

//Features
//Add product
//View product
//Search product
//Update product
//Delete product
//Save inventory
//Load inventory

//1. create product class
//2. create inventory class

//Class that holds different variables to store information for each product
class Product {

private: //protected private information
	//Initialize variables
	int productID;
	string productName;
	int quantity;
	double price;

public: //public allows to enter and display the product information
		//Get the products detailes
	void setProductDetails() {

		cout << "Enter Product ID: ";
		cin >> productID;

		cout << "Enter Product Name: ";
		cin.ignore();
		getline(cin, productName);

		cout << "Enter Quantitiy: ";
		cin >> quantity;

		cout << "Enter Price: ";
		cin >> price;
	}

	//Display the products function
	void displayProduct() {

		cout << "\nProduct ID: " << productID;
		cout << "\nProduct Name: " << productName;
		cout << "\nProduct Quantity: " << quantity;
		cout << "\nProduct Price: $" << price;
	}

	//Getters
	int getProductID() {
		return productID;
	}

	string getProductName() {
		return productName;
	}

	int getQuantity(){
		return quantity;
	}

	double getPrice(){
		return price;
	}

	//Setters. Modifies the private class variables through public functions
	void setQuantity(int q) {
		quantity = q;
	}

	void setPrice(double p) {
		price = p;
	}

	void setProductID(int id) {
		productID = id;
	}

	void setProductName(string name) {
		productName = name;
	}
};

class Inventory {

private:

	Product products[100]; //array that holds 100 products
	int productCount; //holds the count per products entered in our inventory

public:

	Inventory() {
		productCount = 0;
	}
	//Function to add products
	void addProduct() {

		if (productCount >= 100) {
			cout << "\nInventory is full!\n";
			return;
		}

		products[productCount].setProductDetails(); //ask user for product information

		productCount++; //increase the count 

		cout << "\nProduct added successfully!";
	}
	//Function to view products
	void viewProducts() {

		if (productCount == 0) {
			cout << "\nInventory is empty.\n";
			return;
		}

		cout << "\n*****INVENTORY LIST*****";

		for (int i = 0; i < productCount; i++) {

			products[i].displayProduct();

		}
	}
	//Search products function using searchID
	void searchProduct() {

		int searchID;
		bool found = false;

		cout << "Enter Product ID to search: ";
		cin >> searchID;

		for (int i = 0; i < productCount; i++) {

			if (products[i].getProductID() == searchID) {

				cout << "\nProduct Found!\n";

				products[i].displayProduct();

				found = true;
				break;
			}
		}

		if (!found) {
			cout << "\nProduct not found!\n";
		}
	}
	//Function to update the products
		void updateProduct() {

			int searchID;
			bool found = false;

			cout << "\nEnter product ID to update: ";
			cin >> searchID;

			for (int i = 0; i < productCount; i++) {


				if(products[i].getProductID() == searchID){

				cout << "\nProduct Found!\n";

				int newQuantity;
				double newPrice;

				cout << "Enter new quantity: ";
				cin >> newQuantity;


			cout << "Enter new price: ";
			cin >> newPrice;

			products[i].setQuantity(newQuantity);
			products[i].setPrice(newPrice);

			cout << "\nProduct updated successfully!\n";

			found = true;
			break;
		}
	}

		if (!found) {
		cout << "\nProduct not found!\n";
	}
}

		void deleteProduct() {

			int searchID;
			bool found = false;

			cout << "\nEnter Product ID to delete: ";
			cin >> searchID;

			for (int i = 0; i < productCount; i++) {

				if (products[i].getProductID() == searchID) {

					for (int j = i; j < productCount - 1; j++) {

						products[j] = products[j + 1];
					}

					productCount--;

					cout << "\nProduct deleted successfully!\n";

					found = true;
					break;
				}
			}

			if (!found) {
				cout << "\nProduct not found!\n";
			}
		}

		void saveInventory() {

			//open the inventory.txt file using ofstream
			ofstream file("inventory.txt");

			if (!file) {
				cout << "Error saving to inventory.\n";
				return;
			}

			for (int i = 0; i < productCount; i++) {

				file << products[i].getProductID() << endl;
				file << products[i].getProductName() << endl;
				file << products[i].getQuantity() << endl;
				file << products[i].getPrice() << endl;
			}

			//Close the file
			file.close();

			cout << "Inventory saved!\n";
		}

		//Function to load inventory stored
		void loadInventory() {

			ifstream file("inventory.txt");

			if (!file){
				cout << "No information saved.\n";
				return;
			}

			productCount = 0;

			while (productCount < 100) {

				int id, quantity;
				string name;
				double price;

				if (!(file >> id))
					break;

				file.ignore();

				getline(file, name);

				if (!(file >> quantity >> price)) {
					break;
				}
				/* file >> quantity;
				file >> price; */

				Product p;

				//Setters
				p.setProductID(id);
				p.setProductName(name);
				p.setQuantity(quantity);
				p.setPrice(price);

				products[productCount] = p;

				productCount++;
			}

			file.close();

			cout << "Inventory loaded.\n";
		}
};



int main()
{

	Inventory inventory;

	int choice;

	//do while repeats the menu until the user selects choice 6 to end the program.
	do {

		cout << "\n***** INVENTORY MANAGEMENT SYSTEM *****\n";

		cout << "1. Add Product\n";
		cout << "2. View Products\n";
		cout << "3. Search Product\n";
		cout << "4. Update Product\n";
		cout << "5. Delete Product\n";
		cout << "6. Save Inventory\n";
		cout << "7. Load Inventory\n";
		cout << "8. Exit.\n";

		cout << "\nEnter your choice: ";
		cin >> choice;

		//Switch handles the selection choices for the user
		switch (choice) {

		case 1:
			inventory.addProduct();
			break;

		case 2:
			inventory.viewProducts();
			break;

		case 3:
			inventory.searchProduct();
				break;

		case 4:
			inventory.updateProduct();
			break;

		case 5:
			inventory.deleteProduct();
			break;

		case 6:
			inventory.saveInventory();
			break;

		case 7:
			inventory.loadInventory();
			break;

		case 8:
			cout << "Thank you for using the inventory system. Goodbye!\n";
			break;

		default:
			cout << "Invalid choice, please try again.\n";
			
		}
	} while (choice != 8);

	return 0;
}