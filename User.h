#ifndef _USER_H_
#define _USER_H_
#include <iostream>
#include <vector>
#include "Event.h"

/*Nandini Mahesh Bhat
HW 3
This is a header file containing the class definition for User, along with its member functions and variables. User has two
derived classes (Organizer and Attendee). This file contains member functions and variables for these as well. The Transaction struct
is also defined here*/

struct Transaction {
	
	int transaction_id;
	int event_id;
	int organizer_id;
	int attendee_id;
	double amount_before_attendee_fee;
	double amount_before_organizer_fee;
	double amount; //amount user pays after attendee fee added
	double amount_received_organizer; //amount organizer pays after organizer fee deducted
	int attendee_percentage = 30;
	int organizer_percentage = 40;
	int result;

};


class User {
  public:

	User();
	User(const int &user_id, const std::string &name, const int &role, const std::string &pswd, const double &amount);

	virtual ~User() {}

	void addToBalance(const double &amount){balance_ = balance_ + amount;}
	void deductFromBalance(const double &amount){balance_ = balance_ - amount;}
	void addTransaction(Transaction* transaction){transactions_.push_back(transaction);}

	void displayUserProfile();

	void setUserID(int id){user_id_ = id;}
	void setUserName(std::string name){username_ = name;}
	void setUserRole(int role){role_ = role;}
	void setUserPassword(std::string pswd){password_ = pswd;}
	int get_user_id() const {return user_id_;}
	int get_user_role() const {return role_;}
	std::string get_username() const {return username_;}
	std::string get_password() const {return password_;}
	double get_balance() const {return balance_;}

	virtual void displayUserTransactions();

  protected:

	int user_id_;
	std::string username_;
	int role_;
	std::string password_;
	double balance_;
	std::vector<Transaction*> transactions_;
	
};

//derived classes from User

class Organizer: public User {

  public:
	Organizer() : User(){}
	Organizer(const int &user_id, const std::string &name, const int &role, const std::string &pswd, const double &amount): User(user_id, name, role, pswd, amount) {}

	void displayUserTransactions() override;


};

class Attendee: public User {

  public:
	Attendee() : User(){}
	Attendee(const int &user_id, const std::string &name, const int &role, const std::string &pswd, const double &amount): User(user_id, name, role, pswd, amount) {}

	void displayUserTransactions() override;


};

#endif