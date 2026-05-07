#include <iostream>
#include <vector>
#include <map>
#include "User.h"

/*Nandini Mahesh Bhat
HW 3
This is an implementation file containing the base class method implementations for User, along with derived class method implementations
for the User derived classes Organizer and Attendee*/

//map containing the two user role types
std::map<int, std::string> RoleType = {{1, "Organizer"}, {2, "Attendee"}};
std::map<int, std::string> TransactionResult = {{1, "Success"}, {2, "Failed: Insufficient funds"}, {3, "Failed: Timeout"}, {4, "Failed: Cancelled"}};

//methods for User base class

//default constructor for base class User
User::User() {
	return;
}

/*parameterized constructor for base class User
parameters: user_id (the given user ID), name (the username), role (states whether user is Organizer or Attendee from RoleType), amount (balance to be added to account)*/
User::User(const int &user_id, const std::string &name, const int &role, const std::string &pswd, const double &amount) {

	user_id_ = user_id;
	username_ = name;
	role_ = role;
	password_ = pswd;
	balance_ = amount;

}

/*method to display all transactions that a user has been part of- this is the implementation for the base class*/
void User::displayUserTransactions() {

	for (Transaction* t : transactions_) {

		std::cout << '\n' << std::endl;
		std::cout << "Transaction ID: " << t->transaction_id << std::endl;
		std::cout << "Transaction result: " << TransactionResult[t->result] << std::endl;
		std::cout << "Event ID: " << t->event_id << std::endl;
		std::cout << "Transferred from user ID: " << t->attendee_id << std::endl;
		std::cout << "Payment received by user ID: " << t->organizer_id << std::endl;
		std::cout << "Attendee fee: " << t->attendee_percentage << "%" << std::endl;
		std::cout << "Organizer fee: " << t->organizer_percentage << "%" << std::endl;
		std::cout << "Amount before attendee fee added: " << t->amount_before_attendee_fee << std::endl;
		std::cout << "Amount before organizer fee deducted: " << t->amount_before_organizer_fee << std::endl;
		std::cout << "Amount transferred: " << t->amount << std::endl;
		std::cout << "Amount received by organizer: " << t->amount_received_organizer << std::endl;
		std::cout << '\n' << std::endl;
		

	}

}

//displays the User's details- user ID, username, role, and current balance
void User::displayUserProfile() {

		std::cout << '\n' << std::endl;
		std::cout << "User ID: " << user_id_ << std::endl;
		std::cout << "Username: " << username_ << std::endl;
		std::cout << "Role: " << RoleType.at(role_) << std::endl;
		std::cout << "Balance: " << balance_ << std::endl;
		std::cout << '\n';


}

/*method to display all transactions that a user has been part of- this is the implementation for the Organizer derived class*/
void Organizer::displayUserTransactions() {

	for (Transaction* t : transactions_) {

		std::cout << '\n' << std::endl;
		std::cout << "Transaction ID: " << t->transaction_id << std::endl;
		std::cout << "Transaction result: " << TransactionResult[t->result] << std::endl;
		std::cout << "Event ID: " << t->event_id << std::endl;
		std::cout << "Transferred from user ID: " << t->attendee_id << std::endl;
		std::cout << "Attendee fee added: " << t->attendee_percentage << "%" << std::endl;
		std::cout << "Organizer fee deducted: " << t->organizer_percentage << "%" << std::endl;
		std::cout << "Amount before attendee fee added: " << t->amount_before_attendee_fee << std::endl;
		std::cout << "Amount before organizer fee deducted: " << t->amount_before_organizer_fee << std::endl;
		std::cout << "Amount transferred: " << t->amount << std::endl;
		std::cout << "Amount received by organizer: " << t->amount_received_organizer << std::endl;
		std::cout << '\n' << std::endl;

	}

}

/*method to display all transactions that a user has been part of- this is the implementation for the Attendee derived class*/
void Attendee::displayUserTransactions() {

	for (Transaction* t : transactions_) {

		std::cout << '\n' << std::endl;
		std::cout << "Transaction ID: " << t->transaction_id << std::endl;
		std::cout << "Transaction result: " << TransactionResult[t->result] << std::endl;
		std::cout << "Event ID: " << t->event_id << std::endl;
		std::cout << "Recipient user ID: " << t->organizer_id << std::endl;
		std::cout << "Attendee fee added: " << t->attendee_percentage << "%" << std::endl;
		std::cout << "Amount before attendee fee added: " << t->amount_before_attendee_fee << std::endl;
		std::cout << "Amount transferred: " << t->amount << std::endl;
		std::cout << '\n' << std::endl;

	}

}